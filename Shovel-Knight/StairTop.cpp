// ----------------------------------------------------------------
// From "Algorithms and Game Programming" in C++ by Alessandro Bria
// Copyright (C) 2024 Alessandro Bria (a.bria@unicas.it). 
// All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "StairTop.h"
#include "Scene.h"

using namespace agp;

StairTop::StairTop(Stair* stair) :
	StaticObject(stair->scene(), RectF(stair->rect().pos.x, stair->rect().pos.y, 1, 0.1f), nullptr, 0)
{
	_stairParent = stair;
	_compenetrable = false;
}

