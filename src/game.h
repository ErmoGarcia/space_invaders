#ifndef GAME_H
#define GAME_H

#include "entities.h"
#include "canvas.h"

class Game
{
public:
    void createInvaders();
    void createShip();
    void render(Canvas *canvas);
private:
    vector<Invader*> invaders;
    Ship *ship;

    int transition_speed = 700;
    int last_transition = 0;

    float padding = 5;
};


#endif // GAME_H
