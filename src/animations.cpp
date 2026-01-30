#include "animations.h"
#include "SDL3/SDL_timer.h"

Animation::Animation(float x, float y, float w, float h)
{
	position.x = x;
	position.y = y;
	position.w = w;
	position.h = h;
}
void Animation::animate(){}
void Animation::render(Canvas *canvas){}
bool Animation::is_finished()
{
	return finished;
}

Explosion::Explosion(float x, float y): Animation(x, y, 9, 9){}
void Explosion::animate()
{
	int tick = SDL_GetTicks();
	int elapsed = tick - last_tick;
	if (elapsed > frame_duration)
	{
		frame++;
		last_tick = tick;
	}
	if (frame >= max_frames)
	{
		finished = true;
	}
}
void Explosion::render(Canvas *canvas)
{
	if (finished)
	{
		return;
	}
    SDL_FRect src = canvas->get_sprite()->getExplosion(frame);
    SDL_RenderTexture(canvas->get_renderer(), canvas->get_texture(), &src, &position);
}
