#pragma once
#include <glm/glm.hpp>

#include <glm/gtc/matrix_transform.hpp>

inline glm::mat4 CreateTRS(glm::vec3 translation, glm::vec3 rotationDeg, glm::vec3 scale)
{
	glm::mat4 trans = glm::mat4(1.0f);
	trans = glm::translate(trans, translation);
	trans = glm::rotate(trans, glm::radians(rotationDeg.x), glm::vec3(1.0f, 0.0f, 0.0f));
	trans = glm::rotate(trans, glm::radians(rotationDeg.y), glm::vec3(0.0f, 1.0f, 0.0f));
	trans = glm::rotate(trans, glm::radians(rotationDeg.z), glm::vec3(0.0f, 0.0f, 1.0f));
	trans = glm::scale(trans, scale);
	return trans;
}
