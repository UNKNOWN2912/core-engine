#pragma once

#include "Renderer/Utility.hpp"
#include <cstring>
class InstanceBuffer
{
public:
    InstanceBuffer() = default;
    InstanceBuffer(const InstanceBuffer &) = delete;
    InstanceBuffer(InstanceBuffer &&instanceBuffer) noexcept
    {
        mStagingBuffer = std::move(mStagingBuffer);
        mBuffer = std::move(mBuffer);
    }
    InstanceBuffer &operator=(const InstanceBuffer &) = delete;
    InstanceBuffer &operator=(InstanceBuffer &&instanceBuffer) noexcept
    {
        Destroy();

        mStagingBuffer = std::move(instanceBuffer.mStagingBuffer);
        mBuffer = std::move(instanceBuffer.mBuffer);
        mSize = instanceBuffer.mSize;

        return *this;
    }
    InstanceBuffer(void *data, size_t size)
    {
        if (mStagingBuffer.GetCapacity() < size || mStagingBuffer.GetHandle() == VK_NULL_HANDLE)
        {
            mStagingBuffer = Buffer(size, BufferUsage::TransferSource, MemoryProperty::HostVisible | MemoryProperty::HostCoherent);
        }

        if (mBuffer.GetCapacity() < size || mBuffer.GetHandle() == VK_NULL_HANDLE)
        {
            mBuffer = Buffer(size, BufferUsage::VertexBuffer | BufferUsage::Storage | BufferUsage::TransferDestination, MemoryProperty::DeviceLocal);
        }

        if (data != nullptr)
            memcpy(mStagingBuffer.GetMap(), data, size);
        else
            memset(mStagingBuffer.GetMap(), 0, size);

        TransferBufferData(mStagingBuffer, mBuffer);
    }
    ~InstanceBuffer()
    {
        Destroy();
    }
    void SetData(void *data, size_t size);

    const Buffer &GetBuffer() const
    {
        return mBuffer;
    }

private:
    void Destroy();

private:
    friend class Renderer;
    Buffer mStagingBuffer;
    Buffer mBuffer;

    size_t mSize = 0;
};