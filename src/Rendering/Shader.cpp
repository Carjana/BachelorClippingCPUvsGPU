#include "Rendering/Shader.h"

Shader::Shader(const char *vertexShaderPath, const char *fragmentShaderPath)
{
	// Shaders
	// TODO: load shader from relative file
	// std::string path = SDL_GetCurrentDirectory(); // this points to the outputFolder where the SDL.dll is (outputFolder/Debug)

	char *vertexShaderCode = (char*)SDL_LoadFile(vertexShaderPath, nullptr);
	char *fragmentShaderCode = (char*)SDL_LoadFile(fragmentShaderPath, nullptr);

	GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
	glShaderSource(vertexShader, 1, &vertexShaderCode, nullptr);
	glCompileShader(vertexShader);

	GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
	glShaderSource(fragmentShader, 1, &fragmentShaderCode, nullptr);
	glCompileShader(fragmentShader);

	SDL_free(vertexShaderCode);
	SDL_free(fragmentShaderCode);

	if (!ChkShaderCompile(vertexShader) || !ChkShaderCompile(fragmentShader))
		SDL_LogError(0, "Shader compilation failed!");

	ProgramID = glCreateProgram();
	glAttachShader(ProgramID, vertexShader);
	glAttachShader(ProgramID, fragmentShader);
	glLinkProgram(ProgramID);

	if (!ChkShaderProgramLink(ProgramID))
		SDL_LogError(0, "Shader program linking failed!");
	glDeleteShader(vertexShader);
	glDeleteShader(fragmentShader);
}

void Shader::Use()
{
	glUseProgram(ProgramID);
}

void Shader::SetBool(const char *name, bool value)
{
	glUniform1i(glGetUniformLocation(ProgramID, name), value);
}

void Shader::SetFloat(const char *name, float value)
{
	glUniform1f(glGetUniformLocation(ProgramID, name), value);
}

void Shader::SetInt(const char *name, int value)
{
	glUniform1i(glGetUniformLocation(ProgramID, name), value);
}

void Shader::SetVec3(const char *name, glm::vec3 value)
{
	glUniform3f(glGetUniformLocation(ProgramID, name), value.x, value.y, value.z);
}

void Shader::SetVec4(const char *name, glm::vec4 value)
{
	glUniform4f(glGetUniformLocation(ProgramID, name), value.x, value.y, value.z, value.w);
}

void Shader::SetMat4(const char *name, glm::mat4 value)
{
	glUniformMatrix4fv(glGetUniformLocation(ProgramID, name), 1, GL_FALSE, glm::value_ptr(value));
}
