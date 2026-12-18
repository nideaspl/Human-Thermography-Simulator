#pragma once

#include <stdio.h>
#include <glm/glm/glm.hpp>
#include "camera.h"

float cam_dist = 100.f;

void MoveAndOrientCamera(SCamera& in, glm::vec3 target, float distance, float xoffset, float yoffset)
{
	in.Yaw -= xoffset * in.MovementSpeed;
	in.Pitch -= yoffset * in.MovementSpeed;

	if (in.Pitch > 89.0f)                in.Pitch = 89.0f;
	if (in.Pitch < -89.0f)               in.Pitch = -89.0f;
	in.Position.x = cos(glm::radians(in.Yaw)) * cos(glm::radians(in.Pitch)) * cam_dist;
	in.Position.y = sin(glm::radians(in.Pitch)) * cam_dist;
	in.Position.z = sin(glm::radians(in.Yaw)) * cos(glm::radians(in.Pitch)) * cam_dist;

	in.Front = glm::normalize(target - in.Position);
	in.Right = glm::normalize(glm::cross(in.Front, in.WorldUp));
	in.Up = glm::normalize(glm::cross(in.Right, in.Front));
}

void UpdateOrbitCameraPosition(
    SCamera& cam,
    const glm::vec3& target,
    float distance)
{
    float yawRad = glm::radians(cam.Yaw);
    float pitchRad = glm::radians(cam.Pitch);

    glm::vec3 offset;
    offset.x = distance * cos(pitchRad) * cos(yawRad);
    offset.y = distance * sin(pitchRad);
    offset.z = distance * cos(pitchRad) * sin(yawRad);

    cam.Position = target + offset;

    cam.Front = glm::normalize(target - cam.Position);
    cam.Right = glm::normalize(glm::cross(cam.Front, cam.WorldUp));
    cam.Up = glm::normalize(glm::cross(cam.Right, cam.Front));
}
