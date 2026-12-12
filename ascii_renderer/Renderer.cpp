#include "renderer.h"
#include "core\utils\exception.h"

#include <assert.h>
#include <string_view>
#include <format>

namespace core
{

Renderer::Renderer()
{
    HANDLE hOutput = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOutput == INVALID_HANDLE_VALUE)
    {
        throw HR_EXCEPTION_LAST;
    }

    CONSOLE_SCREEN_BUFFER_INFO csbi;
    if (!GetConsoleScreenBufferInfo(hOutput, &csbi))
    {
        throw HR_EXCEPTION_LAST;
    }
    width_ = csbi.srWindow.Right - csbi.srWindow.Left + 1;
    height_ = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
    cellBuffer_.resize(width_ * height_);
    ResizeFrameBuffer();

    CONSOLE_FONT_INFO fontInfo;
    if (!GetCurrentConsoleFont(hOutput, FALSE, &fontInfo))
    {
        throw HR_EXCEPTION_LAST;
    }
    COORD fontSize = GetConsoleFontSize(hOutput, fontInfo.nFont);
    if (fontSize.X == 0 && fontSize.Y == 0)
    {
        throw HR_EXCEPTION_LAST;
    }

    fontSize.X = fontSize.X <= 0 ? 8 : fontSize.X;

    charAspecRatio_ = (float)fontSize.X / (float)fontSize.Y;

    consoleScreenBuffer_ =
        CreateConsoleScreenBuffer(GENERIC_READ | GENERIC_WRITE, 0, nullptr,
                                  CONSOLE_TEXTMODE_BUFFER, NULL);

    if (consoleScreenBuffer_ == INVALID_HANDLE_VALUE)
    {
        throw HR_EXCEPTION_LAST;
    }

    DWORD mode = 0;
    if (!GetConsoleMode(consoleScreenBuffer_, &mode))
    {
        throw HR_EXCEPTION_LAST;
    }

    mode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;

    if (!SetConsoleMode(consoleScreenBuffer_, mode))
    {
        throw HR_EXCEPTION_LAST;
    }

    if (!SetConsoleActiveScreenBuffer(consoleScreenBuffer_))
    {
        throw HR_EXCEPTION_LAST;
    }
}

Renderer::~Renderer() { CloseHandle(consoleScreenBuffer_); }

void Renderer::BeginFrame()
{
    frameBuffer_.clear();

    Cell cell{.c = ' ', .col = {}};
    std::fill(cellBuffer_.begin(), cellBuffer_.end(), cell);
}

void Renderer::EndFrame()
{
    const auto nBytes = FillFrameBuffer();

    DWORD dwBytesWritten = 0;
    const auto res =
        WriteConsole(consoleScreenBuffer_, frameBuffer_.data(),
                     static_cast<DWORD>(nBytes), &dwBytesWritten, NULL);
    if (!res)
    {
        throw HR_EXCEPTION_LAST;
    }
}

void Renderer::Resize(int width, int height)
{
    if (width_ == width && height_ == height)
    {
        return;
    }

    width_ = width;
    height_ = height;

    cellBuffer_.resize(width_ * height_);
    if (!SetConsoleScreenBufferSize(
            consoleScreenBuffer_,
            COORD(static_cast<SHORT>(width_), static_cast<SHORT>(height_))))
    {
        throw HR_EXCEPTION_LAST;
    }

    ResizeFrameBuffer();
}

void Renderer::PutChar(int x, int y, char c) { PutChar(x, y, c, colors::White); }

void Renderer::PutChar(int x, int y, char c, Color col)
{
    assert(x >= 0 && x < width_);
    assert(y >= 0 && y < height_);
    cellBuffer_[y * width_ + x] = Cell{.c = c, .col = col};
}

const Renderer::Cell& Renderer::GetChar(int x, int y)
{
    assert(x >= 0 && x < width_);
    assert(y >= 0 && y < height_);
    return cellBuffer_[y * width_ + x];
}

int Renderer::GetWidth() const noexcept { return width_; }

int Renderer::GetHeight() const noexcept { return height_; }

float Renderer::GetFontAspectRatio() const noexcept { return charAspecRatio_; }

float Renderer::GetAspectRatio() const noexcept
{
    return (static_cast<float>(GetWidth()) / static_cast<float>(GetHeight())) *
           GetFontAspectRatio();
}

void Renderer::ResizeFrameBuffer() 
{
    constexpr auto AnsiForegroundColorCodeLength = 19u;
    constexpr auto AnsiCursorResetCodeLength = 3u;
    constexpr auto AnsiColorResetCodeLength = 4u;

    const auto newSize =
        width_ * height_ * (AnsiForegroundColorCodeLength + sizeof(char)) +
        AnsiCursorResetCodeLength + AnsiColorResetCodeLength;

    frameBuffer_.reserve(newSize);
}

size_t Renderer::FillFrameBuffer() 
{
    constexpr std::string_view ResetCursorCode = "\x1b[H";  
    constexpr std::string_view ResetColorCode = "\x1b[0m"; 

    frameBuffer_.append_range(ResetCursorCode);

    for (size_t i = 0u; i < cellBuffer_.size(); ++i)
    {
        if (i == 0 || cellBuffer_[i - 1].col != cellBuffer_[i].col)
        {
            const auto& cur = cellBuffer_[i];
            std::format_to(std::back_inserter(frameBuffer_),
                           "\x1b[38;2;{};{};{}m", cur.col.r, cur.col.g,
                           cur.col.b);
        }
        frameBuffer_.push_back(cellBuffer_[i].c);
    }

    frameBuffer_.append_range(ResetColorCode);

    return frameBuffer_.size();
}

} // namespace core