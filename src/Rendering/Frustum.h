#pragma once
#include "Rendering/Plane.h"
#include "glm/glm.hpp"

struct Frustum
{
	Plane rightPlane;
	Plane leftPlane;
	Plane upPlane;
	Plane downPlane;
	Plane nearPlane;
	Plane farPlane;

	bool IsInsideFrustum(glm::vec3 point) const
	{
		return rightPlane.IsPointInFront(point) &&
			leftPlane.IsPointInFront(point) &&
			upPlane.IsPointInFront(point) &&
			downPlane.IsPointInFront(point) &&
			nearPlane.IsPointInFront(point) &&
			farPlane.IsPointInFront(point);
	}

	bool IsBoxInFrustum(glm::vec3 center, glm::vec3 halfExtends) const
	{
		return rightPlane.IsBoxInFront(center, halfExtends) &&
			leftPlane.IsBoxInFront(center, halfExtends) &&
			upPlane.IsBoxInFront(center, halfExtends) &&
			downPlane.IsBoxInFront(center, halfExtends) &&
			nearPlane.IsBoxInFront(center, halfExtends) &&
			farPlane.IsBoxInFront(center, halfExtends);
	}
};
