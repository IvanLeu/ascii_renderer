#pragma once

#include <filesystem>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>

#include "../utils/assert.h"

namespace core
{

struct Material
{
    std::string name;
};

inline std::vector<Material> ParseMtl(const std::filesystem::path& file_path)
{
    std::ifstream mtl_file;
    mtl_file.open(file_path);
    ASSERT(mtl_file.is_open());

    std::vector<Material> materials;

    std::string line;
    while (std::getline(mtl_file, line))
    {
        std::istringstream ss;
        std::string type;

        ss >> type;

        if (type == "newmtl")
        {
            materials.emplace_back();
            ss >> materials.back().name;
        }
        else if
        {

        }
    }
}

} // namespace core