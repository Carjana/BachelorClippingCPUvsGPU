#pragma once
#include "glm/vec3.hpp"

struct Plane
{
	glm::vec3 PointOnPlane;
	glm::vec3 Normal;

	bool IsPointInFront(glm::vec3 point) const
	{
		return GetSignedDistanceToPoint(point) >= 0.0f;
	}

	float GetSignedDistanceToPoint(glm::vec3 point) const
	{
		return glm::dot(point - PointOnPlane, Normal);
	}

	bool IsBoxInFront(glm::vec3 center, glm::vec3 halfExtends) const
	{
		float distanceToCenter = GetSignedDistanceToPoint(center);
		float distanceAlongPlane = glm::dot(glm::abs(Normal), halfExtends);
		return distanceToCenter + distanceAlongPlane > 0.0f;
	}
};
