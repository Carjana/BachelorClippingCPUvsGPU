#pragma once
#include "Rendering/ObjectAbstractions/Material.h"
#include "Rendering/ObjectAbstractions/Mesh.h"
#include "Rendering/ObjectAbstractions/Model.h"
#include "Rendering/ObjectAbstractions/Object.h"

constexpr int MAX_MATERIALS = 100;
constexpr int MAX_SHADERS = 100;
constexpr int MAX_TEXTURES = 100;
constexpr int MAX_MESHES = 100;
constexpr int MAX_MODELS = 100;
constexpr int MAX_OBJECTS = 1000;

class Scene
{
public:
	// TODO: do not save here. Make some kind of Asset class that saves all the assets and can be shared between scenes.
	// save handles here (ind in array in AssetHandler)
	// e.g. introduce actual files that save the relation between textures, shaders and so on.
	// texture.json contains a int identifier and string path
	// a material.json contains a int shaderHandle and int textureHandle.
	// or maybe fuck that and focus on the culling?
	Material Materials[MAX_MATERIALS] = {};
	Shader Shaders[MAX_SHADERS] = {};
	Texture Textures[MAX_TEXTURES] = {};
	Mesh Meshes[MAX_MESHES] = {};
	Model Models[MAX_MODELS] = {};
	Object Objects[MAX_OBJECTS] = {};

	int NMaterials = 0;
	int NShaders = 0;
	int NTextures = 0;
	int NMeshes = 0;
	int NModels = 0;
	int NObjects = 0;

	void GenerateScene();
	// TODO: Scene file format
	// void LoadScene(const char* scenePath);
};
