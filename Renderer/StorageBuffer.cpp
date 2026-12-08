#include "StorageBuffer.hpp"
#include <cstring>

StorageBuffer &StorageBuffer::operator=(StorageBuffer &&buffer) noexcept
{
    Destroy();

    mBuffer = std::move(buffer.mBuffer);
    mStagingBuffer = std::move(buffer.mStagingBuffer);

    return *this;
}

StorageBuffer::StorageBuffer(StorageBuffer &&buffer) noexcept
{
    mBuffer = std::move(buffer.mBuffer);
    mStagingBuffer = std::move(buffer.mStagingBuffer);
}

StorageBuffer::StorageBuffer(size_t size, void *data)
{
    Create(data, size);
}

StorageBuffer::~StorageBuffer()
{
    Destroy();
}

void StorageBuffer::Create(void *data, size_t size)
{
    mStagingBuffer = Buffer(size, BufferUsage::TransferSource, MemoryProperty::HostCoherent | MemoryProperty::HostVisible);
    mBuffer = Buffer(size, BufferUsage::Storage | BufferUsage::TransferDestination, MemoryProperty::DeviceLocal);

    if (data != nullptr)
    {
        SetData(data, size);
    }
}

void StorageBuffer::SetData(void *data, size_t size)
{
    memcpy(mStagingBuffer.GetMap(), data, size);
    TransferBufferData(mStagingBuffer, mBuffer);
}

void StorageBuffer::Destroy()
{
}

const Buffer &StorageBuffer::GetBuffer() const
{
    return mBuffer;
}
