#pragma once

#include <glm/glm.hpp>
#include <glad/glad.h>

#include "SDL3/SDL.h"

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
	Texture(const char *texturePath, TextureFiltering textureFiltering = BILINEAR, TextureWrapping wrapMode = REPEAT,glm::vec4 borderColor = glm::vec4(1.0f, 1.0f, 1.0f, 1.0f))
	{
		SDL_PathInfo info;
		if (!SDL_GetPathInfo(texturePath, &info) || info.type != SDL_PATHTYPE_FILE)
		{
			SDL_LogError(0, "Path is not a file!(%s)", texturePath);
			return;
		}
		SDL_Surface *data = SDL_LoadJPG(texturePath);
		if (!data->pixels)
		{
			// maybe to a fallback texture here
			SDL_LogError(0, "Failed to load pixels");
			return;
		}

		glGenTextures(1, &_textureID);
		glBindTexture(GL_TEXTURE_2D, _textureID);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, TextureWrappingToGLenum(wrapMode));
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, TextureWrappingToGLenum(wrapMode));
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, TextureFilteringToGLenum(textureFiltering));
		if (wrapMode == CLAMP_TO_BORDER)
		{
			float col[] = {borderColor.r, borderColor.g, borderColor.b, borderColor.a};
			glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, col);
		}

		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, data->w, data->h, 0, GL_RGB, GL_UNSIGNED_BYTE, data->pixels);
		glGenerateMipmap(GL_TEXTURE_2D);

		SDL_DestroySurface(data);
	}

	void Use(unsigned int textureIndex)
	{
		glActiveTexture(GL_TEXTURE0 + textureIndex);
		glBindTexture(GL_TEXTURE_2D, _textureID);
	}

	int GetWidth() const {return _width;}
	int GetHeight() const {return _height;}
	int GetTextureID() const {return _textureID;}
};

