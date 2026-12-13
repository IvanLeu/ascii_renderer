#include "application.h"
#include "core\tracer\tracer_macros.h"
#include "core\utils\assert.h"
#include "core\math\ray.h"
#include "event.h"

#include <glm\vec3.hpp>
#include <algorithm>
#include <array>
#include <cmath>

namespace core
{

namespace
{

char GetShadeCharacter(const glm::vec3& normal,
                       const glm::vec3& lightDir)
{
    static constexpr std::array shades = {
        ' ', '.', ',', ':', '-', '~', '=', '+',
        'o', '*', '#', '8', '%', 'B', 'M', '@'};

    const float intensity = glm::dot(normal, lightDir);
    const float intensityNormalized = std::clamp(intensity, 0.0f, 1.0f);
    const int index = static_cast<int>(
        intensityNormalized * static_cast<float>(shades.size() - 1));

    return shades[index];
}

}

Application::Application()
    : camera_(renderer_.GetWidth(), renderer_.GetHeight(),
              renderer_.GetFontAspectRatio(), 45.0f, 0.1f, 100.0f),
      depth_buffer_(renderer_.GetWidth(), renderer_.GetHeight())
{
    const auto handler = [] { std::exit(0); };
    EventHandler::SetCtrlHandler(CTRL_CLOSE_EVENT, handler);

    camera_.SetPosition(glm::vec3{0.0f, -2.0f, 4.0f});

    spheres_.resize(2);
    spheres_[0].r = 1.0f;
    spheres_[0].pos = {0.0f, 0.0f, -2.0f};
    spheres_[0].color = {.r = 255, .g = 0, .b = 0};
    spheres_[1].r = 1.0f;
    spheres_[1].pos = {0.0f, -3.0f, -2.0f};
    spheres_[1].color = {.r = 128, .g = 0, .b = 128};

    cube_.pos = {-3, 0.0f, -2.0f};

    mesh = io::obj::ParseObj("assets\\snowman\\lowpoly_snowman.obj");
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
        depth_buffer_.Resize(width, height);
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

void Application::Draw()
{
    using namespace math;

    for (int y = 0; y < renderer_.GetHeight(); ++y)
    {
        for (int x = 0; x < renderer_.GetWidth(); ++x)
        {
            Ray r;
            r.dir = camera_.GetRayDirections()[x + y * renderer_.GetWidth()];
            r.origin = camera_.GetPosition();

            for (const auto& sphere : spheres_)
            {
                const auto hitOptional = sphere.Intersect(r);
                if (!hitOptional.has_value())
                {
                    continue;
                }

                const auto [hitVec, hitLen] = hitOptional.value();

                if (!depth_buffer_.DepthTest(x, y, hitLen))
                    continue;

                const auto normal = glm::normalize(hitVec - sphere.pos);
                char shade = GetShadeCharacter(normal, dir_light_.dir);
                renderer_.PutChar(x, y, shade, sphere.color);
            }

            for (const auto& triangle : cube_.GetTriangles())
            {
                float t, u, v;
                if (triangle.Intersect(r, t, u, v))
                {
                    if (!depth_buffer_.DepthTest(x, y, t))
                        continue;

                    glm::vec3 v0v1 = triangle.v1 - triangle.v0;
                    glm::vec3 v0v2 = triangle.v2 - triangle.v0;

                    glm::vec3 normal = glm::normalize(glm::cross(v0v1, v0v2));

                    char shade = GetShadeCharacter(normal, dir_light_.dir);
                    renderer_.PutChar(x, y, shade);
                }
            }

            struct MeshTriangle
            {
                Triangle t;
                io::mtl::Material* mtl = nullptr;
            };

            std::vector<MeshTriangle> triangles;
            for (const auto& group : mesh.groups)
            {
                for (size_t i = 0ull; i < group.face_vertices.size(); i += 3)
                {
                    MeshTriangle mt;
                    mt.t.v0 = mesh.vertices[group.face_vertices[i].v_index];
                    mt.t.v1 = mesh.vertices[group.face_vertices[i + 1].v_index];
                    mt.t.v2 = mesh.vertices[group.face_vertices[i + 2].v_index];

                    mt.t.v0.y = -mt.t.v0.y;
                    mt.t.v1.y = -mt.t.v1.y;
                    mt.t.v2.y = -mt.t.v2.y;

                    mt.mtl = group.face_vertices[i].material;

                    triangles.push_back(mt);
                }
            }

            for (const auto& [triangle, mtl] : triangles)
            {
                float t, u, v;
                if (triangle.Intersect(r, t, u, v))
                {
                    if (!depth_buffer_.DepthTest(x, y, t))
                        continue;

                    //glm::vec3 v0v1 = triangle.v1 - triangle.v0;
                    //glm::vec3 v0v2 = triangle.v2 - triangle.v0;

                    //glm::vec3 normal = glm::normalize(glm::cross(v0v1, v0v2));

                    //char shade = GetShadeCharacter(normal, dir_light_.dir);

                    Color c;
                    c.r = static_cast<std::uint8_t>(255.0f * mtl->diffuse.r);
                    c.g = static_cast<std::uint8_t>(255.0f * mtl->diffuse.g);
                    c.b = static_cast<std::uint8_t>(255.0f * mtl->diffuse.b);

                    renderer_.PutChar(x, y, '@', c);
                }
            }
        }
    }
}

void Application::ComposeFrame_()
{
    depth_buffer_.Clear();
    renderer_.BeginFrame();

    Draw();

    renderer_.EndFrame();
}

} // namespace core
