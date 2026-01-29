#include "canvas.h"
#include "SDL3/SDL_log.h"
#include "SDL3_image/SDL_image.h"
#include "sprites.h"

Canvas::Canvas()
{
	if (!SDL_CreateWindowAndRenderer("Space Invaders", 800, 600, 0, &window, &renderer)) {
		SDL_Log("Couldn't create window/renderer: %s", SDL_GetError());
		return;
	}
	SDL_SetRenderLogicalPresentation(renderer, screen_w, screen_h, SDL_LOGICAL_PRESENTATION_LETTERBOX);

	// Create texture from sprites
	texture = IMG_LoadTexture(renderer, sprite_filename);
	if (!texture)
	{
		SDL_Log("Couldn't create texture: %s", SDL_GetError());
		return;
	}

	sprite = new Sprite();
}

Canvas::~Canvas()
{
	delete sprite;
}

Sprite *Canvas::get_sprite()
{
	return sprite;
}
SDL_Texture *Canvas::get_texture()
{
	return texture;
}
SDL_Renderer *Canvas::get_renderer()
{
	return renderer;
}
