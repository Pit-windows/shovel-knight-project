// ----------------------------------------------------------------
// From "Algorithms and Game Programming" in C++ by Alessandro Bria
// Copyright (C) 2024 Alessandro Bria (a.bria@unicas.it). 
// All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "Gems.h"
#include "LevelLoader.h"
#include"BreakableObject.h"
#include "SpriteFactory.h"
#include "RenderableObject.h"
#include "StaticObject.h"
#include "DynamicObject.h"
#include "Enemy.h"
#include "Beeto.h"
#include "PlatformerGameScene.h"
#include "Knight.h"
#include "HammerBrother.h"
#include "Lift.h"
#include "Stair.h"
#include "Trigger.h"
#include <iostream>
#include <fstream>
#include "json.hpp"
#include "mathUtils.h"
#include "OverlayScene.h"
#include "Bubble.h"
#include "Dozedrake.h"



using namespace agp;

LevelLoader::LevelLoader()
{
	// e.g. load level data from disk
}

void LevelLoader::loadJson(
	PlatformerGameScene* world,
	const std::string& jsonPath,
	Knight* player)
{
	std::ifstream f(jsonPath);
	if (!f.is_open())
		return;

	nlohmann::json jRoot = nlohmann::json::parse(f);
	std::vector <std::string> _categories = jRoot["categories"].get<std::vector<std::string>>(); //Categorie
	std::vector<nlohmann::json> jsonObjects = jRoot["objects"].get<std::vector<nlohmann::json>>(); //Oggetti

	// cicliamo attraverso gli oggetti del JSON
	for (auto& jObj : jsonObjects)
	{
		int category = jObj["category"];
		std::string name = jObj["name"];

		if (jObj.contains("rect") || jObj.contains("rotRect"))
		{
			RotatedRectF rrect;

			if (jObj.contains("rect"))
			{
				RectF rect;
				rect.pos.x = jObj["rect"]["x"];
				rect.pos.y = jObj["rect"]["y"];
				rect.size.x = jObj["rect"]["width"];
				rect.size.y = jObj["rect"]["height"];
				rect.yUp = jObj["rect"]["yUp"];
				rrect = rect;
			}
			else
			{
				rrect.center.x = jObj["rotRect"]["cx"];
				rrect.center.y = jObj["rotRect"]["cy"];
				rrect.size.x = jObj["rotRect"]["width"];
				rrect.size.y = jObj["rotRect"]["height"];
				rrect.angle = deg2rad(float(jObj["rotRect"]["angle"]));
				rrect.yUp = jObj["rotRect"]["yUp"];
			}

			if (_categories[category] == "Terrain")
				new StaticObject(world, rrect, nullptr, 1);
			else if (_categories[category] == "Ground")
				new BreakableGround(world, rrect, nullptr, 1);
			else if (_categories[category] == "CheckPoint")
				new CheckPoint(world, rrect, 1);
			else if (_categories[category] == "Breakable")
				new BreakableObject(world, rrect, nullptr, 1);
			else if (_categories[category] == "BigBlock")
				new BreakableBigBlock(world, rrect, nullptr, 1);
			else if (_categories[category] == "Orizzontal Trigger")
				new Trigger(world, rrect, player, []() {}, false);
			else if (_categories[category] == "Vertical Trigger")
				new Trigger(world, rrect, player, []() {}, true);
			else if (_categories[category] == "Stair")
				new Stair(world, rrect, nullptr);
			else if (_categories[category] == "Platter")
				new Platter(world, rrect, nullptr, 1);
			else if (_categories[category] == "Orizzontal Lift")
				new Lift(world, rrect, nullptr, false, 3.5f);
			else if (_categories[category] == "Vertical Lift")
				new Lift(world, rrect, nullptr, true, 2.5f);
			else if (_categories[category] == "LiftV2")
				new Lift(world, rrect, nullptr, true, 6.5f);
			else if (_categories[category] == "Beeto")
				new Beeto(world, PointF(rrect.toRect().pos.x, rrect.toRect().pos.y));
			else if (_categories[category] == "Dozedrake")
				new Dozedrake(world, PointF(rrect.toRect().pos.x, rrect.toRect().pos.y));
			else if (_categories[category] == "Gem_1")
				new Gem(world, PointF(rrect.toRect().pos.x, rrect.toRect().pos.y), 0, 0.f, GemSpawnStyle::StaticGems);
			else if (_categories[category] == "Gem_2")
				new Gem(world, PointF(rrect.toRect().pos.x, rrect.toRect().pos.y), 1, 0.f, GemSpawnStyle::StaticGems);
			else if (_categories[category] == "Gem_3")
				new Gem(world, PointF(rrect.toRect().pos.x, rrect.toRect().pos.y), 2, 0.f, GemSpawnStyle::StaticGems);
			else if (_categories[category] == "Gem_4")
				new Gem(world, PointF(rrect.toRect().pos.x, rrect.toRect().pos.y), 3, 0.f, GemSpawnStyle::StaticGems);
			else if (_categories[category] == "Gem_5")
				new Gem(world, PointF(rrect.toRect().pos.x, rrect.toRect().pos.y), 4, 0.f, GemSpawnStyle::StaticGems);
			else if (_categories[category] == "Chest")
				new Chest(world, rrect, nullptr, 1);
			else if (_categories[category] == "Bubble")
				new Bubble(world, rrect.toRect(), nullptr, BubbleType::Static);
			else if (_categories[category] == "Tips")
				new Tips(world, rrect, 1);
		}
		else if (jObj.contains("multiline"))
		{
			std::vector<nlohmann::json> jsonPoints = jObj["multiline"].get<std::vector<nlohmann::json>>();
			for (int i = 0; i < jsonPoints.size() - 1; i++)
			{
				float x1 = jsonPoints[i]["x"];
				float y1 = jsonPoints[i]["y"];
				float x2 = jsonPoints[i + 1]["x"];
				float y2 = jsonPoints[i + 1]["y"];
				LineF line(x1, y1, x2, y2);
				//new StaticObject(world, RotatedRectF(line, 0.1f, false), nullptr, 2);
			}
		}
	}

	f.close();
}

