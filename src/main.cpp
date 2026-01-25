#include "SDL3/SDL_error.h"
#include "SDL3/SDL_init.h"
#include "SDL3/SDL_log.h"
#include "SDL3/SDL_rect.h"
#include "SDL3/SDL_render.h"
#include "SDL3/SDL_timer.h"
#include "SDL3/SDL_video.h"
#include "SDL3_image/SDL_image.h"
#include <iostream>
#include <vector>
#define SDL_MAIN_USE_CALLBACKS 1  /* use the callbacks instead of main() */
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
using namespace std;

SDL_Window *window = NULL;
SDL_Renderer *renderer = NULL;
SDL_Texture *texture = NULL;

static const char *sprite_filename = "sprite.png";
static const float SCREEN_W = 200;
static const float SCREEN_H = 150;
static const float PADDING = 5;

class Sprite
{
public:
    Sprite()
    {
        sprites.push_back({ 25 * scale, 0, 8 * scale, 8 * scale});          // Squid
        sprites.push_back({ 25 * scale, 9 * scale, 8 * scale, 8 * scale});  // Squid alt
        sprites.push_back({ 0, 0, 11 * scale, 8 * scale});                  // Crab
        sprites.push_back({ 0, 9 * scale, 11 * scale, 8 * scale});          // Crab alt
        sprites.push_back({ 12 * scale, 0, 12 * scale, 8 * scale});         // Octopus
        sprites.push_back({ 12 * scale, 9 * scale, 12 * scale, 8 * scale}); // Octopus alt
        sprites.push_back({ 51 * scale, 0, 13 * scale, 16 * scale});        // Ship
    }
    SDL_FRect getSprite(int sprite_id)
    {
        return sprites.at(sprite_id);
    }
    SDL_FRect getSquidSprite(bool alt = false)
    {
        if (alt)
        {
            return getSprite(1);
        }
        return getSprite(0);
    }
    SDL_FRect getCrabSprite(bool alt = false)
    {
        if (alt)
        {
            return getSprite(3);
        }
        return getSprite(2);
    }
    SDL_FRect getOctopusSprite(bool alt = false)
    {
        if (alt)
        {
            return getSprite(5);
        }
        return getSprite(4);
    }
    SDL_FRect getShipSprite()
    {
        return getSprite(6);
    }
private:
    float scale = 8;
    vector<SDL_FRect> sprites;
};

class GameObject
{
public:
    GameObject(float x, float y, float w, float h)
    {
        position.x = x;
        position.y = y;
        position.w = w;
        position.h = h;
    }
    void move(float dx, float dy)
    {
        position.x += dx;
        position.y += dy;
    }
    virtual void render(SDL_Renderer *renderer, Sprite *sprite)
    {
        cout << "Wrong!" << endl;
    };
protected:
    SDL_FRect position;
};

class Invader: public GameObject{
public:
    Invader(float x, float y, float w, float h) : GameObject(x, y, w, h) {};
    void toggleSprite()
    {
        alt = !alt;
    }
protected:
    bool alt = false;
};

class Squid: public Invader
{
public:
    Squid(float x, float y) : Invader(x, y, 8, 8){}
    void render(SDL_Renderer *renderer, Sprite *sprite) override
    {
        SDL_FRect src = sprite->getSquidSprite(alt);
        SDL_RenderTexture(renderer, texture, &src, &position);
    }
};

class Crab: public Invader
{
public:
    Crab(float x, float y) : Invader(x, y, 11, 8){}
    void render(SDL_Renderer *renderer, Sprite *sprite) override
    {
        SDL_FRect src = sprite->getCrabSprite(alt);
        SDL_RenderTexture(renderer, texture, &src, &position);
    }
};

class Octopus: public Invader
{
public:
    Octopus(float x, float y) : Invader(x, y, 12, 8){}
    void render(SDL_Renderer *renderer, Sprite *sprite) override
    {
        SDL_FRect src = sprite->getOctopusSprite(alt);
        SDL_RenderTexture(renderer, texture, &src, &position);
    }
};

class Ship: public GameObject
{
public:
    Ship(float x, float y) : GameObject(x, y, 13, 16){}
    void render(SDL_Renderer *renderer, Sprite *sprite) override
    {
        SDL_FRect src = sprite->getShipSprite();
        SDL_RenderTexture(renderer, texture, &src, &position);
    }
};

