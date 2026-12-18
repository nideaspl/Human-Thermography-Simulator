#pragma once

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <glm/glm/glm.hpp>

// Load STL -> returns vertices[] with
// POSITION(3) + COLOR(3) + NORMAL(3) + EMISSIVE(1)
std::vector<float> loadSTLVerticesRGB(const std::string& path,
    float r, float g, float b)
{
    std::ifstream file(path, std::ios::binary);
    if (!file.is_open()) {
        std::cerr << "[ERROR] Cannot open STL: " << path << std::endl;
        return {};
    }

    std::vector<float> out;

    // Read header
    char header[80];
    file.read(header, 80);

    // Read triangle count
    uint32_t triCount;
    file.read(reinterpret_cast<char*>(&triCount), 4);

    for (uint32_t i = 0; i < triCount; i++)
    {
        glm::vec3 normal;
        glm::vec3 v[3];
        uint16_t attr;

        file.read(reinterpret_cast<char*>(&normal), 12); // normal
        file.read(reinterpret_cast<char*>(v), 36);       // v1,v2,v3
        file.read(reinterpret_cast<char*>(&attr), 2);    // attribute

        // push 3 vertices
        for (int k = 0; k < 3; k++)
        {
            out.push_back(v[k].x);
            out.push_back(v[k].y);
            out.push_back(v[k].z);

            out.push_back(r);
            out.push_back(g);
            out.push_back(b);

            out.push_back(normal.x);
            out.push_back(normal.y);
            out.push_back(normal.z);

            out.push_back(0.f);
        }
    }

    std::cout << "[INFO] Loaded STL triangles: " << triCount << std::endl;
    return out;
}


// Merge multiple STL files into one vertex buffer
std::vector<float> loadSTLListMerged(const std::vector<std::string>& paths,
    float r, float g, float b)
{
    std::vector<float> merged;

    for (const auto& p : paths)
    {
        std::vector<float> v = loadSTLVerticesRGB(p, r, g, b);

        if (v.empty()) {
            std::cerr << "[WARNING] Skipped STL (cannot load): " << p << std::endl;
            continue;
        }

        merged.insert(merged.end(), v.begin(), v.end());

        std::cout << "[INFO] Merged STL: " << p
            << ", vertices added: " << v.size() / 9
            << std::endl;
    }

    std::cout << "[INFO] Total merged vertices: "
        << merged.size() / 10 << std::endl;

    return merged;
}
