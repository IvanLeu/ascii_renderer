#pragma once

#include <array>
#include <filesystem>
#include <fstream>
#include <string>
#include <sstream>
#include <vector>
#include <deque>
#include <unordered_map>

#include "glm\glm.hpp"

#include "../utils/assert.h"

#include "material.h"

namespace core::io::obj
{

struct Face
{
    std::array<size_t, 3> v_indices{};
    std::array<size_t, 3> tc_indices{};
    std::array<size_t, 3> n_indices{};
    io::mtl::Material* material = nullptr;
};

struct Group
{
    std::vector<Face> faces;
    std::string name;
};

struct MeshData
{
    std::vector<glm::vec3> vertices;
    std::vector<glm::vec2> tex_coords;
    std::vector<glm::vec3> normals;
    std::deque<Group> groups;
    std::unordered_map<std::string, io::mtl::Material> materials;
};

inline void ParseFaceVertex(const std::string& token, Face& face, size_t i)
{
    std::istringstream stream(token);
    std::string part;

    std::getline(stream, part, '/');
    assert(!part.empty());
    face.v_indices[i] = std::stoi(part) - 1;

    if (std::getline(stream, part, '/') && !part.empty())
    {
        face.tc_indices[i] = std::stoi(part) - 1;
    }

    if (std::getline(stream, part, '/') && !part.empty())
    {
        face.n_indices[i] = std::stoi(part) - 1;
    }
}

inline void ProcessFace(const std::vector<std::string>& tokens, Group& group, io::mtl::Material* material)
{
    ASSERT(tokens.size() == 3);

    Face face;
    face.material = material;
    for (auto i = 0u; i < tokens.size(); ++i)
    {
        const auto& token = tokens[i];
        ParseFaceVertex(token, face, i);
    }
    group.faces.push_back(face);
}

inline MeshData ParseObj(const std::filesystem::path& file_path)
{
    using namespace io::mtl;

    std::ifstream file_stream;
    file_stream.open(file_path);
    ASSERT(file_stream.is_open());

    MeshData data;

    data.groups.emplace_back();
    Group* current_group = &data.groups.back();

    Material* current_material = nullptr;

    std::string line;
    while (std::getline(file_stream, line))
    {
        std::stringstream ss(line);
        std::string type;

        ss >> type;

        if (type == "v")
        {
            glm::vec3 v;
            ss >> v.x >> v.y >> v.z;
            data.vertices.push_back(v);
            
            // If we see a vertex, but current group is not empty
            // that means that new group started implicitly
            if (!current_group->faces.empty())
            {
                data.groups.emplace_back();
                current_group = &data.groups.back();
            }
        }
        else if (type == "vt")
        {
            glm::vec2 tc;
            ss >> tc.x >> tc.y;
            data.tex_coords.push_back(tc);
        }
        else if (type == "vn")
        {
            glm::vec3 n;
            ss >> n.x >> n.y >> n.z;
            data.normals.push_back(n);
        }
        else if (type == "f")
        {
            std::vector<std::string> tokens;
            std::string token;
            while (ss >> token)
            {
                tokens.push_back(std::move(token));
            }
            ProcessFace(tokens, *current_group, current_material);
        }
        else if (type == "g")
        {
            if (!current_group->faces.empty())
            {
                data.groups.emplace_back();
                current_group = &data.groups.back();
            }
        }
        else if (type == "mtllib")
        {
            std::filesystem::path mtl_filepath = file_path.parent_path();
            std::string mtl_filename;
            ss >> mtl_filename;

            mtl_filepath.append(mtl_filename);

            data.materials = ParseMtl(mtl_filepath);
        }
        else if (type == "usemtl")
        {
            std::string mtl_name;
            ss >> mtl_name;

            if (mtl_name == "off")
            {
                current_material = nullptr;
                continue;
            }

            ASSERT(data.materials.contains(mtl_name));

            current_material = &data.materials[mtl_name];
        }
    }

    ASSERT(data.vertices.size() % 3 == 0);

    // TODO: maybe remove later
    // trasform vertices so they meet engine requirements
    for (auto& v : data.vertices)
    {
        v.y = -v.y;
    }

    return data;
}

} // namespace core