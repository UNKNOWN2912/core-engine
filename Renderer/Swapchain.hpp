#pragma once
#include "Renderer/GraphicsContext.hpp"
#include "Renderer/Synchronization.hpp"
#include "Renderer/Utility.hpp"
#include <vector>
#include <vulkan/vulkan.h>

class Swapchain
{
public:
    Swapchain() = default;
    Swapchain(const Swapchain &) = delete;
    Swapchain(Swapchain &&swapchain) noexcept
    {
        mImages = std::move(swapchain.mImages);
        mHandle = swapchain.mHandle;
        mSize = swapchain.mSize;
        mFormat = swapchain.mFormat;

        swapchain.mHandle = VK_NULL_HANDLE;
        swapchain.mSize = {};
        swapchain.mFormat = {};
    }
    Swapchain &operator=(const Swapchain &) = delete;
    Swapchain &operator=(Swapchain &&swapchain) noexcept
    {
        Destroy();

        mImages = std::move(swapchain.mImages);
        mHandle = swapchain.mHandle;
        mSize = swapchain.mSize;
        mFormat = swapchain.mFormat;

        swapchain.mHandle = VK_NULL_HANDLE;
        swapchain.mSize = {};
        swapchain.mFormat = {};

        return *this;
    }
    Swapchain(VkSurfaceKHR surface, ImageFormat format, ColorSpace colorSpace, PresentMode presentMode, ImageUsage usage = ImageUsage::ColorAttachment)
    {
        Create(surface, format, colorSpace, presentMode, usage);
    }
    ~Swapchain()
    {
        Destroy();
    }

    uint32_t GetNextImageIndex(const Semaphore &semaphore, const Fence &fence) const;
    ImageFormat GetFormat() const;
    VkSwapchainKHR GetHandle() const;
    const std::vector<ImageDeprecated> &GetImages() const;
    const glm::uvec2 &GetSize() const;
    uint32_t GetImageCount() const;

private:
    VkSwapchainKHR mHandle = VK_NULL_HANDLE;
    std::vector<ImageDeprecated> mImages;
    glm::uvec2 mSize;
    ImageFormat mFormat;

private:
    bool SurfaceFormatSupported(VkSurfaceKHR surface, ImageFormat format, ColorSpace colorSpace);
    void Create(VkSurfaceKHR surface, ImageFormat format, ColorSpace colorSpace, PresentMode presentMode, ImageUsage usage = ImageUsage::ColorAttachment);
    void Destroy();
};
