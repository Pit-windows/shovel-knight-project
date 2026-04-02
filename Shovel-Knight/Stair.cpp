// ----------------------------------------------------------------
// From "Algorithms and Game Programming" in C++ by Alessandro Bria
// Copyright (C) 2024 Alessandro Bria (a.bria@unicas.it). 
// All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "Stair.h"
#include "Knight.h"
#include "GameScene.h"

using namespace agp;

Stair::Stair(Scene* scene, const RotatedRectF& rect, CollidableObject* watched) :
	Trigger(scene, rect, dynamic_cast<GameScene*>(scene)->player()->to<CollidableObject*>(), [](){})
{
	_collider.adjust(0, 0, 0.9f, 0);
	_compenetrable = true;
	_top = new StairTop(this);
	_playerOnStair = nullptr;
}

void Stair::update(float dt)
{
	if (dynamic_cast<Knight*>(_watched)->getStair() == this)  // Controllo la scala sulla quale è il player
		_top->setCompenetrable(true);
	else if (_top->compenetrable())
		_top->setCompenetrable(false);
}

