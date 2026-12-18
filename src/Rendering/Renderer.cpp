#include "Rendering/Renderer.h"

#include <Helper/MatrixHelper.h>

void Renderer::Setup()
{
	glViewport(0, 0, 1280, 720);
	glClearColor(0.1f, 0.0f, 0.0f, 1.0f);
	glEnable(GL_DEPTH_TEST);

	SDL_GL_SetSwapInterval(1);

	glGenVertexArrays(1, &vertexArrayObject);
	glGenBuffers(1, &vertexBufferObject);
	glGenBuffers(1, &elementBufferObject);
	defaultShader = Shader("D:/OtherProjects/BachelorClippingCPUvsGPU/src/shaders/vertexShader.glsl",
		"D:/OtherProjects/BachelorClippingCPUvsGPU/src/shaders/fragmentShader.glsl");
	defaultTexture = Texture("D:/OtherProjects/BachelorClippingCPUvsGPU/Assets/container.jpg");
}

void Renderer::TestTriangle()
{
	// position as its own buffer, so when we do a depth only pass, we dont need normal, uv, etc.
	// in general: one buffer. one object saves its spot in the buffer
	// but how to do the buffer binding then? also how to VertexAttribPointer with multiple buffers?
	// solution: different shaders and different depth vertex buffers. one vertex Buffer for only positions, one for everything

	float vertices[] = {
    // Pos                // col             // uv
    // Back face (-Z) - Fixed (CCW)
    -0.5f, -0.5f, -0.5f,  0.0f, 0.0f, 0.0f,  0.0f, 0.0f,
     0.5f,  0.5f, -0.5f,  0.0f, 0.0f, 0.0f,  1.0f, 1.0f,
     0.5f, -0.5f, -0.5f,  0.0f, 0.0f, 0.0f,  1.0f, 0.0f,
     0.5f,  0.5f, -0.5f,  0.0f, 0.0f, 0.0f,  1.0f, 1.0f,
    -0.5f, -0.5f, -0.5f,  0.0f, 0.0f, 0.0f,  0.0f, 0.0f,
    -0.5f,  0.5f, -0.5f,  0.0f, 0.0f, 0.0f,  0.0f, 1.0f,

    // Front face (+Z) - Already CCW
    -0.5f, -0.5f,  0.5f,  0.0f, 0.0f, 0.0f,  0.0f, 0.0f,
     0.5f, -0.5f,  0.5f,  0.0f, 0.0f, 0.0f,  1.0f, 0.0f,
     0.5f,  0.5f,  0.5f,  0.0f, 0.0f, 0.0f,  1.0f, 1.0f,
     0.5f,  0.5f,  0.5f,  0.0f, 0.0f, 0.0f,  1.0f, 1.0f,
    -0.5f,  0.5f,  0.5f,  0.0f, 0.0f, 0.0f,  0.0f, 1.0f,
    -0.5f, -0.5f,  0.5f,  0.0f, 0.0f, 0.0f,  0.0f, 0.0f,

    // Left face (-X) - Already CCW
    -0.5f,  0.5f,  0.5f,  0.0f, 0.0f, 0.0f,  1.0f, 0.0f,
    -0.5f,  0.5f, -0.5f,  0.0f, 0.0f, 0.0f,  1.0f, 1.0f,
    -0.5f, -0.5f, -0.5f,  0.0f, 0.0f, 0.0f,  0.0f, 1.0f,
    -0.5f, -0.5f, -0.5f,  0.0f, 0.0f, 0.0f,  0.0f, 1.0f,
    -0.5f, -0.5f,  0.5f,  0.0f, 0.0f, 0.0f,  0.0f, 0.0f,
    -0.5f,  0.5f,  0.5f,  0.0f, 0.0f, 0.0f,  1.0f, 0.0f,

    // Right face (+X) - Fixed (CCW)
     0.5f,  0.5f,  0.5f,  0.0f, 0.0f, 0.0f,  1.0f, 0.0f,
     0.5f, -0.5f, -0.5f,  0.0f, 0.0f, 0.0f,  0.0f, 1.0f,
     0.5f,  0.5f, -0.5f,  0.0f, 0.0f, 0.0f,  1.0f, 1.0f,
     0.5f, -0.5f, -0.5f,  0.0f, 0.0f, 0.0f,  0.0f, 1.0f,
     0.5f,  0.5f,  0.5f,  0.0f, 0.0f, 0.0f,  1.0f, 0.0f,
     0.5f, -0.5f,  0.5f,  0.0f, 0.0f, 0.0f,  0.0f, 0.0f,

    // Bottom face (-Y) - Already CCW
    -0.5f, -0.5f, -0.5f,  0.0f, 0.0f, 0.0f,  0.0f, 1.0f,
     0.5f, -0.5f, -0.5f,  0.0f, 0.0f, 0.0f,  1.0f, 1.0f,
     0.5f, -0.5f,  0.5f,  0.0f, 0.0f, 0.0f,  1.0f, 0.0f,
     0.5f, -0.5f,  0.5f,  0.0f, 0.0f, 0.0f,  1.0f, 0.0f,
    -0.5f, -0.5f,  0.5f,  0.0f, 0.0f, 0.0f,  0.0f, 0.0f,
    -0.5f, -0.5f, -0.5f,  0.0f, 0.0f, 0.0f,  0.0f, 1.0f,

    // Top face (+Y) - Fixed (CCW)
    -0.5f,  0.5f, -0.5f,  0.0f, 0.0f, 0.0f,  0.0f, 1.0f,
     0.5f,  0.5f,  0.5f,  0.0f, 0.0f, 0.0f,  1.0f, 0.0f,
     0.5f,  0.5f, -0.5f,  0.0f, 0.0f, 0.0f,  1.0f, 1.0f,
     0.5f,  0.5f,  0.5f,  0.0f, 0.0f, 0.0f,  1.0f, 0.0f,
    -0.5f,  0.5f, -0.5f,  0.0f, 0.0f, 0.0f,  0.0f, 1.0f,
    -0.5f,  0.5f,  0.5f,  0.0f, 0.0f, 0.0f,  0.0f, 0.0f
};

	unsigned int indices[36];

	for (int i = 0; i < 36; ++i)
		indices[i] = i;

	nElementsInBuffer = sizeof(indices) / sizeof(unsigned int);

	glBindVertexArray(vertexArrayObject);

	glBindBuffer(GL_ARRAY_BUFFER, vertexBufferObject);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, elementBufferObject);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *)(3 * sizeof(float)));
	glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *)(6 * sizeof(float)));
	glEnableVertexAttribArray(0);
	glEnableVertexAttribArray(1);
	glEnableVertexAttribArray(2);
}

