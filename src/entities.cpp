#include "entities.h"

Entity::Entity(float x, float y, float w, float h)
{
	position.x = x;
	position.y = y;
	position.w = w;
	position.h = h;
}
void Entity::move(float dx, float dy)
{
	position.x += dx;
	position.y += dy;
}
void Entity::render(Canvas *canvas){};

Invader::Invader(float x, float y, float w, float h) : Entity(x, y, w, h) {}
void Invader::toggleSprite()
{
    alt = !alt;
}

Squid::Squid(float x, float y) : Invader(x, y, 8, 8){}
void Squid::render(Canvas *canvas)
{
    SDL_FRect src = canvas->get_sprite()->getSquidSprite(alt);
    SDL_RenderTexture(canvas->get_renderer(), canvas->get_texture(), &src, &position);
}

Crab::Crab(float x, float y) : Invader(x, y, 11, 8){}
void Crab::render(Canvas *canvas) 
{
    SDL_FRect src = canvas->get_sprite()->getCrabSprite(alt);
    SDL_RenderTexture(canvas->get_renderer(), canvas->get_texture(), &src, &position);
}

Octopus::Octopus(float x, float y) : Invader(x, y, 12, 8){}
void Octopus::render(Canvas *canvas) 
{
    SDL_FRect src = canvas->get_sprite()->getOctopusSprite(alt);
    SDL_RenderTexture(canvas->get_renderer(), canvas->get_texture(), &src, &position);
}

Ship::Ship(float x, float y) : Entity(x, y, 13, 16){}
void Ship::render(Canvas *canvas)
{
	SDL_FRect src = canvas->get_sprite()->getShipSprite();
	SDL_RenderTexture(canvas->get_renderer(), canvas->get_texture(), &src, &position);
}
