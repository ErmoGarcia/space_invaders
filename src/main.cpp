#include "SDL3/SDL_error.h"
#include "SDL3/SDL_init.h"
#include "SDL3/SDL_log.h"
#include "SDL3/SDL_render.h"
#include "SDL3/SDL_video.h"
#include "SDL3_image/SDL_image.h"
#define SDL_MAIN_USE_CALLBACKS 1  /* use the callbacks instead of main() */
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

/* We will use this renderer to draw into this window every frame. */
static SDL_Window *window = NULL;
static SDL_Renderer *renderer = NULL;
static SDL_Texture *texture = NULL;

static const char *sprite_filename = "sprite.png";
static const float screen_w = 200;
static const float screen_h = 150;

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
    SDL_SetRenderLogicalPresentation(renderer, screen_w, screen_h, SDL_LOGICAL_PRESENTATION_LETTERBOX);


	// Create texture from sprites
	texture = IMG_LoadTexture(renderer, sprite_filename);
	if (!texture)
	{
		SDL_Log("Couldn't create texture: %s", SDL_GetError());
		return SDL_APP_FAILURE;
	}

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
    src = { 25*8, 0, 8*8, 8*8};
    dst = { 0, 0, 8, 8};

    for (int y = 0; y < 2; y++)
    {
        for (int x = 0; x < 11; x++)
        {
            dst.x = 5 + 2 + (7 + dst.w) * x;
            dst.y = 5 + (5 + dst.h) * y;
            SDL_RenderTexture(renderer, texture, &src, &dst);
        }
    }

    // Crab
    src = { 0, 0, 11*8, 8*8};
    dst = { 0, 0, 11, 8};

    for (int y = 2; y < 4; y++)
    {
        for (int x = 0; x < 11; x++)
        {
            dst.x = 5 + 0.5 + (4 + dst.w) * x;
            dst.y = 5 + (5 + dst.h) * y;
            SDL_RenderTexture(renderer, texture, &src, &dst);
        }
    }

    // Octopus
    src = { 12*8, 0, 12*8, 8*8};
    dst = { 0, 0, 12, 8};

    for (int y = 4; y < 5; y++)
    {
        for (int x = 0; x < 11; x++)
        {
            dst.x = 5 + (3 + dst.w) * x;
            dst.y = 5 + (5 + dst.h) * y;
            SDL_RenderTexture(renderer, texture, &src, &dst);
        }
    }

    // Ship
    src = { 51*8, 0, 13*8, 16*8};
    dst = { screen_w / 2 - 6.5f, screen_h - 16 - 5, 13, 16};
    SDL_RenderTexture(renderer, texture, &src, &dst);

    SDL_RenderPresent(renderer);
    return SDL_APP_CONTINUE;
}

/* This function runs once at shutdown. */
void SDL_AppQuit(void *appstate, SDL_AppResult result)
{
    /* SDL will clean up the window/renderer for us. */
}





