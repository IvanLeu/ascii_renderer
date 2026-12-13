#pragma once

#include <filesystem>
#include <fstream>
#include <string>
#include <sstream>
#include <unordered_map>

#include <glm\glm.hpp>

#include "../utils/assert.h"

/* Example
* 
*   newmtl snow
*   Ka 0.2790 0.2880 0.3000
*   Kd 0.9300 0.9600 1.0000
*   Ks 0.0000 0.0000 0.0000
*   Ns 10.0
*   d 1.0
*   illum 2
* 
*/

namespace core::io::mtl
{

struct Material
{
    glm::vec3 ambient{0.2f, 0.2f, 0.2f};
    glm::vec3 diffuse{0.8f, 0.8f, 0.8f};
    glm::vec3 specular{1.0f, 1.0f, 1.0f};
    float shininess = 0.0f;
    int illum_type = 0;
};

inline std::unordered_map<std::string, Material> ParseMtl(const std::filesystem::path& file_path)
{
    std::ifstream mtl_file;
    mtl_file.open(file_path);
    ASSERT(mtl_file.is_open());

    std::unordered_map<std::string, Material> materials;

    std::string line;
    std::string mtl_name;
    while (std::getline(mtl_file, line))
    {
        std::istringstream ss(line);
        std::string type;

        ss >> type;

        if (type == "newmtl")
        {
            ss >> mtl_name;
        }

        auto& mtl = materials[mtl_name];

        if (type == "Ka")
        {
            ss >> mtl.ambient.r >> mtl.ambient.g >> mtl.ambient.b;
        }
        else if (type == "Kd")
        {
            ss >> mtl.diffuse.r >> mtl.diffuse.g >> mtl.diffuse.b;
        }
        else if (type == "Ks")
        {
            ss >> mtl.specular.r >> mtl.specular.g >> mtl.specular.b;
        }
        else if (type == "illum")
        {
            ss >> mtl.shininess;
        }
        else if (type == "d")
        {
            ss >> mtl.illum_type;
        }
        else if (type == "Ns")
        {
            ss >> mtl.shininess;
        }
    }

    return materials;
}

} // namespace core