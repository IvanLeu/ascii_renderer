#pragma once

#include <cstdint>
#include <string>
#include <format>

namespace core
{

struct Color
{
    std::uint8_t r = 0;
    std::uint8_t g = 0;
    std::uint8_t b = 0;

    bool operator==(const Color&) const = default;
};

inline std::string ToANSIForeground(Color c)
{
    return std::format("\x1b[38;2;{};{};{}m", c.r, c.g, c.b);
}

namespace colors
{

inline constexpr Color White{.r = 255, .g = 255, .b = 255};
inline constexpr Color Black{.r = 0, .g = 0, .b = 0};
inline constexpr Color Red{.r = 255, .g = 0, .b = 0};
inline constexpr Color Green{.r = 0, .g = 255, .b = 0};
inline constexpr Color Blue{.r = 0, .g = 0, .b = 255};

}

}