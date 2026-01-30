#include "sprites.h"

Sprite::Sprite()
{
    sprites.push_back({ 25 * scale, 0, 8 * scale, 8 * scale});          // Squid
    sprites.push_back({ 25 * scale, 9 * scale, 8 * scale, 8 * scale});  // Squid alt
    sprites.push_back({ 0, 0, 11 * scale, 8 * scale});                  // Crab
    sprites.push_back({ 0, 9 * scale, 11 * scale, 8 * scale});          // Crab alt
    sprites.push_back({ 12 * scale, 0, 12 * scale, 8 * scale});         // Octopus
    sprites.push_back({ 12 * scale, 9 * scale, 12 * scale, 8 * scale}); // Octopus alt
    sprites.push_back({ 51 * scale, 0, 13 * scale, 16 * scale});        // Ship

    sprites.push_back({ 65 * scale, 0, 9 * scale, 9 * scale});          // Explosion: frame 1
    sprites.push_back({ 65 * scale, 10 * scale, 9 * scale, 9 * scale});         // Explosion: frame 2
    sprites.push_back({ 65 * scale, 20 * scale, 9 * scale, 9 * scale});         // Explosion: frame 3
    sprites.push_back({ 65 * scale, 30 * scale, 9 * scale, 9 * scale});         // Explosion: frame 4
    sprites.push_back({ 65 * scale, 40 * scale, 9 * scale, 9 * scale});         // Explosion: frame 5
}
SDL_FRect Sprite::getSprite(int sprite_id)
{
    return sprites.at(sprite_id);
}
SDL_FRect Sprite::getSquidSprite(bool alt)
{
    if (alt)
    {
        return getSprite(1);
    }
    return getSprite(0);
}
SDL_FRect Sprite::getCrabSprite(bool alt)
{
    if (alt)
    {
        return getSprite(3);
    }
    return getSprite(2);
}
SDL_FRect Sprite::getOctopusSprite(bool alt)
{
    if (alt)
    {
        return getSprite(5);
    }
    return getSprite(4);
}
SDL_FRect Sprite::getShipSprite()
{
    return getSprite(6);
}
SDL_FRect Sprite::getExplosion(int frame)
{
    return getSprite(7 + frame);
}
