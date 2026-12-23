#pragma once
#include <glm/glm.hpp>
#include "Rendering/Frustum.h"

class Camera
{
public:
	void Update(float deltaTime);
	glm::mat4 GetViewMatrix();
	float GetFOV() const {return _fov;}
	float GetNearPlane() const {return _nearPlane;}
	float GetFarPlane() const {return _farPlane;}
	Frustum GetFrustum(float aspectRatio);
	glm::vec3 GetRight();
	glm::vec3 GetForward();
	glm::vec3 GetUp();
private:
	glm::vec3 _position = glm::vec3(0.0f, 0.0f, 0.0f);
	glm::vec3 _forward = glm::vec3(0.0f, 0.0f, -1.0f);
	float _pitch = 0.0f;
	float _yaw = -90.0f;
	float _moveSpeed = 3.0f;
	float _lookSpeed = 50.0f;
	float _fov = 45.0f;
	float _nearPlane = 0.1f;
	float _farPlane = 1000.0f;
};
