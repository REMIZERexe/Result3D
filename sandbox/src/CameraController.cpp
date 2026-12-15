#include "CameraController.h"

void CameraController::ProcessCommands(GLFWwindow *window, float deltaTime)
{

	velocity = glm::vec3(0.f); // Reset velocity each frame

	float speed = movementSpeed * deltaTime;

	if (input.isKeyDown(GLFW_KEY_SPACE))
	{
		velocity.z += speed;
	}
	if (input.isKeyDown(GLFW_KEY_LEFT_SHIFT))
	{
		velocity.z -= speed;
	}
	if (input.isKeyDown(GLFW_KEY_A))
	{
		velocity.x -= speed;
	}
	if (input.isKeyDown(GLFW_KEY_D))
	{
		velocity.x += speed;
	}

	if (input.isKeyPressed(GLFW_KEY_ESCAPE))
	{
		glfwSetWindowShouldClose(window, GLFW_TRUE);
	}

	//For Debugging purposes
	static bool altPressed = false;
	bool currentAltState	 = input.isKeyDown(GLFW_KEY_LEFT_ALT);
	if (currentAltState && !altPressed)
	{
		mouseLock = !mouseLock;
		if (mouseLock)
		{
			input.setCursorCaptured(true);
		}
		else
		{
			input.setCursorCaptured(false);
		}
	}
	altPressed = currentAltState;
}

void CameraController::ProcessMouseMovements(float xOffset, float yOffset)
{
	if (!mouseLock)
	{
		return; // Don't update unless active
	}

	float yaw = owner->getComponent<Camera>()->yaw;
	float pitch = owner->getComponent<Camera>()->pitch;

	xOffset *= mouseSensitivity;
	yOffset *= mouseSensitivity;

	yaw += xOffset;
	pitch += yOffset;

	pitch = glm::clamp(pitch, -90.0f, 90.0f);

	if (yaw > 360.0f)
	{
		yaw -= 360.0f;
	}
	if (yaw < 0.0f)
	{
		yaw += 360.0f;
	}
}

void CameraController::update(float dt)
{
	float yaw = owner->getComponent<Camera>()->yaw;
	float pitch = owner->getComponent<Camera>()->pitch;

	glm::vec3 forward = {cos(glm::radians(yaw)) * cos(glm::radians(pitch)), sin(glm::radians(pitch)), sin(glm::radians(yaw)) * cos(glm::radians(pitch))};

	forward = glm::normalize(forward);

	glm::vec3 right = glm::normalize(glm::cross(forward, glm::vec3(0, 1, 0)));

	glm::vec3 direction = forward * velocity.z + right * velocity.x;

	if (glm::length(direction) > 0.0f)
	{
		direction = glm::normalize(direction);
	}

	owner->transform.position += direction * movementSpeed * dt;
}