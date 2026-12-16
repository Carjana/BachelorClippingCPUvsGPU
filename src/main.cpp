#include <iostream>
#include <SDL3/SDL.h>
#include <glad/glad.h>

#include "Rendering/Renderer.h"

int main()
{
	SDL_Init(SDL_INIT_VIDEO);
	SDL_SetLogPriorities(SDL_LOG_PRIORITY_TRACE);

	SDL_Window *window = SDL_CreateWindow("Window", 1280, 720, SDL_WINDOW_RESIZABLE | SDL_WINDOW_OPENGL);
	SDL_GLContext sdlGlContext = SDL_GL_CreateContext(window);

	bool running = true;

	if (!gladLoadGLLoader((GLADloadproc)SDL_GL_GetProcAddress))
	{
		printf("Glad failed to initialize!\n");
		return -1;
	}

	Renderer renderer = Renderer();

	renderer.Setup();
	renderer.TestTriangle();

	while (running)
	{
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

		renderer.Render(window);
	}

	SDL_GL_DestroyContext(sdlGlContext);
	SDL_DestroyWindow(window);
	SDL_Quit();
	return 0;
}
