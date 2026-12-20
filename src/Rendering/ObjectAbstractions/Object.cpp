#include "Object.h"

#include "Camera.h"
#include "Helper/MatrixHelper.h"

Object::Object(Model *model, glm::vec3 position, glm::vec3 rotation, glm::vec3 scale)
{
	_model = model;
	_position = position;
	_rotation = rotation;
	_scale = scale;
}

void Object::Draw(const glm::mat4 *viewMatrix, const glm::mat4 *projectionMatrix) const
{
	glm::mat4 modelMatrix = CreateTRS(_position, _rotation, _scale);
	_model->Use(&modelMatrix, viewMatrix, projectionMatrix);

	glDrawElements(GL_TRIANGLES, _model->ModelMesh->NIndices, GL_UNSIGNED_INT, 0);
}