#pragma once

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "SDL3/SDL_log.h"
#include "SDL3/SDL_iostream.h"

class Shader
{
public:
	GLuint ProgramID = 0;
	Shader(const char* vertexShaderPath, const char* fragmentShaderPath);
	Shader() = default;

	void Use();
	void SetBool(const char* name, bool value);
	void SetFloat(const char* name, float value);
	void SetInt(const char* name, int value);
	void SetVec3(const char* name, glm::vec3 value);
	void SetVec4(const char* name, glm::vec4 value);
	void SetMat4(const char *name, glm::mat4 value);

	bool ChkShaderCompile(GLuint shader)
	{
		int success;
		char infoLog[512];
		glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
		if (success)
			return true;

		glGetShaderInfoLog(shader, 512, nullptr, infoLog);
		SDL_LogError(0, "%s", infoLog);
		return false;
	}

	bool ChkShaderProgramLink(GLuint program)
	{
		int success;
		char infoLog[512];
		glGetProgramiv(program, GL_LINK_STATUS, &success);
		if (success)
			return true;
		glGetProgramInfoLog(program, 512, nullptr, infoLog);
		SDL_LogError(0, "%s", infoLog);
		return false;
	}
};
