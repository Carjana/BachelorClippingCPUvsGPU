#include "Object.h"

#include "Camera.h"
#include "Helper/MatrixHelper.h"

Object::Object(Model *model, glm::vec3 position, glm::vec3 rotation, glm::vec3 scale)
{
	BaseModel = model;
	Position = position;
	Rotation = rotation;
	Scale = scale;
}

void Object::Draw(const glm::mat4 *viewMatrix, const glm::mat4 *projectionMatrix) const
{
	glm::mat4 modelMatrix = CreateTRS(Position, Rotation, Scale);
	BaseModel->Use(&modelMatrix, viewMatrix, projectionMatrix);

	glDrawElements(GL_TRIANGLES, BaseModel->ModelMesh->Indices.size(), GL_UNSIGNED_INT, 0);
}

AxisAlignedBoundingBox Object::GetBoundingBox() const
{
	AxisAlignedBoundingBox aabb = BaseModel->ModelMesh->BoundingBox;
	aabb.Center += Position;
	return aabb;
}
