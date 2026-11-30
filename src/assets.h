#pragma once

#include <SDL3/SDL.h>
#include <string>

struct Assets
{
	//std::vector<SDL_Texture*> textures;
	SDL_Texture *idleTex, *recoverTex, *flickTex, *mosquitoTex;

	std::string resourcePath(const std::string& file);
	bool load(SDL_Renderer* r);
	void destroy();
};