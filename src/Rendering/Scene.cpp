#include "Scene.h"

void Scene::GenerateScene()
{
	Meshes[NMeshes] = Mesh();
	NMeshes++;
	Textures[NTextures] = Texture("D:/OtherProjects/BachelorClippingCPUvsGPU/Assets/container.jpg");
	NTextures++;
	Textures[NTextures] = Texture("D:/OtherProjects/BachelorClippingCPUvsGPU/Assets/container2.jpg");
	NTextures++;
	Texture *textures[2] = {&Textures[0], &Textures[1]};

	Shaders[NShaders] = Shader("D:/OtherProjects/BachelorClippingCPUvsGPU/src/shaders/vertexShader.glsl",
		"D:/OtherProjects/BachelorClippingCPUvsGPU/src/shaders/fragmentShader.glsl");
	NShaders++;
	Materials[NMaterials] = Material(&Shaders[0], textures, 2);
	NMaterials++;

	Models[NModels] = Model(&Meshes[0], &Materials[0]);
	NModels++;

	int rows = 10;
	glm::vec2 offset = glm::vec2(2.0f, 2.0f);

	for (int i = 0; i < MAX_OBJECTS; ++i)
	{
		int row = i % rows;
		int column = i / rows;
		glm::vec3 objectPosition = glm::vec3(0.0f + (float)row * offset.x, 0.0f, 0.0f + (float)column * offset.y);
		Objects[NObjects] = Object(&Models[0], objectPosition, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(1.0f, 1.0f, 1.0f));
		NObjects++;
	}
}

// TODO: Scene file format
// void LoadScene(const char* scenePath)
// {
//
// }