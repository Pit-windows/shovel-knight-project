// ----------------------------------------------------------------
// From "Algorithms and Game Programming" in C++ by Alessandro Bria
// Copyright (C) 2024 Alessandro Bria (a.bria@unicas.it). 
// All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "Trigger.h"
#include "PlatformerGameScene.h"

using namespace agp;

Trigger::Trigger(Scene* scene, const RotatedRectF& rect, CollidableObject* watched, std::function<void()> task, bool vertical) :
	CollidableObject(scene, rect, nullptr)
{
	_vertical = vertical;
	_vertical? _collider.adjust(0, 0, 0, -0.9f): _collider.adjust(0, 0, -0.9f, 0);
	_task = task;
	_watched = watched;
	_compenetrable = true;
}

// extends logic collision (+trigger behavior)
bool Trigger::collision(CollidableObject* with, bool begin, Direction fromDir)
{
	if (with == _watched && begin && name().find("Trigger")!=std::string::npos)
	{

		dynamic_cast<PlatformerGameScene*>(_scene)->transition(inverse(fromDir));
		return true;
	}
	else
		return false;
}