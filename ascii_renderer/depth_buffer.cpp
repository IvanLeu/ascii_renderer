#include "depth_buffer.h"

#include <limits>

namespace core
{

DepthBuffer::DepthBuffer(size_t width, size_t height)
    : width_(width), height_(height),
      buffer_(width_ * height_, std::numeric_limits<float>::infinity())
{
}

void DepthBuffer::Resize(size_t width, size_t height) 
{
    if (width == width_ && height == height_)
        return;

    width_ = width;
    height_ = height;

    buffer_.resize(width_ * height_);
    Clear();
}

void DepthBuffer::Clear() 
{
    std::fill(buffer_.begin(), buffer_.end(),
                std::numeric_limits<float>::infinity());
}

bool DepthBuffer::DepthTest(size_t x, size_t y, float depth)
{
    auto& cur = buffer_[y * width_ + x];
    if (cur > depth)
    {
        cur = depth;
        return true;
    }
    return false;
}

} // namespace core