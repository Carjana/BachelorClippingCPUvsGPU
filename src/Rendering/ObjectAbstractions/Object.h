#pragma once
#include "Model.h"


class Object
{
public:
	Model *_model = nullptr;
	glm::vec3 _position = {};
	glm::vec3 _rotation = {};
	glm::vec3 _scale = {};
	Object() = default;
	Object(Model *model, glm::vec3 position, glm::vec3 rotation, glm::vec3 scale);

	void Draw(const glm::mat4 *viewMatrix, const glm::mat4 *projectionMatrix) const;
};