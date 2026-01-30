#include "entities.h"
#include "SDL3/SDL_render.h"
#include "SDL3/SDL_scancode.h"
#include "canvas.h"
#include <vector>

Entity::Entity(float x, float y, float w, float h)
{
	position.x = x;
	position.y = y;
	position.w = w;
	position.h = h;
}
void Entity::render(Canvas *canvas){};
bool Entity::is_out()
{
    return position.x < 0 || position.x > SCREEN_W || position.y < 0 || position.y > SCREEN_H;
}
SDL_FRect Entity::get_position()
{
    return position;
}

Bullet::Bullet(float x, float y, float w, float h, float dx, float dy): Entity(x, y, w, h)
{
	direction = { dx, dy };
}
void Bullet::render(Canvas *canvas)
{
    SDL_SetRenderDrawColor(canvas->get_renderer(), 255, 255, 255, 255);
    SDL_RenderFillRect(canvas->get_renderer(), &position);
}

void Bullet::move()
{
    int time = SDL_GetTicks();
    position.x += direction.first * speed * (time - last_moved);
    position.y += direction.second * speed * (time - last_moved);
    last_moved = time;
}

ShipBullet::ShipBullet(float x, float y): Bullet(x, y, 1, 3, 0, -1){}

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
void Ship::shoot(vector<Bullet*> *bullets)
{
    int time = SDL_GetTicks();
    if (time - last_shot < cadnece)
    {
        return;
    }
    last_shot = time;
    ShipBullet *bullet = new ShipBullet(position.x, position.y);
    bullets->push_back(bullet);
}
void Ship::move()
{
    const bool *key_states = SDL_GetKeyboardState(NULL);
    int direction = 0;

    if (key_states[SDL_SCANCODE_D] || key_states[SDL_SCANCODE_RIGHT]) {
        direction += 1;
    } 
    if (key_states[SDL_SCANCODE_A] || key_states[SDL_SCANCODE_LEFT]) {
        direction += -1;
    }

    if (direction > 0 && position.x + position.w >= SCREEN_W - PADDING)
    {
        return;
    }
    if (direction < 0 && position.x <= PADDING)
    {
        return;
    }

    int time = SDL_GetTicks();
    position.x += direction * speed * (time - last_moved);
    last_moved = time;
}
void Ship::render(Canvas *canvas)
{
	SDL_FRect src = canvas->get_sprite()->getShipSprite();
	SDL_RenderTexture(canvas->get_renderer(), canvas->get_texture(), &src, &position);
}
