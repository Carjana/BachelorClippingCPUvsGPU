#include "Rendering/Renderer.h"
#include "glm/gtc/matrix_transform.hpp"
#include "glm/glm.hpp"

void Renderer::Setup()
{
	glViewport(0, 0, 1280, 720);
	glClearColor(0.1f, 0.0f, 0.0f, 1.0f);
	glEnable(GL_DEPTH_TEST);

	SDL_GL_SetSwapInterval(0);
}

void Renderer::TestTriangle()
{
	activeScene = Scene();
	activeScene.GenerateScene();
}

void Renderer::Render(SDL_Window *window, Camera* camera)
{
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
	glCullFace(GL_BACK);
	glEnable(GL_CULL_FACE);

	// first person
	glm::mat4 view = camera->GetViewMatrix();

	int width;
	int height;
	SDL_GetWindowSize(window, &width, &height);

	glm::mat4 projection = glm::perspective(glm::radians(camera->GetFOV()), (float)width/(float)height, camera->GetNearPlane(), camera->GetFarPlane());

	for (int i = 0; i < activeScene.NObjects; ++i)
	{
		AxisAlignedBoundingBox aabb = activeScene.Objects[i].GetBoundingBox();
		//bool isPointInsideFrustum = camera->GetFrustum((float)width/(float)height).IsInsideFrustum(activeScene.Objects[i].Position);
		// TODO: rotation is not considered!
		bool isBoxInsideFrustum = camera->GetFrustum((float)width/(float)height).IsBoxInFrustum(aabb.Center, aabb.HalfExtents);
		if (!isBoxInsideFrustum)
			continue;
		//SDL_Log("IsPoint in frustum: %s Is Box in frustum: %s", (isPointInsideFrustum) ? "true" : "false", (isBoxInsideFrustum) ? "true" : "false");
		activeScene.Objects[i].Draw(&view, &projection);
	}


	if (!SDL_GL_SwapWindow(window))
	{
		SDL_LogError(0, "SwapWindow failed! %s\n", SDL_GetError());
	}
}