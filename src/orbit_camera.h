#pragma once
#include <vector>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

class OrbitCamera
{
public:
	void rotate(float delta_yaw, float delta_pitch)
	{
		yaw += delta_yaw;
		pitch += delta_pitch;

		pitch = glm::clamp(pitch, -89.0f, 89.0f);
	}

	void zoom(float delta)
	{
		distance *= glm::exp(-delta * zoom_sensitivity);
	}

	glm::vec3 position()
	{
		float phi = glm::radians(yaw);
		float theta = glm::radians(pitch);

		float x = distance * glm::cos(theta) * glm::sin(phi);
		float y = distance * glm::sin(theta);
		float z = distance * glm::cos(theta) * glm::cos(phi);

		return target + glm::vec3(x, y, z);
	}

	glm::mat4 viewMatrix()
	{
		return glm::lookAt(position(), target, glm::vec3(0, 1, 0));
	}

private:
	glm::vec3 target = glm::vec3(0, 0, 0);
	float yaw = 45.0f;
	float pitch = 30.0f;
	float distance = 30.0f;
	float zoom_sensitivity = 0.5f;
};