#include "Camera.h"

glm::mat4 Camera::GetViewMatrix()
{
	glm::vec3 forward;
	forward.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
	forward.y = sin(glm::radians(pitch));
	forward.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
	forward	  = glm::normalize(forward);

	return glm::lookAt(position, position + forward, glm::vec3(0.0f, 1.0f, 0.0f));
}

glm::mat4 Camera::GetRotationMatrix()
{
	glm::quat pitchRotation = glm::angleAxis(glm::radians(pitch), glm::vec3{1.0f, 0.0f, 0.0f});
	glm::quat yawRotation	= glm::angleAxis(glm::radians(yaw), glm::vec3{0.0f, 1.0f, 0.0f});
	return glm::mat4_cast(yawRotation * pitchRotation);
}

glm::mat4 Camera::GetProjectionMatrix(float aspect)
{
	glm::mat4 projection = glm::perspectiveRH_ZO(glm::radians(fov), aspect, nearPlane, farPlane);

	projection[1][1] *= -1.0f;

	return projection;
}

void Camera::ProcessCommands(GLFWwindow *window, float deltaTime)
{

	velocity = glm::vec3(0.f); // Reset velocity each frame

	float speed = movementSpeed * deltaTime;

	if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
	{
		velocity.z += speed;
	}
	if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
	{
		velocity.z -= speed;
	}
	if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
	{
		velocity.x -= speed;
	}
	if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
	{
		velocity.x += speed;
	}

	if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
	{
		glfwSetWindowShouldClose(window, GLFW_TRUE);
	}

	//For Debugging purposes
	static bool spacePressed = false;
	bool currentSpaceState	 = (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS);
	if (currentSpaceState && !spacePressed)
	{
		mouseLock = !mouseLock;
		if (mouseLock)
		{
			glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
		}
		else
		{
			glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
		}
	}
	spacePressed = currentSpaceState;
}

void Camera::ProcessMouseMovements(float xOffset, float yOffset)
{
	if (!mouseLock)
	{
		return; // Don't update unless active
	}

	xOffset *= mouseSensitivity;
	yOffset *= mouseSensitivity;

	yaw += xOffset;
	pitch += yOffset;

	pitch = glm::clamp(pitch, -89.0f, 89.0f);

	if (yaw > 360.0f)
	{
		yaw -= 360.0f;
	}
	if (yaw < 0.0f)
	{
		yaw += 360.0f;
	}
}

void Camera::update(float deltaTime)
{
	glm::vec3 forward = {cos(glm::radians(yaw)) * cos(glm::radians(pitch)), sin(glm::radians(pitch)), sin(glm::radians(yaw)) * cos(glm::radians(pitch))};

	forward = glm::normalize(forward);

	glm::vec3 right = glm::normalize(glm::cross(forward, glm::vec3(0, 1, 0)));

	glm::vec3 direction = forward * velocity.z + right * velocity.x;

	if (glm::length(direction) > 0.0f)
	{
		direction = glm::normalize(direction);
	}

	position += direction * movementSpeed * deltaTime;
}