void Renderer::Render(SDL_Window *window, Camera* camera)
{
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
	glCullFace(GL_BACK);
	glEnable(GL_CULL_FACE);

	glm::mat4 model = glm::mat4(1.0f);
	Uint64 ticks = 0;
	model = glm::rotate(model, glm::radians((float)ticks * 0.1f), glm::vec3(1.0f, 1.0f, 0.0f));

	// first person
	glm::mat4 view = camera->GetViewMatrix();

	int width;
	int height;
	SDL_GetWindowSize(window, &width, &height);

	glm::mat4 projection = glm::perspective(glm::radians(camera->GetFOV()), (float)width/(float)height, camera->GetNearPlane(), camera->GetFarPlane());

	defaultShader.Use();
	defaultShader.SetInt("texture1", 0);
	defaultShader.SetMat4("modelMatrix", model);
	defaultShader.SetMat4("viewMatrix", view);
	defaultShader.SetMat4("projectionMatrix", projection);
	defaultTexture.Use(0);

	glm::vec3 cubePositions[] = {
		glm::vec3( 0.0f,  0.0f,  0.0f),
		glm::vec3( 2.0f,  5.0f, -15.0f),
		glm::vec3(-1.5f, -2.2f, -2.5f),
		glm::vec3(-3.8f, -2.0f, -12.3f),
		glm::vec3( 2.4f, -0.4f, -3.5f),
		glm::vec3(-1.7f,  3.0f, -7.5f),
		glm::vec3( 1.3f, -2.0f, -2.5f),
		glm::vec3( 1.5f,  2.0f, -2.5f),
		glm::vec3( 1.5f,  0.2f, -1.5f),
		glm::vec3(-1.3f,  1.0f, -1.5f)
	};

	glBindVertexArray(vertexArrayObject);

	for (int i = 1; i < 11; ++i)
	{
		model = glm::mat4(1.0f);
		model = CreateTRS(cubePositions[i-1], glm::vec3(ticks * i *0.1f, ticks * i * 0.2f, ticks * i *-0.03f), glm::vec3(1.0f));
		defaultShader.SetMat4("modelMatrix", model);
		glDrawElements(GL_TRIANGLES, nElementsInBuffer, GL_UNSIGNED_INT, 0);
	}


	//glDrawArrays(GL_TRIANGLES, 0, 3);

	if (!SDL_GL_SwapWindow(window))
	{
		printf("SwapWindow failed! %s\n", SDL_GetError());
	}
}