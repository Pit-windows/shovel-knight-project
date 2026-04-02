// ----------------------------------------------------------------
// From "Algorithms and Game Programming" in C++ by Alessandro Bria
// Copyright (C) 2024 Alessandro Bria (a.bria@unicas.it). 
// All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include "StaticObject.h"
#include "Stair.h"

namespace agp
{
	class StairTop;
	class Stair;
}


// StairTop Class
// Necessaria solo per il raycasting - Fornisce la condizione di player on top stair per l'entrata in climbing

class agp::StairTop : public StaticObject
{
	public:

	Stair* _stairParent;

	StairTop(Stair* stair);
	virtual ~StairTop() {}

	// extends game logic (-physics, -collisions)
	virtual void update(float dt) override { RenderableObject::update(dt); }

	void setCompenetrable(bool on) { _compenetrable = on; } // segue lo stato della Stair (se il player è sulla scala sarà compenetrable)

	virtual std::string name() override {
		return strprintf("StairTop[%d]", _id);
	}
};