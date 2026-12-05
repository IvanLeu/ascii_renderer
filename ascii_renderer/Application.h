#pragma once

#include "renderer.h"
#include "hidden_window.h"
#include "core\utils\timer.h"
#include "core\utils\utility_classes.h"
#include "camera.h"
#include "intersectables.h"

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
	Camera camera_;
	std::vector<Sphere> spheres_;
    core::geometry::Cube cube;
};

}