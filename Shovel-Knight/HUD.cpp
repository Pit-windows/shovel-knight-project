// ----------------------------------------------------------------
// From "Algorithms and Game Programming" in C++ by Alessandro Bria
// Copyright (C) 2024 Alessandro Bria (a.bria@unicas.it). 
// All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "HUD.h"
#include "SpriteFactory.h"
#include "View.h"
#include "Game.h"
#include "GameScene.h"
#include "Knight.h"

using namespace agp;

HUD::HUD()
	: UIScene(RectF(0, 0, 25, 14), { 16, 16 })
{
	_active = false;
	_gold = 0;
	_item = 30;
	time = 0;
	_drake = nullptr;

	new RenderableObject(this, RectF(3.0f / 16.0f, 0, 25, 1.125f), SpriteFactory::instance()->get("hud_background"), 1);
	new RenderableObject(this, RectF(10.0f / 16.0f, 1.0f / 16.0f, 24.0f, 0.5f), SpriteFactory::instance()->get("hud_objects"), 2);
	new RenderableObject(this, RectF(0, 0, 25, 1.125f), { 0,0,0,255 });
	new RenderableObject(this, RectF(0, 0, 2.0f / 16.0f, 14), { 0,0,0,255 });
	new RenderableObject(this, RectF(25 - 2.0f / 16.0f, 0, 2.0f / 16.0f, 14), { 0,0,0,255 });
	gold = new RenderableObject(this, RectF(15.0f / 16.0f, 1 - 6.0f / 16.0f, 1, 1), SpriteFactory::instance()->getText(std::to_string(_gold), { 0.45f,0.45f }), 1);
	item = new RenderableObject(this, RectF(6 - 3.0f / 16.0f, 1 - 6.0f / 16.0f, 1, 1), SpriteFactory::instance()->getText(std::to_string(_item), { 0.45f,0.45f }, 0, ' ', true, 56, 192, 252), 1);
	for (int i = 0;i < 4;i++)
	{
		health[i] = new RenderableObject(this, RectF(10 - 3.0f / 16.0f + i * 9.0f / 16.0f, 1 - 7.0f / 16.0f, 0.5f, 0.5f), SpriteFactory::instance()->get("health_full"), 1);
		_health[i] = 2;
	}

	for (int i = 0;i < 6;i++)
	{
		boss[i] = new RenderableObject(this, RectF(25 - 13.0f / 16.0f - i * 9.0f / 16.0f, 1 - 7.0f / 16.0f, 0.5f, 0.5f), SpriteFactory::instance()->get("boss_empty"), 1);
		_boss[i] = 0;
	}

	_view = new View(this, _rect);
	_view->setFixedAspectRatio(Game::instance()->aspectRatio());
	_view->setRect(RectF(0, 0, 25, 14));
}

// extends update logic (+time management)
void HUD::update(float timeToSimulate)
{
	UIScene::update(timeToSimulate);
}

void HUD::addGold(int amount)
{
	_gold += amount;
	gold->setSprite(SpriteFactory::instance()->getText(std::to_string(_gold), { 0.45f,0.45f }));
}

void HUD::addItem(int amount)
{
	_item += amount;
	item->setSprite(SpriteFactory::instance()->getText(std::to_string(_item), { 0.45f,0.45f }, 0, ' ', true, 56, 192, 252));
}

void HUD::healthDamage()
{
	int i = 3;
	while (i >= 0)
	{
		if (_health[i] != 0)
		{
			_health[i]--;
			if (_health[i] == 1)
				health[i]->setSprite(SpriteFactory::instance()->get("health_half"));
			if (_health[i] == 0)
				health[i]->setSprite(SpriteFactory::instance()->get("health_empty"));
			break;
		}
		i--;
	}

	if (!_health[0])
		dynamic_cast<Knight*>(dynamic_cast<GameScene*>(Game::instance()->scene())->player())->die(); // soluzione fatta in casa
}

void HUD::healthGain(int amount)
{
	int i = 0;
	int lifes = amount;
	while (i <4)
	{
		if (_health[i] < 2)
		{
			int temp = 2 - _health[i];
			if (lifes < temp)
			{
				_health[i] += lifes;
				lifes = 0;
			}
			else
			{
				_health[i] += temp;
				lifes -= temp;
			}

			if (_health[i] == 1)
				health[i]->setSprite(SpriteFactory::instance()->get("health_half"));
			if (_health[i] == 2)
				health[i]->setSprite(SpriteFactory::instance()->get("health_full"));
		}

		if (!lifes)
			break;
		i++;
	}
}

void HUD::bossDamage()
{
    if (!_drake)
        return;

    for (int i = 5; i >= 0; i--) {
        if (_boss[i] != 0) {
            _boss[i]--;

            if (_boss[i] == 1)
                boss[i]->setSprite(SpriteFactory::instance()->get("boss_half"));
            else if (_boss[i] == 0)
                boss[i]->setSprite(SpriteFactory::instance()->get("boss_empty"));
            break;
        }
    }

    if (_boss[0] == 0) {
        _drake->die();
        _drake = nullptr;
    }
}

void HUD::setBossFull(Dozedrake* drake)
{
    _drake = drake;
    for (int i = 0; i < 6; i++) {
        _boss[i] = 2;
        if (!boss[i]) {
            boss[i] = new RenderableObject(this, RectF(25 - 13.0f / 16.0f - i * 9.0f / 16.0f, 1 - 7.0f / 16.0f, 0.5f, 0.5f), SpriteFactory::instance()->get("boss_full"), 1);
        } else {
            boss[i]->setSprite(SpriteFactory::instance()->get("boss_full"));
        }
    }
}
void HUD::setBossZero(Dozedrake* drake)
{
    _drake = drake;
    for (int i = 0; i < 6; i++) {
        _boss[i] = 2;
        if (!boss[i]) {
            boss[i] = new RenderableObject(this, RectF(25 - 13.0f / 16.0f - i * 9.0f / 16.0f, 1 - 7.0f / 16.0f, 0.5f, 0.5f), SpriteFactory::instance()->get("boss_empty"), 1);
        } else {
            boss[i]->setSprite(SpriteFactory::instance()->get("boss_empty"));
        }
    }
}
