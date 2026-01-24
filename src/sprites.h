#ifndef SPRITES_H
#define SPRITES_H

#include "SDL3/SDL_render.h"
#include "SDL3_image/SDL_image.h"

const int SPRITE_INVADER = 0;
const int SPRITE_INVADER_OCT = 1;
const int SPRITE_INVADER_SQUID = 2;
const int SPRITE_SHIP = 3;
const int SPRITE_EXPLOSION = 4;

class Sprite
{
public:
	~Sprite();
	bool init(SDL_Renderer *renderer);
	bool render(SDL_Renderer *renderer, SDL_FRect *src, SDL_FRect *dst);
private:
	SDL_Texture *texture;
};

#endif // SPRITES_H
