#include "Synchronization.hpp"
#include "Renderer/GraphicsContext.hpp"

void Semaphore::Create(bool create)
{
    if (!GraphicsContext::HasBindedContext() || create == false)
        return;

    VkSemaphoreCreateInfo createInfo =
        {
            .sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO,
    };

    VkDevice device = GraphicsContext::GetCurrentContext().GetDevice();

    vkCreateSemaphore(device, &createInfo, nullptr, &mHandle);
}

void Semaphore::Destroy()
{
    vkDestroySemaphore(GraphicsContext::GetCurrentContext().GetDevice(), mHandle, nullptr);
}
VkSemaphore Semaphore::GetHandle() const
{
    return mHandle;
}

void Fence::Create(bool signaled)
{
    if (!GraphicsContext::HasBindedContext())
        return;

    VkFenceCreateFlags flag = 0;
    if (signaled)
    {
        flag = VK_FENCE_CREATE_SIGNALED_BIT;
    }

    VkFenceCreateInfo createInfo =
        {
            .sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO,
            .flags = flag};

    vkCreateFence(GraphicsContext::GetCurrentContext().GetDevice(), &createInfo, nullptr, &mHandle);
}

void Fence::Destroy()
{
    vkDestroyFence(GraphicsContext::GetCurrentContext().GetDevice(), mHandle, nullptr);
}
VkFence Fence::GetHandle() const
{
    return mHandle;
}
