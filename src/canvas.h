#ifndef CANVAS_H
#define CANVAS_H

#include "SDL3/SDL_render.h"
#include "SDL3/SDL_video.h"
#include "sprites.h"

class Canvas
{
public:
	Canvas();
	~Canvas();
	Sprite *get_sprite();
	SDL_Texture *get_texture();
	SDL_Renderer *get_renderer();
private:
	SDL_Texture *texture;
	SDL_Renderer *renderer;
	SDL_Window *window;

	Sprite *sprite;

	const char *sprite_filename = "sprite.png";
	const float screen_w = 200;
	const float screen_h = 150;
};

#endif // CANVAS_H
