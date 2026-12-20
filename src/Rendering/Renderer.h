#pragma once
#include <SDL3/SDL.h>

#include "Camera.h"
#include "ObjectAbstractions/Object.h"

class Renderer
{
	Object testObject;

public:
	void Setup();

	void Render(SDL_Window *window, Camera *camera);

	void TestTriangle();
};
