#pragma once
#include "Model.h"


class Object
{
public:
	Model *BaseModel = nullptr;
	glm::vec3 Position = {};
	glm::vec3 Rotation = {};
	glm::vec3 Scale = {};
	Object() = default;
	Object(Model *model, glm::vec3 position, glm::vec3 rotation, glm::vec3 scale);

	void Draw(const glm::mat4 *viewMatrix, const glm::mat4 *projectionMatrix) const;
	AxisAlignedBoundingBox GetBoundingBox() const;
};