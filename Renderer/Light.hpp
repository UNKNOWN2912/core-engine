#pragma once
#include "Renderer/Camera.hpp"
#include "Renderer/ImageView.hpp"
#include "Renderer/RendererType.hpp"
#include "Renderer/Shader.hpp"
#include "Renderer/UniformBuffer.hpp"
#include <glm/glm.hpp>

#define USE_GEOMETRY_SHADER 1

enum class LightType
{
    DirectionalLight,
    PointLight,
    SpotLight
};

struct ShadowMapUniformData
{
    glm::mat4 projections[6];
    glm::vec3 position;
};

struct ShadowPushConstant
{
    glm::mat4 model;
    float intensity;
    uint32_t projectionIndex;
};

class Light;
class Renderer;

class ShadowMapRenderer
{
public:
    ShadowMapRenderer(const ShadowMapRenderer &) = delete;
    ShadowMapRenderer(ShadowMapRenderer &&shadowMapRenderer) noexcept
    {
        mCommandBuffer = std::move(shadowMapRenderer.mCommandBuffer);
        mPointLightPipeline = std::move(shadowMapRenderer.mPointLightPipeline);
        mDirectionalShadowPipeline = std::move(shadowMapRenderer.mDirectionalShadowPipeline);
        mRenderPass = std::move(shadowMapRenderer.mRenderPass);
        mDescriptor = std::move(shadowMapRenderer.mDescriptor);
        mUniformBuffer = std::move(shadowMapRenderer.mUniformBuffer);
        mUniformData = std::move(shadowMapRenderer.mUniformData);
        mSampler = std::move(shadowMapRenderer.mSampler);
        mCamera = std::move(shadowMapRenderer.mCamera);
    }
    ShadowMapRenderer &operator=(const ShadowMapRenderer &) = delete;
    ShadowMapRenderer &operator=(ShadowMapRenderer &&shadowMapRenderer) noexcept
    {
        Destroy();

        mCommandBuffer = std::move(shadowMapRenderer.mCommandBuffer);
        mPointLightPipeline = std::move(shadowMapRenderer.mPointLightPipeline);
        mDirectionalShadowPipeline = std::move(shadowMapRenderer.mDirectionalShadowPipeline);
        mRenderPass = std::move(shadowMapRenderer.mRenderPass);
        mDescriptor = std::move(shadowMapRenderer.mDescriptor);
        mUniformBuffer = std::move(shadowMapRenderer.mUniformBuffer);
        mUniformData = std::move(shadowMapRenderer.mUniformData);
        mSampler = std::move(shadowMapRenderer.mSampler);
        mCamera = std::move(shadowMapRenderer.mCamera);

        return *this;
    }
    ShadowMapRenderer() = default;
    ShadowMapRenderer(const Renderer &renderer)
    {
        if (GraphicsContext::HasBindedContext())
            Create(renderer);
    }
    ~ShadowMapRenderer()
    {
        Destroy();
    }

    void GeneratePointLightShadowMap(Light &light, const std::vector<RenderCommand> &renderCommand);
    void GenerateDirectionalLightShadowMap(Light &light, const std::vector<RenderCommand> &renderCommand);
    void GenerateSpotLightShadowMap(Light &light, const std::vector<RenderCommand> &renderCommand);

    glm::mat4 GetDirectionalProjection(const Light &light, uint32_t cascadeIndex) const;
    glm::mat4 GetPointProjection(const Light &light, const glm::vec3 &front, const glm::vec3 &up) const;

    glm::mat4 GetTightlyBoundedMatrix(const Light &light, const Camera &camera) const;

    void GenerateShadowMap(Light &light, const std::vector<RenderCommand> &renderCommand);

private:
    void Create(const Renderer &renderer);
    void Destroy();

    CommandBuffer mCommandBuffer;
    Shader mPointLightPipeline;
    Shader mDirectionalShadowPipeline;
    RenderPass mRenderPass;
    Descriptor mDescriptor;
    UniformBuffer mUniformBuffer;
    ShadowMapUniformData mUniformData;
    Sampler mSampler;
    Camera mCamera;
};

