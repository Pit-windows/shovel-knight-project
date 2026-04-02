// ----------------------------------------------------------------
// From "Algorithms and Game Programming" in C++ by Alessandro Bria
// Copyright (C) 2024 Alessandro Bria (a.bria@unicas.it). 
// All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include <functional>
#include "Trigger.h"
#include "Knight.h"
#include "StairTop.h"

namespace agp
{
	class Stair;
	class StairTop;
	class Knight;
}


// Stair class
// Fornisce la condizione di player on bottom stair ( si intende sotto lo StairTop ) per l'entrata in climbing - Gestisce la solidità del top

class agp::Stair : public Trigger
{
private:

	Knight* _playerOnStair;
	StairTop* _top;

public:

	Stair(Scene* scene, const RotatedRectF& rect, CollidableObject* watched);

	// extends game logic (-physics, -collisions)
	virtual void update(float dt) override;

	virtual std::string name() override {
		return strprintf("Stair[%d]", _id);
	}
};