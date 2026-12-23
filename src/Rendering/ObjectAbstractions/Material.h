#pragma once
#include "Rendering/Shader.h"
#include "Rendering/Texture.h"

#include <string>

constexpr int NMAX_TEXTURES = 10;

struct Material
{
	Shader *ModelShader;
	Texture *ModelTextures[NMAX_TEXTURES] = {};
	int NTextures = 0;

	Material() = default;

	Material(Shader* shader, Texture** textures, int nTextures)
	{
		ModelShader = shader;
		for (int i = 0; i < nTextures; ++i)
		{
			ModelTextures[i] = textures[i];
		}
		NTextures = nTextures;
	}

	void Use(const glm::mat4 *modelMatrix, const glm::mat4 *viewMatrix, const glm::mat4 *projectionMatrix) const
	{
		ModelShader->Use();
		for (int i = 0; i < NTextures; ++i)
		{
			ModelShader->SetInt(std::string("texture").append(std::to_string(i)).c_str(), i);
			ModelTextures[i]->Use(i);
		}
		ModelShader->SetInt("texture1", 0);
		ModelShader->SetInt("texture2", 1);
		ModelShader->SetMat4("modelMatrix", *modelMatrix);
		ModelShader->SetMat4("viewMatrix", *viewMatrix);
		ModelShader->SetMat4("projectionMatrix", *projectionMatrix);
	}
};
