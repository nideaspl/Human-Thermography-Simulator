#include <glad/glad.h>
#include <glm/glm/gtc/type_ptr.hpp>

#include "hierarchy.h"

void DrawPart(ModelPart* part, unsigned int shader)
{
    glm::mat4 model = part->getMatrix();
    glUniformMatrix4fv(glGetUniformLocation(shader, "model"), 1, GL_FALSE, glm::value_ptr(model));

    glBindVertexArray(part->VAO);
    glDrawArrays(GL_TRIANGLES, 0, part->vertexCount);

    for (auto* c : part->children) {
        DrawPart(c, shader);
    }
}
