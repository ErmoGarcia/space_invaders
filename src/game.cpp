#include "game.h"
#include "SDL3/SDL_timer.h"
#include "animations.h"
#include "entities.h"

void Game::createInvaders() {
	Invader *invader;
	float gap = 5;
	int row = 0;
	for (int col = 0; col < 11; col++) {
		row = 0;
		invader = new Squid(padding + (12 + gap) * col, padding + (8 + gap) * row);
		invaders.push_back(invader);
		row++;
		invader = new Squid(padding + (12 + gap) * col, padding + (8 + gap) * row);
		invader->toggleSprite();
		invaders.push_back(invader);
		row++;
		invader = new Crab(padding + (12 + gap) * col, padding + (8 + gap) * row);
		invaders.push_back(invader);
		row++;
		invader = new Crab(padding + (12 + gap) * col, padding + (8 + gap) * row);
		invader->toggleSprite();
		invaders.push_back(invader);
		row++;
		invader =
			new Octopus(padding + (12 + gap) * col, padding + (8 + gap) * row);
		invaders.push_back(invader);
	}
}

void Game::createShip() {
	ship = new Ship(200.0f / 2 - 6.5f, 150 - 16 - 5); 
}

void Game::process_action(Action action)
{
	switch (action) {
		case ACTION_SHOOT:
			ship->shoot(&bullets);
	}
}

void Game::move()
{
	ship->move();
	for (int i = 0; i < bullets.size(); i++)
	{
		bullets.at(i)->move();
		if (bullets.at(i)->is_out())
		{
			bullets.erase(bullets.begin() + i);
		}
	}
}

void Game::collisions()
{
	SDL_FRect b_pos, i_pos;
	for (int b = 0; b < bullets.size(); b++)
	{
		for (int i = 0; i < invaders.size(); i++)
		{
			b_pos = bullets.at(b)->get_position();
			i_pos = invaders.at(i)->get_position();
			if (b_pos.x >= i_pos.x && b_pos.x <= i_pos.x + i_pos.w && b_pos.y >= i_pos.y && b_pos.y <= i_pos.y + i_pos.h)
			{
				animations.push_back(new Explosion(i_pos.x, i_pos.y));
				bullets.erase(bullets.begin() + b);
				invaders.erase(invaders.begin() + i);
				break;
			}
		}
	}
}

void Game::animate()
{
	for (int i = 0; i < animations.size(); i++)
	{
		animations.at(i)->animate();
		if (animations.at(i)->is_finished())
		{
			animations.erase(animations.begin() + i);
		}
	}
}

void Game::render(Canvas *canvas) {
	SDL_SetRenderDrawColorFloat(canvas->get_renderer(), 0, 0, 0,
			     SDL_ALPHA_OPAQUE_FLOAT);
	SDL_RenderClear(canvas->get_renderer());

	bool transition = false;
	int current_time = SDL_GetTicks();
	if (current_time > last_transition + transition_speed) {
		last_transition = current_time;
		transition = true;
	}
	for (int i = 0; i < invaders.size(); i++) {
		if (transition) {
			invaders.at(i)->toggleSprite();
		}
		invaders.at(i)->render(canvas);
	}
	for (int i = 0; i < bullets.size(); i++)
	{
		bullets.at(i)->render(canvas);
	}
	for (int i = 0; i < animations.size(); i++)
	{
		animations.at(i)->render(canvas);
	}
	ship->render(canvas);
	SDL_RenderPresent(canvas->get_renderer());
}
