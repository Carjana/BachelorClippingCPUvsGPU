#pragma once
#include "glm/glm.hpp"
#include "Rendering/Vertex.h"

struct AxisAlignedBoundingBox
{
	// the center is not in world space!
	glm::vec3 Center;
	glm::vec3 HalfExtents;

	AxisAlignedBoundingBox() = default;
	AxisAlignedBoundingBox(const Vertex* vertices, int vertexCount)
	{
		FromMesh(vertices, vertexCount);
	}

	void FromMesh(const Vertex* vertices, int vertexCount)
	{
		Center = glm::vec3(0.0f);
		HalfExtents = glm::vec3(0.0f);
		for (int i = 0; i < vertexCount; ++i)
		{
			Center += vertices[i].Position;
			HalfExtents.x = std::max(HalfExtents.x, std::abs(vertices[i].Position.x));
			HalfExtents.y = std::max(HalfExtents.y, std::abs(vertices[i].Position.y));
			HalfExtents.z = std::max(HalfExtents.z, std::abs(vertices[i].Position.z));
		}
		Center /= vertexCount;
	}
};
