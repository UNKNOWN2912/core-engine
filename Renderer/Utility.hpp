#pragma once
#include "Renderer/Types.hpp"
#include <glm/glm.hpp>
#include <vector>
#include <vulkan/vulkan.h>

class Buffer
{
public:
    Buffer() {}
    Buffer(const Buffer &) = delete;
    Buffer(Buffer &&buffer) noexcept
    {
        mHandle = buffer.mHandle;
        mMemory = buffer.mMemory;
        mCapacity = buffer.mCapacity;
        mMap = buffer.mMap;
        mDevice = buffer.mDevice;

        buffer.mHandle = VK_NULL_HANDLE;
        buffer.mMemory = VK_NULL_HANDLE;
        buffer.mDevice = VK_NULL_HANDLE;
        buffer.mCapacity = 0;
        buffer.mMap = nullptr;
    }
    Buffer &operator=(const Buffer &) = delete;
    Buffer &operator=(Buffer &&buffer) noexcept
    {
        Destroy();

        mHandle = buffer.mHandle;
        mMemory = buffer.mMemory;
        mCapacity = buffer.mCapacity;
        mMap = buffer.mMap;
        mDevice = buffer.mDevice;

        buffer.mHandle = VK_NULL_HANDLE;
        buffer.mMemory = VK_NULL_HANDLE;
        buffer.mDevice = VK_NULL_HANDLE;
        buffer.mCapacity = 0;
        buffer.mMap = nullptr;

        return *this;
    }
    ~Buffer()
    {
        Destroy();
    }

    Buffer(size_t size, BufferUsage usage, MemoryProperty memoryProperties)
    {
        Create(size, usage, memoryProperties);
    }

    VkBuffer GetHandle() const
    {
        return mHandle;
    }

    VkDeviceMemory GetMemory() const
    {
        return mMemory;
    }

    size_t GetCapacity() const
    {
        return mCapacity;
    }

    void *GetMap() const
    {
        return mMap;
    }

private:
    void Create(size_t size, BufferUsage usage, MemoryProperty memoryProperties);
    void Destroy()
    {
        if (mDevice == VK_NULL_HANDLE)
            return;
        vkDestroyBuffer(mDevice, mHandle, nullptr);
        vkFreeMemory(mDevice, mMemory, nullptr);
    }

private:
    VkBuffer mHandle = VK_NULL_HANDLE;
    VkDeviceMemory mMemory = VK_NULL_HANDLE;
    VkDevice mDevice = VK_NULL_HANDLE;
    size_t mCapacity = 0;
    void *mMap = nullptr;
};

struct ImageDeprecated
{
    VkImage handle = VK_NULL_HANDLE;
    VkDeviceMemory memory = VK_NULL_HANDLE;
    VkImageView view = VK_NULL_HANDLE;
    VkDeviceSize memorySize = 0;
    glm::uvec2 size = {0, 0};
    ImageFormat format;
};

uint32_t FindMemoryTypeIndex(uint32_t typeBits, VkMemoryPropertyFlags memoryProperties);

Buffer CreateBuffer(size_t size, BufferUsage usage, MemoryProperty memoryProperties);
void DestroyBuffer(Buffer &buffer);
void TransferBufferData(const Buffer &srcBuffer, Buffer &dstBuffer);

ImageDeprecated CreateImage(const glm::uvec2 &size, ImageFormat format, ImageUsage usage, ImageAspect aspect, MemoryProperty memoryProperty, SampleCount sampleCount, uint32_t layerCount = 1, uint32_t mipmapCount = 1);
ImageDeprecated CreateCubeMapImage(const glm::uvec2 &size, ImageFormat format, ImageUsage usage, ImageAspect aspect, MemoryProperty memoryProperty, SampleCount sampleCount);
void DestroyImage(ImageDeprecated &image);

VkImageView CreateImageView(VkImage image, ImageFormat format, ImageAspect aspect);

VkCommandBuffer AllocateCommandBuffer(VkCommandPool commandPool);
void BeginCommandBuffer(VkCommandBuffer commandBuffer, bool singleUse);
void EndCommandBuffer(VkCommandBuffer commandBuffer);
void ExecuteCommandBuffer(VkCommandBuffer commandBuffer, VkQueue queue);
VkShaderModule CreateShaderModuleFromMemory(VkDevice device, const std::vector<uint32_t> &code);
VkShaderModule CreateShaderFromFile(VkDevice device, const char *filename);
VkCommandPool CreateCommandPool();

VkDescriptorSetLayout CreateDescriptorSetLayout(std::initializer_list<VkDescriptorSetLayoutBinding> bindings);
VkDescriptorPool CreateDescriptorPool(std::initializer_list<VkDescriptorPoolSize> sizes, uint32_t maxSets);
VkDescriptorSet AllocateDescriptorSet(VkDescriptorSetLayout setLayout, VkDescriptorPool descriptorPool);
VkPipelineLayout CreatePipelineLayout(std::initializer_list<VkDescriptorSetLayout> setLayouts, std::initializer_list<VkPushConstantRange> pushConstant);

void TransitionImageLayout(ImageLayout oldLayout, ImageLayout newLayout, ImageAspect aspectMask, const ImageDeprecated &image);
void TransferImageData(const Buffer &srcBuffer, ImageDeprecated &dstImage, ImageAspect aspectMask);
