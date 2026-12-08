#pragma once
#include <vulkan/vulkan.h>

class Semaphore
{
public:
    Semaphore(const Semaphore &) = delete;
    Semaphore(Semaphore &&semaphore) noexcept
    {
        mHandle = semaphore.mHandle;
        semaphore.mHandle = VK_NULL_HANDLE;
    }
    Semaphore &operator=(const Semaphore &) = delete;
    Semaphore &operator=(Semaphore &&semaphore) noexcept
    {
        Destroy();
        mHandle = semaphore.mHandle;
        semaphore.mHandle = VK_NULL_HANDLE;

        return *this;
    }
    Semaphore(bool create = false)
    {
        Create(create);
    }
    ~Semaphore()
    {
        Destroy();
    }

    VkSemaphore GetHandle() const;

private:
    void Create(bool create);
    void Destroy();

    VkSemaphore mHandle = VK_NULL_HANDLE;
};

class Fence
{
public:
    Fence() = default;
    Fence(const Fence &) = delete;
    Fence(Fence &&fence)
    {
        mHandle = fence.mHandle;
        fence.mHandle = VK_NULL_HANDLE;
    }
    Fence &operator=(const Fence &) = delete;
    Fence &operator=(Fence &&fence)
    {
        Destroy();

        mHandle = fence.mHandle;
        fence.mHandle = VK_NULL_HANDLE;

        return *this;
    }
    Fence(bool signaled)
    {
        Create(signaled);
    }

    VkFence GetHandle() const;

private:
    void Create(bool signaled);
    void Destroy();
    VkFence mHandle = VK_NULL_HANDLE;
};