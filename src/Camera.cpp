#include "camera.h"
#include "glm/ext/matrix_transform.hpp"
#include "SDL3/SDL.h"

void Camera::Update(float deltaTime)
{
	const bool *keyStates = SDL_GetKeyboardState(nullptr);

	float desiredPitchChange = 0.0f;
	float desiredYawChange = 0.0f;

	if (keyStates[SDL_SCANCODE_UP])
		desiredPitchChange += _lookSpeed;
	if (keyStates[SDL_SCANCODE_DOWN])
		desiredPitchChange -= _lookSpeed;
	if (keyStates[SDL_SCANCODE_LEFT])
		desiredYawChange -= _lookSpeed;
	if (keyStates[SDL_SCANCODE_RIGHT])
		desiredYawChange += _lookSpeed;

	_pitch += desiredPitchChange * deltaTime;
	_yaw += desiredYawChange * deltaTime;

	_pitch = glm::clamp(_pitch, -89.0f, 89.0f);

	_forward.x = cos(glm::radians(_yaw)) * glm::cos(glm::radians(_pitch));
	_forward.y = sin(glm::radians(_pitch));
	_forward.z = sin(glm::radians(_yaw)) * glm::cos(glm::radians(_pitch));
	_forward = glm::normalize(_forward);

	glm::vec3 desiredDirection = glm::vec3(0.0f, 0.0f, 0.0f);

	float speed = _moveSpeed;

	if (keyStates[SDL_SCANCODE_W])
		desiredDirection += _forward;
	if (keyStates[SDL_SCANCODE_S])
		desiredDirection -= _forward;
	if (keyStates[SDL_SCANCODE_A])
		desiredDirection -= glm::normalize(glm::cross(_forward, glm::vec3(0.0f, 1.0f, 0.0f)));
	if (keyStates[SDL_SCANCODE_D])
		desiredDirection += glm::normalize(glm::cross(_forward, glm::vec3(0.0f, 1.0f, 0.0f)));
	if (keyStates[SDL_SCANCODE_LSHIFT])
		speed *= 3.0f;
	if (keyStates[SDL_SCANCODE_Q])
		_position -= glm::vec3(0.0f, 1.0f, 0.0f) * speed * deltaTime;
	if (keyStates[SDL_SCANCODE_E])
		_position += glm::vec3(0.0f, 1.0f, 0.0f) * speed * deltaTime;


	if (glm::length(desiredDirection) >= 1.0f)
		desiredDirection = glm::normalize(desiredDirection);
	_position += desiredDirection * speed * deltaTime;
}

glm::mat4 Camera::GetViewMatrix()
{
	return glm::lookAt(_position, _position + _forward, glm::vec3(0.0f, 1.0f, 0.0f));
}

Frustum Camera::GetFrustum(float aspectRatio)
{
	// frustum with planes pointing inside the frustum;
	Frustum frustum;
	frustum.nearPlane = {_position + _forward * _nearPlane, _forward};
	frustum.farPlane = {_position + _forward * _farPlane, -_forward};

	glm::vec3 right = GetRight();

	float farHalfHeight = glm::tan(glm::radians(_fov) * 0.5f) * _farPlane;
	float farHalfWidth = farHalfHeight * aspectRatio;

	glm::vec3 vecOnRightPlane = -_forward * _farPlane + (-right * farHalfWidth);
	glm::vec3 vecOnLeftPlane = _forward * _farPlane + (-right * farHalfWidth);
	glm::vec3 vecOnUpPlane = _forward * _farPlane + (GetUp() * farHalfHeight);
	glm::vec3 vecOnDownPlane = -_forward * _farPlane + (GetUp() * farHalfHeight);
	frustum.rightPlane = {_position, glm::normalize(glm::cross(vecOnRightPlane, GetUp()))};
	frustum.leftPlane = {_position, glm::normalize(glm::cross(vecOnLeftPlane, GetUp()))};
	frustum.upPlane = {_position, glm::normalize(glm::cross(vecOnUpPlane, GetRight()))};
	frustum.downPlane = {_position, glm::normalize(glm::cross(vecOnDownPlane, GetRight()))};
	return frustum;
}

glm::vec3 Camera::GetRight()
{
	return glm::normalize(glm::cross(_forward, glm::vec3(0.0f, 1.0f, 0.0f)));
}

glm::vec3 Camera::GetForward()
{
	return _forward;
}

glm::vec3 Camera::GetUp()
{
	return glm::normalize(glm::cross(-_forward, GetRight()));
}
