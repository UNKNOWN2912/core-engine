#pragma once
#include "Core/Window.hpp"
#include "Renderer/Types.hpp"
#include <vulkan/vulkan.h>

struct QueueIndices
{
    uint32_t graphics = UINT32_MAX, transfer = UINT32_MAX, compute = UINT32_MAX;
};

struct Queues
{
    VkQueue graphics, transfer, compute;
};

struct GraphicsLimits
{
    struct Device
    {
        uint32_t memoryCapacity = 0;
        bool bindlessSupported = false;
    } device;
};

class GraphicsContext
{
public:
    GraphicsContext() = default;
    GraphicsContext(const GraphicsContext &) = delete;
    GraphicsContext(GraphicsContext &&context) noexcept
    {
        if (mCurrentContext == &context)
        {
            SetAsCurrentContext();
        }

        mInstance = context.mInstance;
        mPhysicalDevice = context.mPhysicalDevice;
        mDevice = context.mDevice;
        mQueueIndices = context.mQueueIndices;
        mQueues = context.mQueues;
        mCommandPool = context.mCommandPool;
        mMessenger = context.mMessenger;
        mLimits = context.mLimits;

        context.mInstance = VK_NULL_HANDLE;
        context.mPhysicalDevice = VK_NULL_HANDLE;
        context.mDevice = VK_NULL_HANDLE;
        context.mQueueIndices = {};
        context.mQueues = {};
        context.mCommandPool = VK_NULL_HANDLE;
        context.mMessenger = VK_NULL_HANDLE;
        context.mLimits = {};
    }
    GraphicsContext &operator=(const GraphicsContext &context) = delete;
    GraphicsContext &operator=(GraphicsContext &&context) noexcept
    {
        Destroy();

        if (mCurrentContext == &context)
        {
            SetAsCurrentContext();
        }

        mInstance = context.mInstance;
        mPhysicalDevice = context.mPhysicalDevice;
        mDevice = context.mDevice;
        mQueueIndices = context.mQueueIndices;
        mQueues = context.mQueues;
        mCommandPool = context.mCommandPool;
        mMessenger = context.mMessenger;
        mLimits = context.mLimits;

        context.mInstance = VK_NULL_HANDLE;
        context.mPhysicalDevice = VK_NULL_HANDLE;
        context.mDevice = VK_NULL_HANDLE;
        context.mQueueIndices = {};
        context.mQueues = {};
        context.mCommandPool = VK_NULL_HANDLE;
        context.mMessenger = VK_NULL_HANDLE;
        context.mLimits = {};

        return *this;
    }
    GraphicsContext(DeviceType deviceType)
    {
        Create(deviceType);
    }
    ~GraphicsContext()
    {
        Destroy();
    }

    VkInstance GetInstance() const;
    VkPhysicalDevice GetPhysicalDevice() const;
    VkDevice GetDevice() const;
    QueueIndices GetQueueIndices() const;
    Queues GetQueues() const;
    VkCommandPool GetCommandPool() const;
    VkDebugUtilsMessengerEXT GetMessenger() const;
    const GraphicsLimits &GetLimits();

    static const GraphicsContext &GetCurrentContext();
    static const bool HasBindedContext()
    {
        return mCurrentContext;
    }

    void SetAsCurrentContext();

private:
    void Create(DeviceType deviceType);
    void Destroy();

private:
    static GraphicsContext *mCurrentContext;

    VkInstance mInstance = VK_NULL_HANDLE;
    VkPhysicalDevice mPhysicalDevice = VK_NULL_HANDLE;
    VkDevice mDevice = VK_NULL_HANDLE;
    QueueIndices mQueueIndices = {};
    Queues mQueues = {};
    VkCommandPool mCommandPool = VK_NULL_HANDLE;
    VkDebugUtilsMessengerEXT mMessenger = VK_NULL_HANDLE;
    GraphicsLimits mLimits = {};
};
