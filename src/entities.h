#ifndef ENTITIES_H
#define ENTITIES_H

#include "SDL3/SDL_rect.h"
#include "SDL3/SDL_timer.h"
#include "canvas.h"

class Entity
{
public:
    Entity(float x, float y, float w, float h);
    virtual void render(Canvas *canvas);
    bool is_out();
    SDL_FRect get_position();
protected:
    SDL_FRect position;
};

class Bullet : public Entity
{
public:
	Bullet(float x, float y, float w, float h, float dx, float dy);
	void move();
    void render(Canvas *canvas) override;
private:
	pair<float, float> direction;
	float speed = 0.1f;
	int last_moved = SDL_GetTicks();

};

class ShipBullet : public Bullet
{
public:
	ShipBullet(float x, float y);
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
    void shoot(vector<Bullet*> *bullets);
    void move();
    void render(Canvas *canvas) override;
private:
    int last_moved = SDL_GetTicks();
    float speed = .05;

    int last_shot = -500;
    float cadnece = 500;
};


#endif // ENTITIES_H
