#include "InstanceBuffer.hpp"
#include "Core/Macro.hpp"
#include <memory.h>

void InstanceBuffer::SetData(void *data, size_t size)
{
    CHROME_TRACE_FUNCTION();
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

void InstanceBuffer::Destroy()
{

    mBuffer = {};
    mStagingBuffer = {};
    mSize = 0;
}
