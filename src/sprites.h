#ifndef SPRITES_H
#define SPRITES_H

#include "SDL3/SDL_rect.h"
#include <vector>
using namespace std;

class Sprite
{
public:
    Sprite();
    SDL_FRect getSprite(int sprite_id);
    SDL_FRect getSquidSprite(bool alt = false);
    SDL_FRect getCrabSprite(bool alt = false);
    SDL_FRect getOctopusSprite(bool alt = false);
    SDL_FRect getShipSprite();
    SDL_FRect getExplosion(int frame);
private:
    float scale = 8;
    vector<SDL_FRect> sprites;
};

#endif // SPRITES_H
