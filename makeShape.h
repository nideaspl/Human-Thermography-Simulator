#ifndef MAKE_SHAPE_H
#define MAKE_SHAPE_H
#define _USE_MATH_DEFINES
#include <cmath>
#include <vector>
#include <glm/glm/glm.hpp>
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// --------------------------------------------------------
// Helper: push a vertex
// --------------------------------------------------------
inline void pushVertex(std::vector<float>& v,
    const glm::vec3& pos,
    const glm::vec3& color,
    const glm::vec3& normal,
    const glm::float32& emissive)
{
    v.push_back(pos.x); v.push_back(pos.y); v.push_back(pos.z);
    v.push_back(color.r); v.push_back(color.g); v.push_back(color.b);
    v.push_back(normal.x); v.push_back(normal.y); v.push_back(normal.z);
    v.push_back(emissive);
}

// --------------------------------------------------------
// CYLINDER (Y-up)
// radius, height, segments, color
// --------------------------------------------------------
inline std::vector<float> makeCylinder(
    float radius,
    float height,
    int segments,
    glm::vec3 color)
{
    std::vector<float> out;
    float step = 2.0f * M_PI / segments;

    for (int i = 0; i < segments; i++)
    {
        float a0 = i * step;
        float a1 = (i + 1) * step;

        // bottom
        glm::vec3 p0(radius * cos(a0), 0, radius * sin(a0));
        glm::vec3 p1(radius * cos(a1), 0, radius * sin(a1));

        // top
        glm::vec3 t0 = p0 + glm::vec3(0, height, 0);
        glm::vec3 t1 = p1 + glm::vec3(0, height, 0);

        // normals (pointing outward horizontally)
        glm::vec3 n0 = glm::normalize(glm::vec3(p0.x, 0, p0.z));
        glm::vec3 n1 = glm::normalize(glm::vec3(p1.x, 0, p1.z));

        // Triangle 1
        pushVertex(out, p0, color, n0, 0.f);
        pushVertex(out, p1, color, n1, 0.f);
        pushVertex(out, t1, color, n1, 0.f);

        // Triangle 2
        pushVertex(out, p0, color, n0, 0.f);
        pushVertex(out, t1, color, n1, 0.f);
        pushVertex(out, t0, color, n0, 0.f);
    }

    return out;
}

// --------------------------------------------------------
// SPHERE
// radius, segments, rings, color
// --------------------------------------------------------
inline std::vector<float> makeSphere(
    float radius,
    int segments,
    int rings,
    glm::vec3 color)
{
    std::vector<float> out;

    for (int y = 0; y < rings; y++)
    {
        float v0 = (float)y / rings * M_PI;
        float v1 = (float)(y + 1) / rings * M_PI;

        for (int x = 0; x < segments; x++)
        {
            float u0 = (float)x / segments * 2.0f * M_PI;
            float u1 = (float)(x + 1) / segments * 2.0f * M_PI;

            // points on sphere
            glm::vec3 p0(
                radius * sin(v0) * cos(u0),
                radius * cos(v0),
                radius * sin(v0) * sin(u0));

            glm::vec3 p1(
                radius * sin(v0) * cos(u1),
                radius * cos(v0),
                radius * sin(v0) * sin(u1));

            glm::vec3 p2(
                radius * sin(v1) * cos(u1),
                radius * cos(v1),
                radius * sin(v1) * sin(u1));

            glm::vec3 p3(
                radius * sin(v1) * cos(u0),
                radius * cos(v1),
                radius * sin(v1) * sin(u0));

            glm::vec3 n0 = glm::normalize(p0);
            glm::vec3 n1 = glm::normalize(p1);
            glm::vec3 n2 = glm::normalize(p2);
            glm::vec3 n3 = glm::normalize(p3);

            // triangle 1
            pushVertex(out, p0, color, n0, 1.f);
            pushVertex(out, p1, color, n1, 1.f);
            pushVertex(out, p2, color, n2, 1.f);

            // triangle 2
            pushVertex(out, p0, color, n0, 1.f);
            pushVertex(out, p2, color, n2, 1.f);
            pushVertex(out, p3, color, n3, 1.f);
        }
    }

    return out;
}