class Light
{
public:
    const glm::vec3 &GetPosition() const;
    const glm::vec3 &GetDirection() const;
    const glm::vec3 &GetColor() const;
    uint32_t GetShadowMapResolution() const;
    float GetOuterCosinAngle() const;
    float GetInnerCosinAngle() const;
    float GetIntensity() const;
    const Image &GetShadowMap() const;
    LightType GetType() const;

    void SetPosition(const glm::vec3 &position);
    void SetDirection(const glm::vec3 &direction);
    void SetColor(const glm::vec3 &color);
    void SetOuterCosinAngle(float outerCosinAngle);
    void SetInnerCosinAngle(float innerCosinAngle);
    void SetShadowMapResolution(uint32_t resolution);
    void SetIntensity(float intensity);
    void SetType(LightType type);
    void SetCamera(const Camera &camera);

    bool IsShadowMapOutdated() const;

    Light() = default;
    Light(const Light &light) = delete;
    ~Light()
    {
    }
    Light(Light &&light) noexcept
    {
        mPosition = light.mPosition;
        mDirection = light.mDirection;
        mColor = light.mColor;

        mOuterCosinAngle = light.mOuterCosinAngle;
        mInnerCosinAngle = light.mInnerCosinAngle;
        mIntensity = light.mIntensity;

        mShadowMapOutdated = light.mShadowMapOutdated;
        mShadowMapCreated = light.mShadowMapCreated;
        mIsCubeMap = light.mIsCubeMap;

        mShadowMap = std::move(light.mShadowMap);

        mType = light.mType;

        mCamera = light.mCamera;
        mUseTightMatrix = light.mUseTightMatrix;

        mFrameBuffers = std::move(light.mFrameBuffers);
        mImageViews = std::move(light.mImageViews);

        mShadowMapResolution = light.mShadowMapResolution;
    }

    Light &operator=(Light &&light) noexcept
    {
        mPosition = light.mPosition;
        mDirection = light.mDirection;
        mColor = light.mColor;

        mOuterCosinAngle = light.mOuterCosinAngle;
        mInnerCosinAngle = light.mInnerCosinAngle;
        mIntensity = light.mIntensity;

        mShadowMapOutdated = light.mShadowMapOutdated;
        mShadowMapCreated = light.mShadowMapCreated;
        mIsCubeMap = light.mIsCubeMap;

        mShadowMap = std::move(light.mShadowMap);

        mType = light.mType;

        mCamera = light.mCamera;
        mUseTightMatrix = light.mUseTightMatrix;

        mFrameBuffers = std::move(light.mFrameBuffers);
        mImageViews = std::move(light.mImageViews);

        mShadowMapResolution = light.mShadowMapResolution;

        return *this;
    }

private:
    friend class Editor;
    friend class ShadowMapRenderer;

    glm::vec3 mPosition = glm::vec3(0, 0, 0);
    glm::vec3 mDirection = glm::vec3(0, -1, 0);
    glm::vec3 mColor = glm::vec3(1, 1, 1);

    float mOuterCosinAngle = 0.5;
    float mInnerCosinAngle = 0.64278761;
    float mIntensity = 1;

    bool mShadowMapOutdated = true;
    bool mShadowMapCreated = false;
    bool mIsCubeMap = false;

    Image mShadowMap;
    // ImageDeprecated mShadowMap;
    LightType mType = LightType::PointLight;

    Camera mCamera;
    bool mUseTightMatrix = false;

    std::vector<FrameBuffer> mFrameBuffers;
    std::vector<ImageView> mImageViews;

    uint32_t mShadowMapResolution = 1024;

private:
    void GeneratePointLightShadowMap(const std::vector<RenderCommand> &renderCommand);
    void GenerateDirectionalLightShadowMap(const std::vector<RenderCommand> &renderCommand);
    void GenerateSpotLightShadowMap(const std::vector<RenderCommand> &renderCommand);

    glm::mat4 GetTightlyBoundedMatrix(const Camera &camera) const;
};