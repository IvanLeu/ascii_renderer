#pragma once

#include <filesystem>
#include <fstream>
#include <string>
#include <sstream>
#include <vector>
#include <deque>
#include <ranges>

#include "glm\glm.hpp"

#include "../utils/assert.h"

namespace core::io::obj
{

struct FaceVertex
{
    size_t v_index{};
    size_t tc_index{};
    size_t n_index{};
};

struct Group
{
    std::vector<FaceVertex> face_vertices;
    std::string name;
};

struct MeshData
{
    std::vector<glm::vec3> vertices;
    std::vector<glm::vec2> tex_coords;
    std::vector<glm::vec3> normals;
    std::deque<Group> groups;
    std::string material_file;
};

inline void ParseFace(const std::string& token, FaceVertex& face)
{
    std::istringstream stream(token);
    std::string part;

    std::getline(stream, part, '/');
    assert(!part.empty());
    face.v_index = std::stoi(part) - 1;

    if (std::getline(stream, part, '/') && !part.empty())
    {
        face.tc_index = std::stoi(part) - 1;
    }

    if (std::getline(stream, part, '/') && !part.empty())
    {
        face.n_index = std::stoi(part) - 1;
    }
}

inline void ProcessFace(const std::vector<std::string>& tokens, Group& group)
{
    ASSERT(tokens.size() == 3);

    for (const auto& token : tokens)
    {
        FaceVertex face;
        ParseFace(token, face);
        group.face_vertices.push_back(face);
    }
}

inline MeshData ParseObj(const std::filesystem::path& file_path)
{
    std::ifstream file_stream;
    file_stream.open(file_path);
    ASSERT(file_stream.is_open());

    MeshData data;

    data.groups.emplace_back();
    Group* current_group = &data.groups.back();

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
            if (!current_group->face_vertices.empty())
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
            ProcessFace(tokens, *current_group);
        }
        else if (type == "g")
        {
            if (!current_group->face_vertices.empty())
            {
                data.groups.emplace_back();
                current_group = &data.groups.back();
            }
        }
        else if (type == "mtllib")
        {
            ss >> data.material_file;
        }
    }

    ASSERT(data.vertices.size() % 3 == 0);

    return data;
}

} // namespace core