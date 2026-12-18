#pragma once
#include <glm/glm/glm.hpp>
#include <glm/glm/gtc/matrix_transform.hpp>
#include <vector>

struct ModelPart
{
    unsigned int VAO = 0;
    int vertexCount = 0;

    glm::vec3 pos = glm::vec3(0);
    glm::vec3 rot = glm::vec3(0);   // euler angles (degrees)
    glm::vec3 scale = glm::vec3(1);

    glm::mat4 localMatrix = glm::mat4(1);

    ModelPart* parent = nullptr;
    std::vector<ModelPart*> children;

    inline glm::mat4 getMatrix() const {
        glm::mat4 m(1);
        m = glm::translate(m, pos);
        m = glm::rotate(m, glm::radians(rot.x), glm::vec3(1, 0, 0));
        m = glm::rotate(m, glm::radians(rot.y), glm::vec3(0, 1, 0));
        m = glm::rotate(m, glm::radians(rot.z), glm::vec3(0, 0, 1));
        m = glm::scale(m, scale);
        return parent ? parent->getMatrix() * m : m;
    }

    inline void addChild(ModelPart* child) {
        child->parent = this;
        children.push_back(child);
    }
};

void DrawPart(ModelPart* part, unsigned int shader);
