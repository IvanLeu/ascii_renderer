#pragma once

#include "../intersectables.h"

#include <glm\glm.hpp>

#include <array>

namespace core::geometry
{

struct Cube
{
    std::array<Triangle, 12> GetTriangles() const
    {
        glm::vec3 tlf = pos;
        tlf.y += size;
        tlf.x -= size;
        tlf.z += size;

        glm::vec3 trf = tlf;
        trf.x += 2.0f * size;

        glm::vec3 tlb = tlf;
        tlb.z -= 2.0f * size;

        glm::vec3 trb = trf;
        trb.z -= 2.0f * size;

        glm::vec3 blf = tlf;
        blf.y -= 2.0f * size;

        glm::vec3 brf = trf;
        brf.y -= 2.0f * size;

        glm::vec3 blb = tlb;
        blb.y -= 2.0f * size;

        glm::vec3 brb = trb;
        brb.y -= 2.0f * size;

        return {
            Triangle{blf, brf, trf}, Triangle{blf, trf, tlf},
            Triangle{brb, blb, tlb}, Triangle{brb, tlb, trb},
            Triangle{brf, brb, trb}, Triangle{brf, trb, trf},
            Triangle{blb, blf, tlf}, Triangle{blb, tlf, tlb},
            Triangle{tlf, trf, trb}, Triangle{tlf, trb, tlb},
            Triangle{blb, brb, brf}, Triangle{blb, brf, blf},
        };
    }

    glm::vec3 pos{0.0f, 0.0f, 0.0f};
    float size = 1.0f;
};

}