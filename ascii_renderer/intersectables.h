#pragma once

#include "core\math\ray.h"
#include "color.h"

#include <glm\glm.hpp>

#include <limits>
#include <optional>

namespace core
{

struct Sphere
{
    struct SphereHitResult
    {
        glm::vec3 hitVec;
        float hitLen;
    };

    std::optional<SphereHitResult> Intersect(const math::Ray& ray) const
    {
        glm::vec3 origin = ray.origin - pos;

        constexpr const float a = 1.0f;
        const float b = 2.0f * glm::dot(origin, ray.dir);
        const float c = glm::dot(origin, origin) - r * r;

        const float D = b * b - 4 * a * c;
        if (D < 0.0f)
        {
            return {};
        }

        const float closestHitLen = (-b - std::sqrt(D)) / (2.0f * a);
        if (closestHitLen <= 0.0f)
        {
            return {};
        }

        const auto closestHitVec = origin + ray.dir * closestHitLen;

        SphereHitResult hit{.hitVec = closestHitVec, .hitLen = closestHitLen};

        return hit;
    }

    float r = 0.75f;
    glm::vec3 pos = {0.0f, 0.0f, 0.0f};
    Color color = colors::White;
};

struct Triangle
{
    bool Intersect(const math::Ray& ray, float& t, float& u, float& v) const
    {
        glm::vec3 v0v1 = v1 - v0;
        glm::vec3 v0v2 = v2 - v0;
        glm::vec3 p = glm::cross(ray.dir, v0v2);
        const float det = glm::dot(v0v1, p);

        if (det < std::numeric_limits<float>::epsilon() &&
            det > -std::numeric_limits<float>::epsilon())
        {
            return false;
        }

        float inv_det = 1.0f / det;

        glm::vec3 t_vec = ray.origin - v0;
        u = glm::dot(t_vec, p) * inv_det;
        if (u < 0 || u > 1)
            return false;

        glm::vec3 q_vec = glm::cross(t_vec, v0v1);
        v = glm::dot(ray.dir, q_vec) * inv_det;
        if (v < 0 || u + v > 1)
            return false;

        t = glm::dot(v0v2, q_vec) * inv_det;

        return true;
    }

    glm::vec3 v0;
    glm::vec3 v1;
    glm::vec3 v2;
};

}