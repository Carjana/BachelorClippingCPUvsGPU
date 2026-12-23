#pragma once
#include <SDL3/SDL.h>

#include "Camera.h"
#include "Rendering/Scene.h"

class Renderer
{
	Scene activeScene;

public:
	void Setup();

	void Render(SDL_Window *window, Camera *camera);

	void TestTriangle();
};
