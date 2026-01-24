#include "sprites.h"
#include "SDL3/SDL_rect.h"


bool Sprite::init(SDL_Renderer *renderer)
{
	// Create texture from sprites
	texture = IMG_LoadTexture(renderer, "sprite.png");
	if (!texture)
	{
		SDL_Log("Couldn't create texture: %s", SDL_GetError());
		return false;
	}
	return true;
}


bool Sprite::render(SDL_Renderer *renderer, SDL_FRect *src, SDL_FRect *dst)
{
	if (!texture)
	{
		return false;
	}
	SDL_RenderTexture(renderer, texture, src, dst);
	return true;
}

Sprite::~Sprite()
{

	SDL_DestroyTexture(texture);
}
