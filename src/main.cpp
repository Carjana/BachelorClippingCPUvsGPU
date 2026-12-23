#include <iostream>
#include <string>
#include <SDL3/SDL.h>
#include <glad/glad.h>

#include "Rendering/Renderer.h"

int main()
{
	SDL_Init(SDL_INIT_VIDEO);
	SDL_SetLogPriorities(SDL_LOG_PRIORITY_TRACE);

	SDL_Window *window = SDL_CreateWindow("Window", 1280, 720, SDL_WINDOW_RESIZABLE | SDL_WINDOW_OPENGL);
	SDL_GLContext sdlGlContext = SDL_GL_CreateContext(window);

	// this is optional and required, when dealing with multiple windows
	SDL_GL_MakeCurrent(window, sdlGlContext);

	bool running = true;

	if (!gladLoadGLLoader((GLADloadproc)SDL_GL_GetProcAddress))
	{
		SDL_LogError(0, "Glad failed to initialize!");
		return -1;
	}

	Renderer renderer = Renderer();
	Camera camera = Camera();

	renderer.Setup();
	renderer.TestTriangle();

	float time = 0.0f;
	double deltaTime = 0.0f;

	while (running)
	{
		Uint64 start = SDL_GetTicks();
		SDL_Event event;
		while (SDL_PollEvent(&event))
		{
			switch (event.type)
			{
				case SDL_EVENT_QUIT:
					running = false;
					break;
				case SDL_EVENT_WINDOW_RESIZED:
					glViewport(0, 0, event.window.data1, event.window.data2);
					break;
				case SDL_EVENT_KEY_UP:
					if (event.key.key == SDLK_ESCAPE)
						running = false;
					break;
				default:
					break;
			}
		}
		camera.Update((float)deltaTime);
		renderer.Render(window, &camera);

		Uint64 end = SDL_GetTicks();
		deltaTime = (end - start) / 1000.0f;
		time += deltaTime;
		char title[256] = {};
		SDL_snprintf(title, sizeof(title) / sizeof(title[0]), "FPS: %.2f", 1.0f / deltaTime);
		SDL_SetWindowTitle(window, title);
	}

	SDL_GL_DestroyContext(sdlGlContext);
	SDL_DestroyWindow(window);
	SDL_Quit();
	return 0;
}
