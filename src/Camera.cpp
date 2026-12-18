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

	if (keyStates[SDL_SCANCODE_W])
		desiredDirection += _forward;
	if (keyStates[SDL_SCANCODE_S])
		desiredDirection -= _forward;
	if (keyStates[SDL_SCANCODE_A])
		desiredDirection -= glm::normalize(glm::cross(_forward, glm::vec3(0.0f, 1.0f, 0.0f)));
	if (keyStates[SDL_SCANCODE_D])
		desiredDirection += glm::normalize(glm::cross(_forward, glm::vec3(0.0f, 1.0f, 0.0f)));
	if (keyStates[SDL_SCANCODE_Q])
		_position -= glm::vec3(0.0f, 1.0f, 0.0f) * _moveSpeed * deltaTime;
	if (keyStates[SDL_SCANCODE_E])
		_position += glm::vec3(0.0f, 1.0f, 0.0f) * _moveSpeed * deltaTime;

	if (glm::length(desiredDirection) >= 1.0f)
		desiredDirection = glm::normalize(desiredDirection);
	_position += desiredDirection * _moveSpeed * deltaTime;
}

glm::mat4 Camera::GetViewMatrix()
{
	return glm::lookAt(_position, _position + _forward, glm::vec3(0.0f, 1.0f, 0.0f));
}