#include "Camera.h"

glm::mat4 CCameraEntity::getViewMatrix()
{
	return glm::lookAt(transform.position, transform.position + getForwardVector(), glm::vec3(0.0f, 0.0f, 1.0f));
}

glm::mat4 CCameraEntity::getRotationMatrix()
{
	glm::quat pitchRotation = glm::angleAxis(glm::radians(pitch), glm::vec3{1.0f, 0.0f, 0.0f});
	glm::quat yawRotation	= glm::angleAxis(glm::radians(yaw), glm::vec3{0.0f, 0.0f, 1.0f});
	return glm::mat4_cast(yawRotation * pitchRotation);
}

glm::mat4 CCameraEntity::getProjectionMatrix(float aspect)
{
	glm::mat4 projection = glm::perspectiveRH_ZO(glm::radians(fov), aspect, nearPlane, farPlane);

	return projection;
}

glm::vec3 CCameraEntity::getForwardVector()
{
	glm::vec3 forward;
	forward.x = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
	forward.y = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
	forward.z = sin(glm::radians(pitch));
	forward	  = glm::normalize(forward);

	return forward;
}