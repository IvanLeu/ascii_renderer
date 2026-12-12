#pragma once

#include "core\utils\utility_classes.h"
#include "color.h"

#include <Windows.h>
#include <vector>

namespace core
{

class Renderer : private utils::NonCopyable
{
private:
    struct Cell
    {
        char c;
        Color col;
    };

public:
    Renderer();
    ~Renderer();
    void BeginFrame();
    void EndFrame();
    void Resize(int width, int height);
    void PutChar(int x, int y, char c);
    void PutChar(int x, int y, char c, Color col);
    const Cell& GetChar(int x, int y);
    int GetWidth() const noexcept;
    int GetHeight() const noexcept;
    float GetFontAspectRatio() const noexcept;
    float GetAspectRatio() const noexcept;

private:
    void ResizeFrameBuffer();
    size_t FillFrameBuffer();

private:
    float charAspecRatio_ = 1.0f;
    int width_ = 0;
    int height_ = 0;
    HANDLE consoleScreenBuffer_ = NULL;
    std::vector<Cell> cellBuffer_;
    std::vector<char> frameBuffer_;
};

} // namespace core