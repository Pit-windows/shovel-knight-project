// ----------------------------------------------------------------
// From "Algorithms and Game Programming" in C++ by Alessandro Bria
// Copyright (C) 2024 Alessandro Bria (a.bria@unicas.it). 
// All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "PlatformerGameScene.h"
#include "View.h"
#include "Knight.h"
#include "Menu.h"
#include "Game.h"
#include "timeUtils.h"
#include "HUD.h"
#include "PlatformerGame.h"
#include "geometryUtils.h"

using namespace agp;

PlatformerGameScene::PlatformerGameScene(const RectF& rect, const Point& pixelUnitSize, float dt)
	: GameScene(rect, pixelUnitSize, dt)
{
	// NES aspect ratio (16 x 15)
	_view->setRect(RectF(0, 39, 25, 14));
	transitionTime = 1.0f;
	transitionTimeElapsed = 0;
	_cameraState = cameraState::IDLE;
	facDir = Direction::NONE;
}

void PlatformerGameScene::updateControls(float timeToSimulate)
{
	if (_cameraManual)
		return;

	Knight* player = dynamic_cast<Knight*>(_player);
	const Uint8* keyboard = SDL_GetKeyboardState(0);

	if (_cameraState == cameraState::TRANSITION)
		player->transition(facDir, transitionTime, true);
	
	else
	{
		player->transition(facDir, transitionTime, false);

		// CLimb Controls
		if (keyboard[SDL_SCANCODE_W] && !keyboard[SDL_SCANCODE_S])
			player->climb(Direction::UP);

		else if (keyboard[SDL_SCANCODE_S] && !keyboard[SDL_SCANCODE_W])
			player->climb(Direction::DOWN);
		else
			player->climb(Direction::NONE);

		// Move Controls
		if (keyboard[SDL_SCANCODE_D] && !keyboard[SDL_SCANCODE_A])
			player->move(Direction::RIGHT);
		else if (keyboard[SDL_SCANCODE_A] && !keyboard[SDL_SCANCODE_D])
			player->move(Direction::LEFT);
		else if (keyboard[SDL_SCANCODE_A] && keyboard[SDL_SCANCODE_D])
			player->move(Direction::NONE);
		else
			player->move(Direction::NONE);


		//CONTROLLI MIDAIR
		if ((player->midair() || player->isJumping()) && keyboard[SDL_SCANCODE_S])
		{
			player->midairAttack(true);
		}
		else if (!player->midair())
		{
			player->midairAttack(false);
		}

		player->run(keyboard[SDL_SCANCODE_Z]);
		player->jump(keyboard[SDL_SCANCODE_SPACE]);
	}
}

void PlatformerGameScene::updateCamera(float timeToSimulate)
{
	if (_cameraManual)
	{
		GameScene::updateCamera(timeToSimulate);
		return;
	}

	Knight* player = dynamic_cast<Knight*>(_player);

	if (player->isSpawning())
	{
		//set delle coordiante della cam 
		_view->setX(17.0f);
		_view->setY(39.0f); 
		return;
	}

	if (_cameraState == cameraState::TRANSITION)
	{
		_view->move(transitionStep * timeToSimulate);

		transitionTimeElapsed += timeToSimulate;

		if (transitionTimeElapsed >= transitionTime)
		{
			_view->move((transitionOffset - (transitionStep * transitionTimeElapsed)) * timeToSimulate);
			_view->setPos(round(_view->rect().pos));
			facDir = Direction::NONE;
			_cameraState = cameraState::IDLE;
		}
	}

	if (_cameraState == cameraState::IDLE && _view->rect().pos.x < 101)
	{
		_view->setX(player->rect().pos.x - 11);
		if (_view->rect().pos.x<1)
			_view->setX(1);
		else if ((_view->rect().pos.x + _view->rect().size.x) > 101)
			_view->setX(101 - _view->rect().size.x);
	}
	else if (_cameraState == cameraState::IDLE && _view->rect().pos.x >= 201 && _view->rect().pos.x < 251 && _view->rect().pos.y == 65)
	{
		_view->setX(player->rect().pos.x - 11);
		if (_view->rect().pos.x < 201)
			_view->setX(201);
		else if ((_view->rect().pos.x + _view->rect().size.x) > 251)
			_view->setX(251 - _view->rect().size.x);
	}
	else if (_cameraState == cameraState::IDLE && _view->rect().pos.x >= 320 && _view->rect().pos.x < 351 && _view->rect().pos.y == 0)
	{
		_view->setX(player->rect().pos.x - 11);
		if (_view->rect().pos.x < 320)
			_view->setX(320);
		else if ((_view->rect().pos.x + _view->rect().size.x) > 351)
			_view->setX(351 - _view->rect().size.x);
	}
}

void PlatformerGameScene::event(SDL_Event& evt)
{
	GameScene::event(evt);
	const Uint8* keyboard = SDL_GetKeyboardState(0);

	Knight* player = dynamic_cast<Knight*>(_player);

	if (evt.type == SDL_KEYDOWN && (evt.key.keysym.scancode == SDL_SCANCODE_RETURN || evt.key.keysym.scancode == SDL_SCANCODE_ESCAPE))
		Game::instance()->pushScene(Menu::pauseMenu());
	

	 if (evt.type == SDL_KEYDOWN && evt.key.keysym.scancode == SDL_SCANCODE_L && evt.key.repeat == 0)
	 {
		 player->attack(true);
	 }
	 if (evt.type == SDL_KEYDOWN && evt.key.keysym.scancode == SDL_SCANCODE_O && evt.key.repeat == 0)
	 {
		 player->invincible_prof();
	 }
	 if (evt.type == SDL_KEYDOWN && evt.key.keysym.scancode == SDL_SCANCODE_P && evt.key.repeat == 0)
	 {
		 player->invincible_prof_off();
	 }
}

void PlatformerGameScene::transition(Direction dir)
{
	_cameraState = cameraState::TRANSITION;
	facDir = dir;
	transitionTimeElapsed = 0.0f;
	transitionOffset = _view->rect().size* dir2vec(dir);
	if (dir != Direction::RIGHT && dir != Direction::LEFT) // transition verticale corretta di 1 blocco
		transitionOffset -= dir2vec(dir);
	transitionStep = transitionOffset / transitionTime;
}