#pragma once

#include <glm\glm.hpp>

namespace core::light
{

struct DirectionalLight
{
    DirectionalLight(glm::vec3 dir_in)
        : dir(glm::normalize(dir_in)) 
    {}

    DirectionalLight(float x, float y, float z) : DirectionalLight(glm::vec3{x, y, z}) {}

    glm::vec3 dir{0.0f, 0.0f, 0.0f};
};

struct PointLight
{
    glm::vec3 pos{0.0f, 0.0f, 0.0f};
};

}