// --------------------------------------------------------
// SPHERE
// sizem color
// --------------------------------------------------------
inline std::vector<float> makeCube(
    float size,
    glm::vec3 color)
{
    std::vector<float> out;
    float s = size * 0.5f;

    glm::vec3 normals[6] = {
        { 1, 0, 0},
        {-1, 0, 0},
        { 0, 1, 0},
        { 0,-1, 0},
        { 0, 0, 1},
        { 0, 0,-1}
    };

    glm::vec3 vertices[8] = {
        {-s,-s,-s}, { s,-s,-s},
        { s, s,-s}, {-s, s,-s},
        {-s,-s, s}, { s,-s, s},
        { s, s, s}, {-s, s, s}
    };

    int faces[6][4] = {
        {1,5,6,2}, // +X
        {4,0,3,7}, // -X
        {3,2,6,7}, // +Y
        {4,5,1,0}, // -Y
        {5,4,7,6}, // +Z
        {0,1,2,3}  // -Z
    };

    for (int f = 0; f < 6; f++)
    {
        int* idx = faces[f];
        glm::vec3 n = normals[f];

        // tri1
        pushVertex(out, vertices[idx[0]], color, n, 0.f);
        pushVertex(out, vertices[idx[1]], color, n, 0.f);
        pushVertex(out, vertices[idx[2]], color, n, 0.f);

        // tri2
        pushVertex(out, vertices[idx[0]], color, n, 0.f);
        pushVertex(out, vertices[idx[2]], color, n, 0.f);
        pushVertex(out, vertices[idx[3]], color, n, 0.f);
    }

    return out;
}

inline std::vector<float> makeSealedCylinder(
    float radius,
    float height,
    int segments,
    glm::vec3 color)
{
    std::vector<float> out;
    float step = 2.0f * M_PI / segments;

    // =======================
    // SIDE SURFACE
    // =======================
    for (int i = 0; i < segments; i++)
    {
        float a0 = i * step;
        float a1 = (i + 1) * step;

        glm::vec3 p0(radius * cos(a0), 0.0f, radius * sin(a0));
        glm::vec3 p1(radius * cos(a1), 0.0f, radius * sin(a1));
        glm::vec3 t0 = p0 + glm::vec3(0, height, 0);
        glm::vec3 t1 = p1 + glm::vec3(0, height, 0);

        glm::vec3 n0 = glm::normalize(glm::vec3(p0.x, 0, p0.z));
        glm::vec3 n1 = glm::normalize(glm::vec3(p1.x, 0, p1.z));

        // tri 1
        pushVertex(out, p0, color, n0, 0.f);
        pushVertex(out, p1, color, n1, 0.f);
        pushVertex(out, t1, color, n1, 0.f);

        // tri 2
        pushVertex(out, p0, color, n0, 0.f);
        pushVertex(out, t1, color, n1, 0.f);
        pushVertex(out, t0, color, n0, 0.f);
    }

    // =======================
    // BOTTOM CAP (Y = 0)
    // =======================
    glm::vec3 bottomNormal(0.0f, -1.0f, 0.0f);
    glm::vec3 bottomCenter(0.0f, 0.0f, 0.0f);

    for (int i = 0; i < segments; i++)
    {
        float a0 = i * step;
        float a1 = (i + 1) * step;

        glm::vec3 p0(radius * cos(a0), 0.0f, radius * sin(a0));
        glm::vec3 p1(radius * cos(a1), 0.0f, radius * sin(a1));

        // winding order: clockwise when viewed from below
        pushVertex(out, bottomCenter, color, bottomNormal, 0.f);
        pushVertex(out, p1, color, bottomNormal, 0.f);
        pushVertex(out, p0, color, bottomNormal, 0.f);
    }

    // =======================
    // TOP CAP (Y = height)
    // =======================
    glm::vec3 topNormal(0.0f, 1.0f, 0.0f);
    glm::vec3 topCenter(0.0f, height, 0.0f);

    for (int i = 0; i < segments; i++)
    {
        float a0 = i * step;
        float a1 = (i + 1) * step;

        glm::vec3 p0(radius * cos(a0), height, radius * sin(a0));
        glm::vec3 p1(radius * cos(a1), height, radius * sin(a1));

        // winding order: counter-clockwise when viewed from above
        pushVertex(out, topCenter, color, topNormal, 0.f);
        pushVertex(out, p0, color, topNormal, 0.f);
        pushVertex(out, p1, color, topNormal, 0.f);
    }

    return out;
}

#endif
