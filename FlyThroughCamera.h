#pragma once

#include <glm/glm/glm.hpp>
#include "camera.h"

float r = 0.4f;
void MoveCamera(SCamera& in, SCamera::Camera_Movement direction)
{
	if (direction == SCamera::FORWARD)		in.Position += (in.Front * in.MovementSpeed * r);
	if (direction == SCamera::SCROLL_FORWARD)		in.Position += (in.Front * in.MovementSpeed * 5.f);
	if (direction == SCamera::BACKWARD)		in.Position -= (in.Front * in.MovementSpeed * r);
	if (direction == SCamera::SCROLL_BACKWARD)		in.Position -= (in.Front * in.MovementSpeed * 5.f);
	if (direction == SCamera::LEFT)			in.Position -= (in.Right * in.MovementSpeed * r);
	if (direction == SCamera::RIGHT)		in.Position += (in.Right * in.MovementSpeed * r);
}

void SetCameraAboveLookingDown(SCamera& cam, float height)
{
	// Place camera directly above origin
	cam.Position = glm::vec3(0.0f, height, 0.0f);

	// Looking straight down = pitch = -90 degrees
	cam.Yaw = -90.0f;     // yaw can be anything when looking straight down, -90 keeps forward = -Z
	cam.Pitch = -89.999f;   // avoid exactly -90 to prevent gimbal lock

	// Recalculate vectors
	glm::vec3 front;
	front.x = cos(glm::radians(cam.Yaw)) * cos(glm::radians(cam.Pitch));
	front.y = sin(glm::radians(cam.Pitch));
	front.z = sin(glm::radians(cam.Yaw)) * cos(glm::radians(cam.Pitch));

	cam.Front = glm::normalize(front);
	cam.Right = glm::normalize(glm::cross(cam.Front, cam.WorldUp));
	cam.Up = glm::normalize(glm::cross(cam.Right, cam.Front));
}

void OrientCamera(SCamera& in, float xoffset, float yoffset)
{
	in.Yaw += xoffset * in.MouseSensitivity;
	in.Pitch += yoffset * in.MouseSensitivity;

	if (in.Pitch > 89.0f)		in.Pitch = 89.0f;
	if (in.Pitch < -89.0f)		in.Pitch = -89.0f;

	glm::vec3 front;
	front.x = cos(glm::radians(in.Yaw)) * cos(glm::radians(in.Pitch));
	front.y = sin(glm::radians(in.Pitch));
	front.z = sin(glm::radians(in.Yaw)) * cos(glm::radians(in.Pitch));

	in.Front = glm::normalize(front);
	in.Right = glm::normalize(glm::cross(in.Front, in.WorldUp));
	in.Up = glm::normalize(glm::cross(in.Right, in.Front));
}