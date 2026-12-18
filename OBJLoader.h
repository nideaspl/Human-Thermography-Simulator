#pragma once

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <glm/glm/glm.hpp>

struct Vertex {
    glm::vec3 position;
    glm::vec3 color;
};

struct Face {
    unsigned int v[3];
};

/**
 * Loads an OBJ file exported with vertex colors (format: v x y z r g b).
 * Layout: POSITION(3) + COLOR(3) + NORMAL(3) + FLAG(1)
 */
inline std::vector<float> loadOBJWithVertexColor(const std::string& path)
{
    std::ifstream file(path);
    if (!file.is_open()) {
        std::cerr << "[ERROR] Cannot open OBJ: " << path << std::endl;
        return {};
    }

    std::vector<Vertex> vertexData;
    std::vector<Face> faces;
    std::vector<float> out;
    std::string line;

    while (std::getline(file, line))
    {
        // --- Parse Vertex Position and Color ---
        // Expected format: v x y z r g b
        if (line.rfind("v ", 0) == 0)
        {
            Vertex vert;
            std::stringstream ss(line.substr(2));

            // Read position coordinates
            ss >> vert.position.x >> vert.position.y >> vert.position.z;

            // Read vertex colors if present
            if (!(ss >> vert.color.r >> vert.color.g >> vert.color.b)) {
                // Default to grey if no color data exists for this vertex
                vert.color = glm::vec3(0.7f, 0.7f, 0.7f);
            }

            vertexData.push_back(vert);
        }
        // --- Parse Faces ---
        else if (line.rfind("f ", 0) == 0)
        {
            std::stringstream ss(line.substr(2));
            std::string token;
            std::vector<unsigned int> idx;

            while (ss >> token)
            {
                std::stringstream ft(token);
                std::string vStr;
                std::getline(ft, vStr, '/');
                if (!vStr.empty()) {
                    idx.push_back(std::stoi(vStr) - 1);
                }
            }

            // Triangulate polygons (handles triangles and quads)
            if (idx.size() >= 3) {
                for (size_t i = 1; i < idx.size() - 1; ++i) {
                    faces.push_back({ { idx[0], idx[i], (unsigned int)idx[i + 1] } });
                }
            }
        }
    }

    // --- Build Interleaved Vertex Buffer ---
    for (const Face& f : faces)
    {
        Vertex v0 = vertexData[f.v[0]];
        Vertex v1 = vertexData[f.v[1]];
        Vertex v2 = vertexData[f.v[2]];

        // Calculate face normal
        glm::vec3 normal = glm::normalize(glm::cross(v1.position - v0.position, v2.position - v0.position));

        Vertex tri[3] = { v0, v1, v2 };

        for (int i = 0; i < 3; ++i)
        {
            // 1. Position (x, y, z)
            out.push_back(tri[i].position.x);
            out.push_back(tri[i].position.y);
            out.push_back(tri[i].position.z);

            // 2. Color (r, g, b) from vertex attributes
            out.push_back(tri[i].color.r);
            out.push_back(tri[i].color.g);
            out.push_back(tri[i].color.b);

            // 3. Normal (nx, ny, nz)
            out.push_back(normal.x);
            out.push_back(normal.y);
            out.push_back(normal.z);

            // 4. Custom Flag (e.g., Emission/Lamp flag)
            // Set to 1.0f as the source was baked from Emission (Emit)
            out.push_back(1.0f);
        }
    }

    return out;
}