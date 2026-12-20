#include "Rendering/Renderer.h"

#include <Helper/MatrixHelper.h>

void Renderer::Setup()
{
	glViewport(0, 0, 1280, 720);
	glClearColor(0.1f, 0.0f, 0.0f, 1.0f);
	glEnable(GL_DEPTH_TEST);

	SDL_GL_SetSwapInterval(1);
}

void Renderer::TestTriangle()
{
	Mesh *mesh = new Mesh();
	Texture *firstTexture = new Texture("D:/OtherProjects/BachelorClippingCPUvsGPU/Assets/container.jpg");
	Texture *secondTexture = new Texture("D:/OtherProjects/BachelorClippingCPUvsGPU/Assets/container2.jpg");
	Texture *textures[2] = {firstTexture, secondTexture};

	Shader* shader = new Shader("D:/OtherProjects/BachelorClippingCPUvsGPU/src/shaders/vertexShader.glsl",
		"D:/OtherProjects/BachelorClippingCPUvsGPU/src/shaders/fragmentShader.glsl");

	Material* material = new Material(shader, textures, 2);

	Model *model = new Model(mesh, material);
	testObject = Object(model, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(1.0f, 1.0f, 1.0f));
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

	testObject.Draw(&view, &projection);


	if (!SDL_GL_SwapWindow(window))
	{
		printf("SwapWindow failed! %s\n", SDL_GetError());
	}
}