#pragma once
#include <SDL3/SDL.h>
#include <glad/glad.h>

#include "Camera.h"
#include "Shader.h"
#include "Texture.h"

class Renderer
{
	GLuint vertexArrayObject = 0;
	GLuint vertexBufferObject = 0;
	GLuint elementBufferObject = 0;

	int nElementsInBuffer = 0;

	Shader defaultShader;
	Texture defaultTexture;

public:
	void Setup();

	void Render(SDL_Window *window, Camera *camera);

	void TestTriangle();
};
