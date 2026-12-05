#include "application.h"
#include "core\tracer\tracer_macros.h"
#include "core\utils\assert.h"
#include "event.h"

#include <glm\vec3.hpp>
#include <algorithm>
#include <array>
#include <cmath>

namespace core
{

namespace
{

char GetShadeCharacter(const glm::vec3& spherePos, const glm::vec3& fragPos,
                       const glm::vec3& lightDir)
{
    static constexpr std::array shades = {
        ' ', '.', ',', ':', '-', '~', '=', '+',
        'o', '*', '#', '8', '%', 'B', 'M', '@'};

    const auto normal = glm::normalize(fragPos - spherePos);
    const float intensity = glm::dot(normal, lightDir);
    const float intensityNormalized = std::clamp(intensity, 0.0f, 1.0f);
    const int index = static_cast<int>(
        intensityNormalized * static_cast<float>(shades.size() - 1));

    return shades[index];
}

}

Application::Application()
    : camera_(renderer_.GetWidth(), renderer_.GetHeight(),
              renderer_.GetFontAspectRatio(), 45.0f, 0.1f, 100.0f)
{
    const auto handler = []() { std::exit(0); };
    EventHandler::SetCtrlHandler(CTRL_CLOSE_EVENT, handler);
}

Application::~Application()
{}

int Application::Run()
{
    while (running_)
    {
        if (!consoleWnd_.IsFocused())
        {
            EventHandler::ProcessConsoleEvents();
        }

        if (const auto opt = consoleWnd_.ProcessMessages())
        {
            running_ = false;
            return *opt;
        }

        float dt = timer_.Mark();
        Update_(dt);
        ComposeFrame_();
    }

    return 0;
}

void Application::Update_(float dt)
{
    auto [width, height] = EventHandler::GetConsoleSize();
    if (width != 0 && height != 0)
    {
        renderer_.Resize(width, height);
        camera_.Resize(width, height, renderer_.GetAspectRatio());
    }

    while (auto e = EventHandler::ReadKeyboard())
    {
        if (e->IsPressed())
        {
            if (e->code == VK_ESCAPE)
            {
                if (!consoleWnd_.CursorEnabled())
                {
                    consoleWnd_.EnableCursor();
                    EventHandler::DisableRaw();
                }
                else
                {
                    consoleWnd_.DisableCursor();
                    EventHandler::EnableRaw();
                }
            }
        }
    }

    glm::vec3 dir{0.0f};
    if (EventHandler::KeyIsPressed('W'))
    {
        dir.z += 1.0f;
    }
    if (EventHandler::KeyIsPressed('A'))
    {
        dir.x -= 1.0f;
    }
    if (EventHandler::KeyIsPressed('S'))
    {
        dir.z -= 1.0f;
    }
    if (EventHandler::KeyIsPressed('D'))
    {
        dir.x += 1.0f;
    }
    if (EventHandler::KeyIsPressed('E'))
    {
        dir.y -= 1.0f;
    }
    if (EventHandler::KeyIsPressed('Q'))
    {
        dir.y += 1.0f;
    }

    int deltaX = 0;
    int deltaY = 0;
    while (const auto& raw = EventHandler::ReadRawDelta())
    {
        deltaX = raw->x;
        deltaY = raw->y;
    }

    if (!consoleWnd_.CursorEnabled())
    {
        camera_.Move(dt, dir);
        camera_.Rotate(dt, static_cast<float>(deltaX),
                       static_cast<float>(deltaY));
        camera_.Update();
    }
}

void Application::DrawSphere(const Sphere& sphere)
{
    const auto LightDir =
        glm::normalize(glm::vec3{-1.0f, 1.0f, 1.0f});

    for (int y = 0; y < renderer_.GetHeight(); ++y)
    {
        for (int x = 0; x < renderer_.GetWidth(); ++x)
        {

            glm::vec3 dir =
                camera_.GetRayDirections()[x + y * renderer_.GetWidth()];

            glm::vec3 origin = camera_.GetPosition() - sphere.pos;

            constexpr const float a = 1.0f;
            const float b = 2.0f * glm::dot(origin, dir);
            const float c = glm::dot(origin, origin) - sphere.r * sphere.r;

            const float D = b * b - 4 * a * c;
            if (D < 0.0f)
            {
                continue;
            }

            const float closestHitLen = (-b - std::sqrt(D)) / (2.0f * a);

            if (closestHitLen <= 0.0f)
            {
                continue;
            }

            const auto closestHitVec = origin + dir * closestHitLen;
            char shade = GetShadeCharacter(sphere.pos, closestHitVec, LightDir);

            renderer_.PutChar(x, y, shade);
        }
    }
}

void Application::ComposeFrame_()
{
    renderer_.BeginFrame();

    DrawSphere(sphere_);

    renderer_.EndFrame();
}

} // namespace core
