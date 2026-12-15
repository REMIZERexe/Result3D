#include "Camera.h"

glm::mat4 Camera::getViewMatrix()
{
	glm::vec3 forward;
	forward.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
	forward.y = sin(glm::radians(pitch));
	forward.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
	forward	  = glm::normalize(forward);

	return glm::lookAt(owner->transform.position, owner->transform.position + forward, glm::vec3(0.0f, 1.0f, 0.0f));
}

glm::mat4 Camera::getRotationMatrix()
{
	glm::quat pitchRotation = glm::angleAxis(glm::radians(pitch), glm::vec3{1.0f, 0.0f, 0.0f});
	glm::quat yawRotation	= glm::angleAxis(glm::radians(yaw), glm::vec3{0.0f, 1.0f, 0.0f});
	return glm::mat4_cast(yawRotation * pitchRotation);
}

glm::mat4 Camera::getProjectionMatrix(float aspect)
{
	glm::mat4 projection = glm::perspectiveRH_ZO(glm::radians(fov), aspect, nearPlane, farPlane);

	projection[1][1] *= -1.0f;

	return projection;
}