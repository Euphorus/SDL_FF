#include "assets.h"
#include "SDL3_image/SDL_image.h"
#include <string>
#include <vector>

std::string resourcePath(const std::string& file)
{
	//I need this 
	const char* base = SDL_GetBasePath();
	std::string besideExe = std::string(base ? base : "") + "resources/" + file;
	if (SDL_GetPathInfo(besideExe.c_str(), nullptr))
		return besideExe;

	//fallback 
	return std::string(RESOURCES_PATH) + file;
}

//Textures are looked up in the RESOURCES folder cause I am lazy to make a separate file for stuff
static SDL_Texture* loadTexture(SDL_Renderer* renderer, const std::string& filepath)
{
	std::vector<SDL_Texture*> textures;
	//load game assets
	SDL_Texture* tex = IMG_LoadTexture(renderer, filepath.c_str());
	SDL_SetTextureScaleMode(tex, SDL_SCALEMODE_NEAREST);
	textures.push_back(tex);

	if (!tex)
		SDL_Log("Could not load this shit %s: %s", filepath.c_str(), SDL_GetError());
	else
		SDL_SetTextureScaleMode(tex, SDL_SCALEMODE_LINEAR);
	return tex;
}

bool Assets::load(SDL_Renderer* r)
{
	idleTex = loadTexture(r, resourcePath("hand_frame_1.png"));
	flickTex = loadTexture(r, resourcePath("hand_frame_2.png"));
	recoverTex = loadTexture(r, resourcePath("hand_frame_3.png"));
	mosquitoTex = loadTexture(r, resourcePath("mosquito_frame.png"));

	return idleTex && flickTex && recoverTex && mosquitoTex;
}

void Assets::destroy()
{
	std::vector<SDL_Texture*> textures;
	for (auto& t : textures)
	{
		SDL_DestroyTexture(t);
		t = nullptr;
	}

	SDL_DestroyTexture(mosquitoTex);
	mosquitoTex = nullptr;
}