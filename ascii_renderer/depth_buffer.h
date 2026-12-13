#pragma once

#include <vector>

#include "core\utils\utility_classes.h"

namespace core
{

class DepthBuffer : utils::NonCopyable
{
public:
    DepthBuffer(size_t width, size_t height);
    void Resize(size_t width, size_t height);
    void Clear();
    bool DepthTest(size_t x, size_t y, float depth);

private:
    size_t width_{};
    size_t height_{};
    std::vector<float> buffer_;
};

} // namespace core