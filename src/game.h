#ifndef GAME_H
#define GAME_H

#include "animations.h"
#include "entities.h"
#include "canvas.h"

enum Action { ACTION_SHOOT };

class Game
{
public:
    void createInvaders();
    void createShip();
    void process_action(Action);
    void move();
    void collisions();
    void animate();
    void render(Canvas *canvas);
private:
    vector<Invader*> invaders;
    Ship *ship;
    vector<Bullet*> bullets;
    vector<Animation*> animations;

    int transition_speed = 700;
    int last_transition = 0;

    float padding = 5;
};


#endif // GAME_H