class Game
{
public:
    void createInvaders()
    {
        Invader *invader;
        float gap = 5;
        int row = 0;
        for (int col = 0; col < 11; col++)
        {
            row = 0;
            invader = new Squid(PADDING + (12 + gap) * col, PADDING + (8 + gap) * row);
            invaders.push_back(invader);
            row++;
            invader = new Squid(PADDING + (12 + gap) * col, PADDING + (8 + gap) * row);
            invader->toggleSprite();
            invaders.push_back(invader);
            row++;
            invader = new Crab(PADDING + (12 + gap) * col, PADDING + (8 + gap) * row);
            invaders.push_back(invader);
            row++;
            invader = new Crab(PADDING + (12 + gap) * col, PADDING + (8 + gap) * row);
            invader->toggleSprite();
            invaders.push_back(invader);
            row++;
            invader = new Octopus(PADDING + (12 + gap) * col, PADDING + (8 + gap) * row);
            invaders.push_back(invader);
        }
    }
    void render(SDL_Renderer *renderer, Sprite *sprite)
    {
        bool transition = false;
        int current_time = SDL_GetTicks();
        if (current_time > last_transition + transition_speed)
        {
            last_transition = current_time;
            transition = true;
        }
        for (int i = 0; i < invaders.size(); i++)
        {
            if (transition)
            {
                invaders.at(i)->toggleSprite();
            }
            invaders.at(i)->render(renderer, sprite);
        }
    }
    private:
    vector<Invader*> invaders;
    int transition_speed = 700;
    int last_transition = 0;
};

static Game _game = Game();
static Sprite _sprite = Sprite();

static Game *game = &_game;
static Sprite *sprite = &_sprite;

/* This function runs once at startup. */
SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[])
{
    SDL_SetAppMetadata("Space Invaders", "1.0", "com.challenges.space-invaders");

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Couldn't initialize SDL: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    if (!SDL_CreateWindowAndRenderer("Space Invaders", 800, 600, 0, &window, &renderer)) {
        SDL_Log("Couldn't create window/renderer: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }
    SDL_SetRenderLogicalPresentation(renderer, SCREEN_W, SCREEN_H, SDL_LOGICAL_PRESENTATION_LETTERBOX);


	// Create texture from sprites
	texture = IMG_LoadTexture(renderer, sprite_filename);
	if (!texture)
	{
		SDL_Log("Couldn't create texture: %s", SDL_GetError());
		return SDL_APP_FAILURE;
	}

    game->createInvaders();

    return SDL_APP_CONTINUE;  /* carry on with the program! */
}

/* This function runs when a new event (mouse input, keypresses, etc) occurs. */
SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event)
{
    if (event->type == SDL_EVENT_QUIT) {
        return SDL_APP_SUCCESS;  /* end the program, reporting success to the OS. */
    }
    return SDL_APP_CONTINUE;  /* carry on with the program! */
}

/* This function runs once per frame, and is the heart of the program. */
SDL_AppResult SDL_AppIterate(void *appstate)
{
    SDL_SetRenderDrawColorFloat(renderer, 0, 0, 0, SDL_ALPHA_OPAQUE_FLOAT);
    SDL_RenderClear(renderer);

	SDL_FRect src;
	SDL_FRect dst;

    // Squid
    // src = { 25*8, 0, 8*8, 8*8};
    // dst = { 0, 0, 8, 8};
    //
    // for (int y = 0; y < 2; y++)
    // {
    //     for (int x = 0; x < 11; x++)
    //     {
    //         dst.x = 5 + 2 + (7 + dst.w) * x;
    //         dst.y = 5 + (5 + dst.h) * y;
    //         SDL_RenderTexture(renderer, texture, &src, &dst);
    //     }
    // }
    //
    // // Crab
    // src = { 0, 0, 11*8, 8*8};
    // dst = { 0, 0, 11, 8};
    //
    // for (int y = 2; y < 4; y++)
    // {
    //     for (int x = 0; x < 11; x++)
    //     {
    //         dst.x = 5 + 0.5 + (4 + dst.w) * x;
    //         dst.y = 5 + (5 + dst.h) * y;
    //         SDL_RenderTexture(renderer, texture, &src, &dst);
    //     }
    // }
    //
    // // Octopus
    // src = { 12*8, 0, 12*8, 8*8};
    // dst = { 0, 0, 12, 8};
    //
    // for (int y = 4; y < 5; y++)
    // {
    //     for (int x = 0; x < 11; x++)
    //     {
    //         dst.x = 5 + (3 + dst.w) * x;
    //         dst.y = 5 + (5 + dst.h) * y;
    //         SDL_RenderTexture(renderer, texture, &src, &dst);
    //     }
    // }

    game->render(renderer, sprite);

    // Ship
    src = { 51*8, 0, 13*8, 16*8};
    dst = { SCREEN_W / 2 - 6.5f, SCREEN_H - 16 - 5, 13, 16};
    SDL_RenderTexture(renderer, texture, &src, &dst);

    SDL_RenderPresent(renderer);
    return SDL_APP_CONTINUE;
}

/* This function runs once at shutdown. */
void SDL_AppQuit(void *appstate, SDL_AppResult result)
{
    /* SDL will clean up the window/renderer for us. */
}

