#pragma once

#include <string>
#include <unordered_map>
#include <fstream>
#include <sstream>
#include <iostream>
#include <glm/glm/glm.hpp>

// material name -> diffuse color + lamp flag (w)
using MaterialMap = std::unordered_map<std::string, glm::vec4>;

inline bool isLampMaterial(const std::string& name)
{
    // Matches: Lamp, Lamp.001, Lamp.012, etc.
    return name.rfind("Lamp", 0) == 0; // starts with "Lamp"
}

inline MaterialMap loadMTL(const std::string& path)
{
    std::ifstream file(path);
    MaterialMap materials;

    if (!file.is_open()) {
        std::cerr << "[ERROR] Cannot open MTL: " << path << std::endl;
        return materials;
    }

    std::string line;
    std::string currentMaterial;

    while (std::getline(file, line))
    {
        std::stringstream ss(line);
        std::string tag;
        ss >> tag;

        if (tag == "newmtl")
        {
            ss >> currentMaterial;

            float lampFlag = isLampMaterial(currentMaterial) ? 1.0f : 0.0f;
            // default diffuse + lamp flag
            materials[currentMaterial] = glm::vec4(0.7f, 0.7f, 0.7f, lampFlag);
        }
        else if (tag == "Kd" && !currentMaterial.empty())
        {
            glm::vec3 kd;
            ss >> kd.r >> kd.g >> kd.b;

            // Turn brighter
            const float BRIGHTNESS = 4.0f;
            kd *= BRIGHTNESS;

            // clamp to [0,1]
            kd = glm::clamp(kd, 0.0f, 1.0f);

            float lampFlag = isLampMaterial(currentMaterial) ? 1.0f : 0.0f;

            materials[currentMaterial] = glm::vec4(kd, lampFlag);
        }
    }

    return materials;
}
