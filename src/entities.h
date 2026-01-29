#ifndef ENTITIES_H
#define ENTITIES_H

#include "SDL3/SDL_rect.h"
#include "SDL3/SDL_render.h"
#include "canvas.h"
#include "sprites.h"

class Entity
{
public:
    Entity(float x, float y, float w, float h);
    void move(float dx, float dy);
    virtual void render(Canvas *canvas);
protected:
    SDL_FRect position;
};


class Invader: public Entity{
public:
    Invader(float x, float y, float w, float h);
    void toggleSprite();
protected:
    bool alt = false;
};

class Squid: public Invader
{
public:
    Squid(float x, float y);
    void render(Canvas *canvas) override;
    
};

class Crab: public Invader
{
public:
    Crab(float x, float y);
    void render(Canvas *canvas) override;
    
};

class Octopus: public Invader
{
public:
    Octopus(float x, float y);
    void render(Canvas *canvas) override;
    
};

class Ship: public Entity
{
public:
    Ship(float x, float y);
    void render(Canvas *canvas) override;
};

#endif // ENTITIES_H
