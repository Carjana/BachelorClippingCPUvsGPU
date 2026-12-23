#pragma once

#include "Material.h"
#include "Mesh.h"

struct Model
{
	Mesh *ModelMesh = nullptr;
	Material *ModelMaterial = nullptr;

	Model() = default;

	Model(Mesh *modelMesh, Material *material)
	{
		ModelMesh = modelMesh;
		ModelMaterial = material;
	}

	void Use(const glm::mat4 *modelMatrix, const glm::mat4 *viewMatrix, const glm::mat4 *projectionMatrix) const
	{
		ModelMaterial->Use(modelMatrix, viewMatrix, projectionMatrix);
		ModelMesh->Use();
	}
};
