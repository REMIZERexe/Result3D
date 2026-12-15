#include "CameraController.h"

void CameraController::processCommands()
{
	wishedDirection = glm::vec3{0.0f};

	if (input.isKeyDown(GLFW_KEY_W))
	{
		wishedDirection.y += 1.0f;
	}

	if (input.isKeyDown(GLFW_KEY_S))
	{
		wishedDirection.y -= 1.0f;
	}

	if (input.isKeyDown(GLFW_KEY_A))
	{
		wishedDirection.x -= 1.0f;
	}

	if (input.isKeyDown(GLFW_KEY_D))
	{
		wishedDirection.x += 1.0f;
	}

	if (input.isKeyDown(GLFW_KEY_SPACE))
	{
		wishedDirection.z += 1.0f;
	}

	if (input.isKeyDown(GLFW_KEY_LEFT_SHIFT))
	{
		wishedDirection.z -= 1.0f;
	}

	// For Debugging purposes
	static bool altPressed = false;
	bool currentAltState   = input.isKeyDown(GLFW_KEY_LEFT_ALT);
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

void CameraController::processMouseMovements(float xOffset, float yOffset)
{
	if (!mouseLock)
	{
		return; // Don't update unless active
	}

	Camera *cam = owner->getComponent<Camera>();

	xOffset *= mouseSensitivity;
	yOffset *= mouseSensitivity;

	cam->yaw += xOffset;
	cam->pitch += yOffset;

	cam->pitch = glm::clamp(cam->pitch, -89.0f, 89.0f);

	if (cam->yaw > 360.0f)
	{
		cam->yaw -= 360.0f;
	}
	if (cam->yaw < 0.0f)
	{
		cam->yaw += 360.0f;
	}
}

void CameraController::update(float dt)
{
	processCommands();
	processMouseMovements(input.getMouseDelta().x, -input.getMouseDelta().y);

	Camera *cam = owner->getComponent<Camera>();

	const glm::vec3 worldUp{0.0f, 0.0f, 1.0f};

	glm::vec3 forward = cam->getForwardVector();

	forward.z = 0.0f;
	forward	  = glm::normalize(forward);

	glm::vec3 right = glm::normalize(glm::cross(forward, worldUp));

	glm::vec3 direction = forward * wishedDirection.y + right * wishedDirection.x + worldUp * wishedDirection.z;

	if (glm::length(direction) > 0.0f)
	{
		direction = glm::normalize(direction);
	}

	glm::vec3 targetVelocity = direction * movementSpeed;

	// Smoothly approach the target velocity
	float smoothing = 1.0f - std::exp(-10.0f * dt);

	velocity = glm::mix(velocity, targetVelocity, smoothing);

	owner->transform.position += velocity * dt;
}