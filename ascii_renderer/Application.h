#pragma once

#include "camera.h"
#include "core\utils\timer.h"
#include "core\utils\utility_classes.h"
#include "hidden_window.h"
#include "intersectables.h"
#include "lighting.h"
#include "renderer.h"
#include "depth_buffer.h"

#include "core\io\obj_parser.h"

#include "geometry\cube.h"

#include <vector>

namespace core
{

class Application : private utils::NonCopyable {
public:
	Application();
	~Application();
	int Run();
	void Draw();

private:
	void Update_(float dt);
	void ComposeFrame_();

private:
    bool running_ = true;
	utils::Timer timer_;
	HiddenWindow consoleWnd_;
	Renderer renderer_;
    DepthBuffer depth_buffer_;
	Camera camera_;
	std::vector<Sphere> spheres_;
    core::geometry::Cube cube_;
    light::DirectionalLight dir_light_{-1.0f, 1.0f, 1.0f};
    light::PointLight point_light_;

	io::obj::MeshData mesh;
};

}