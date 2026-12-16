#include "Texture.h"

Texture::Texture(const char *texturePath, TextureFiltering textureFiltering, TextureWrapping wrapMode,glm::vec4 borderColor)
{
	SDL_Surface *data = SDL_LoadJPG(texturePath);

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
	if (!data->pixels)
	{
		SDL_LogError(0, "Failed to load pixels");
	}
	else
	{
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, data->w, data->h, 0, GL_RGB, GL_UNSIGNED_BYTE, data->pixels);
		glGenerateMipmap(GL_TEXTURE_2D);
	}
	SDL_DestroySurface(data);
}

void Texture::Use()
{
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, _textureID);
}
