// ----------------------------------------------------------------
// From "Algorithms and Game Programming" in C++ by Alessandro Bria
// Copyright (C) 2024 Alessandro Bria (a.bria@unicas.it). 
// All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once

#include "DynamicObject.h"
#include "shovel.h"
#include "Stair.h"
#include <map>
#include <string>

namespace agp
{
	class Knight;
	class Shovel;
	class Stair;
	class StairTop;
}


class agp::Knight : public DynamicObject
{
private:

	bool _spawning;
	bool _searching;
	bool _raise;
	bool _walking;
	bool _jumping;
	bool _invincible;
	bool _dying;
	bool _dead;
	bool _attacking;
	bool _climbing;
	bool _midairAttacking;
	bool _hurt;
	Shovel* _shovel;

	Stair* _stair; // Stair su cui è attualmente il player ( segue climbing )

	bool _climbingExit;
	bool _climbReset; // uscita dal climbing saltando
	SDL_RendererFlip _attackFlip; // Flip “congelato” all’inizio dell’attacco

public:
	double _xLastNonZeroVel;
	double _yLastNonZeroVel;

	std::map<std::string, Sprite*> _sprites;

public:

	Knight(Scene* scene, const PointF& pos);
	Shovel* shovel() const { return _shovel; }
	// getters/setters
	bool isInvincible() { return _invincible; }
	bool disableInvincibility() { return _invincible=false; }

	//le uso per gestire l attacco 
	bool isJumping() { return _jumping; }
	bool isSpawning() { return _spawning; }
	//flag controllo del knight
	bool isMidAirAttacking() { return _midairAttacking; } 
	bool isSearching() { return _searching; }
	bool isAttacking() { return _attacking; }
	bool isMidAir() { return midair(); }
	//prendo la direzione del knight per fissare il collider dello shovel
	SDL_RendererFlip getAttackFlip() const { return _attackFlip; }
	// extends game logic (+mario logic)
	virtual void update(float dt) override;

	// player actions
	virtual void move(Direction dir) override;
	virtual void jump(bool on);
	virtual void run(bool on);
	virtual void attack(bool on);
	virtual void midairAttack(bool on);


	virtual void climb(Direction dir);

	virtual void midairImpulse();
	virtual bool wantsToClimb() { return _climbing; } // gestisce transizione allo stato climbing mentre si Ã¨ su una scala (impatta il oneway top)

	Stair* getStair() { return _stair; } // getter per le Stair 

	bool raycast(); // helper che cerca eventuali Stair 

	virtual void transition(Direction dir, float transitionTime, bool on=false); // gestisce il movimento del player durante la transizione della camera

	// scripted actions
	virtual void die();
	virtual void hurt();
	virtual void invincible();
	virtual void blink();
	virtual void spawn();
	virtual void search();
	//HACK dell invincibilità
	virtual void invincible_prof();
	virtual void invincible_prof_off();

	virtual std::string name() override { return strprintf("Knight[%d]", _id); }
};
