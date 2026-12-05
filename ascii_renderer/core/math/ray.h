#pragma once

#include <glm\glm.hpp>

namespace core::math
{

struct Ray
{
    glm::vec3 origin;
    glm::vec3 dir;
};

}