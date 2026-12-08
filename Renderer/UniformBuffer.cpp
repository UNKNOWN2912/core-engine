#include "UniformBuffer.hpp"
#include "Core/Macro.hpp"
#include "Utility.hpp"
#include <cstring>

UniformBuffer::~UniformBuffer()
{
    CHROME_TRACE_FUNCTION();
    Destroy();
}

UniformBuffer::UniformBuffer(size_t size, void *data)
{
    CHROME_TRACE_FUNCTION();
    mBuffer = Buffer(size, BufferUsage::UniformBuffer, MemoryProperty::HostCoherent | MemoryProperty::HostVisible);

    if (data != nullptr)
    {
        SetData(data);
    }
}

UniformBuffer::UniformBuffer(UniformBuffer &&uniformBuffer) noexcept
{
    mBuffer = std::move(uniformBuffer.mBuffer);
}

UniformBuffer &UniformBuffer::operator=(UniformBuffer &&uniformBuffer) noexcept
{
    Destroy();

    mBuffer = std::move(uniformBuffer.mBuffer);

    return *this;
}

void UniformBuffer::Destroy()
{
}

void UniformBuffer::SetData(void *data)
{
    CHROME_TRACE_FUNCTION();
    memcpy(mBuffer.GetMap(), data, mBuffer.GetCapacity());
}

const Buffer &UniformBuffer::GetBuffer() const
{
    return mBuffer;
}