Scene* LevelLoader::load(const std::string& name)
{
	SpriteFactory* spriteLoader = SpriteFactory::instance();

	if (name == "overworld")
	{
		
		PlatformerGameScene* world = new PlatformerGameScene(RectF(0, 0, 427, 80), { 16,16 }, 1 / 100.0f);
		new RenderableObject(world, RectF(0, 0, 427, 80), spriteLoader->get("overworld"), -1);
		new RenderableObject(world, RectF(0, 0, 427, 80), spriteLoader->get("waterfall"), -2);

		Knight* player = new Knight(world, PointF(18, 49));
		RectF blockRect(176, 74, 2, 3);
		RotatedRectF rrect(blockRect);

		Sprite* blockSprite = spriteLoader->get("Block_3x2");
		BreakableBigBlock* block_flip = new BreakableBigBlock(world, rrect, blockSprite, 1);
		RectF ChestRect(324, 12, 2, 1);
		RotatedRectF rrect_1(ChestRect);

		Sprite* chestSprite = spriteLoader->get("chest_closed");
		Chest* chest_flip = new Chest(world, rrect_1, chestSprite, 1);
		block_flip->setFlip(SDL_FLIP_HORIZONTAL);
		chest_flip->setFlip(SDL_FLIP_HORIZONTAL);

		// Aggiungi il blocco al mondo
		world->newObject(block_flip);
		world->newObject(chest_flip);


		world->setPlayer(player);
		world->newObject(block_flip);
		player->spawn();

		// Caricamento oggetti dal file json generato dal level editor
		loadJson(world, std::string(SOURCE_DIR) + "EditorScene.json", player);

		world->addBackgroundScene(new OverlayScene(world, spriteLoader->get("sky_bg"), { 0,0 }, false, { 16,16 }, { 0,1 }));
		world->addBackgroundScene(new OverlayScene(world, spriteLoader->get("castle_bg"), { 0.2f, 1 }, true, { 32,32 }, { -15,-2 }));
		world->addBackgroundScene(new OverlayScene(world, spriteLoader->get("trees1_bg"), { 0.4f, 1 }, true, { 32,32 }, { 0,-2 }));
		world->addBackgroundScene(new OverlayScene(world, spriteLoader->get("trees2_bg"), { 0.6f, 1 }, true, { 32,32 }, { 0,-2 }));
		world->addBackgroundScene(new OverlayScene(world, spriteLoader->get("trees2_bg"), { 0.6f, 1 }, true, { 32,32 }, { 5,-2 }));

		return world;
	}
	else
	{
		std::cerr << "Unrecognized game scene name \"" << name << "\"\n";
		return nullptr;
	}
}
