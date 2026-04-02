// ----------------------------------------------------------------
// From "Algorithms and Game Programming" in C++ by Alessandro Bria
// Copyright (C) 2024 Alessandro Bria (a.bria@unicas.it). 
// All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "Enemy.h"
#include"shovel.h"
#include <map>
#include <string>

namespace agp
{
	class Beeto;
}

class agp::Beeto :  public Enemy
{
protected:

	float _temp;
	RectF _blockUnder;
	std::map<std::string, Sprite*> _sprites;
	bool _walking;
	bool _standing;
	bool _dying;
	bool _dead;
	bool _deadFromMidair;
	Knight* _player;

	double _xLastNonZeroVel;

public:
	Beeto(Scene* scene, const PointF& pos);

	virtual void update(float dt) override;

	virtual bool collision(CollidableObject* with, bool begin, Direction fromDir) override;

	virtual bool collidableWith(CollidableObject* obj) override;

	Shovel* _shovel;

	void dying();

	virtual std::string name() override { return strprintf("Beeto[%d]", _id); }
};