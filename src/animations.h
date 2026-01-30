#ifndef ANIMATIONS_H
#define ANIMATIONS_H

#include "SDL3/SDL_rect.h"
#include "SDL3/SDL_timer.h"
#include "canvas.h"

class Animation
{
public:
	Animation(float x, float y, float w, float h);
	virtual void animate();
	virtual void render(Canvas *canvas);
	bool is_finished();
protected:
	SDL_FRect position;

	int last_tick = SDL_GetTicks();
	bool finished = false;
	int frame = 0;
	int frame_duration;
	int max_frames;
};

class Explosion: public Animation
{
public:
	Explosion(float x, float y);
	void animate() override;
	void render(Canvas *canvas) override;
private:
	int frame_duration = 200;
	int frame = 0;
	int max_frames = 5;
	bool finished = false;
};

#endif // ANIMATIONS_H
