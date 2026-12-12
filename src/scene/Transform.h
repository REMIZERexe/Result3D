#pragma once
#include "Common.h"

class Transform
{
  public:
	glm::vec3 position{0.0f, 0.0f, 0.0f};
	glm::quat rotation{1.0f, 0.0f, 0.0f, 0.0f};
	glm::vec3 scale{1.0f, 1.0f, 1.0f};

	void rotate(const glm::vec3 &axis, float radians)
	{
		glm::quat delta = glm::angleAxis(radians, glm::normalize(axis)); // the small spin for this frame
		rotation *= delta;                                               // add it to the current rotation
		rotation  = glm::normalize(rotation);                            // clean up float drift
	}

	glm::mat4 matrix() const   // const = "this doesn't change the object"
	{
		glm::mat4 m = glm::translate(glm::mat4(1.0f), position);
		m 		   *= glm::mat4_cast(rotation);
		return glm::scale(m, scale);
	}

	// Rotates so the object's local -Z axis points at target (the camera convention).
	void lookAt(const glm::vec3 &target, const glm::vec3 &up = glm::vec3(0.0f, 0.0f, 1.0f))
	{
		glm::vec3 lookVec = target - position;
		rotation = glm::quatLookAt(glm::normalize(lookVec), up);
	}
};