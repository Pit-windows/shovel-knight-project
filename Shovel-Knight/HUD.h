// ----------------------------------------------------------------
// From "Algorithms and Game Programming" in C++ by Alessandro Bria
// Copyright (C) 2024 Alessandro Bria (a.bria@unicas.it). 
// All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include "UIScene.h"
#include "Dozedrake.h"
#include "RenderableObject.h"

namespace agp
{
	class HUD;
}

// HUD
// - implements (as an example) the Super Mario Bros's HUD
class agp::HUD : public UIScene
{
	protected:

		// raw data
		int _gold;
		int _item;
		float time;
		int _health[4];
		int _boss[6];
		Dozedrake* _drake;

		// rendering
		RenderableObject* gold;
		RenderableObject* item;
		RenderableObject* health[4];
		RenderableObject* boss[6];

	public:

		HUD();
		virtual ~HUD() {};

		// getters/setters (to be completed)
		void addGold(int amount);
		void addItem(int amount);
		void healthDamage();
		void healthGain(int amount);
		void bossDamage();
		void setBossFull(Dozedrake* drake);
        void setBossZero(Dozedrake* drake);

		// extends update logic (+time management)
		virtual void update(float timeToSimulate) override;
};
