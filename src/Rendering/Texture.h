#pragma once

#include <glm/glm.hpp>
#include <glad/glad.h>
#include <SDL3/SDL.h>

enum TextureWrapping
{
	REPEAT,
	MIRRORED_REPEAT,
	CLAMP_TO_EDGE,
	CLAMP_TO_BORDER,
};

enum TextureFiltering
{
	POINT,
	BILINEAR,
};

inline GLint TextureWrappingToGLenum(const TextureWrapping wrapMode)
{
	switch (wrapMode)
	{
		case REPEAT:
		default:
			return GL_REPEAT;
		case MIRRORED_REPEAT:
			return GL_MIRRORED_REPEAT;
		case CLAMP_TO_EDGE:
			return GL_CLAMP_TO_EDGE;
		case CLAMP_TO_BORDER:
			return GL_CLAMP_TO_BORDER;
	}
}

inline GLint TextureFilteringToGLenum(const TextureFiltering filtering)
{
	switch (filtering)
	{
		case POINT:
			return GL_NEAREST;
		case BILINEAR:
		default:
			return GL_LINEAR;
	}
}

class Texture
{
private:
	int _width = 0;
	int _height = 0;

	GLuint _textureID;

public:
	Texture() = default;
	Texture(const char *texturePath, TextureFiltering textureFiltering = BILINEAR, TextureWrapping wrapMode = REPEAT, glm::vec4 borderColor = glm::vec4(0.0f, 0.0f, 0.0f, 1.0f));
	void Use(unsigned int textureIndex);

	int GetWidth() const {return _width;}
	int GetHeight() const {return _height;}
	int GetTextureID() const {return _textureID;}
};

