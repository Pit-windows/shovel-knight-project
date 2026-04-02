// ----------------------------------------------------------------
// From "Algorithms and Game Programming" in C++ by Alessandro Bria
// Copyright (C) 2024 Alessandro Bria (a.bria@unicas.it). 
// All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "SpriteFactory.h"
#include "SDL_image.h"
#include "graphicsUtils.h"
#include "sdlUtils.h"
#include "Window.h"
#include "AnimatedSprite.h"
#include "TiledSprite.h"
#include "FilledSprite.h"
#include "Game.h"
#include <iostream>

using namespace agp;

SpriteFactory::SpriteFactory()
{

	if (IMG_Init(IMG_INIT_PNG) == 0)
	{
		SDL_Log("Unable to initialize SDL_image: %s", SDL_GetError());
		return;
	}

	SDL_Renderer* renderer = Game::instance()->window()->renderer();
	_spriteSheets["sky_bg"] = loadTexture(renderer, std::string(SOURCE_DIR) + "sprites/sky_bg.png");
	_spriteSheets["castle_bg"] = loadTexture(renderer, std::string(SOURCE_DIR) + "sprites/castle_prova.png");
	_spriteSheets["trees1_bg"] = loadTexture(renderer, std::string(SOURCE_DIR) + "sprites/trees1_prova.png");
	_spriteSheets["trees2_bg"] = loadTexture(renderer, std::string(SOURCE_DIR) + "sprites/trees2_prova.png");
	_spriteSheets["mario"] = loadTextureAutoDetect(renderer, std::string(SOURCE_DIR) + "sprites/mario.png", _autoTiles["mario"], { 27, 89, 153 }, { 147, 187, 236 });
	_spriteSheets["enemies"] = loadTextureAutoDetect(renderer, std::string(SOURCE_DIR) + "sprites/enemies.png", _autoTiles["enemies"], { 27, 89, 153 }, { 147, 187, 236 }, 17);
	_spriteSheets["hud"] = loadTexture(renderer, std::string(SOURCE_DIR) + "sprites/hud.png", { 147, 187, 236 });
	_spriteSheets["tiles"] = loadTextureAutoDetect(renderer, std::string(SOURCE_DIR) + "sprites/stage_tiles.png", _autoTiles["tiles"], { 27, 89, 153 }, { 147, 187, 236 }, 5);
	_spriteSheets["overworld"] = loadTexture(renderer, std::string(SOURCE_DIR) + "sprites/overworld.png");
	//KNIGHT
	_spriteSheets["knight"] = loadTextureAutoDetect(renderer, std::string(SOURCE_DIR) + "sprites/knight.png", _autoTiles["knight"], { 0, 128, 128 }, { 0, 255, 0 }, 5, true, false, true);

	_spriteSheets["waterfall"] = loadTextureSequence(renderer, std::string(SOURCE_DIR) + "sprites/waterfall", _autoTilesFolder["waterfall"]);
	_spriteSheets["platform"] = loadTexture(renderer, std::string(SOURCE_DIR) + "sprites/platform.png", { 0, 255, 0 });

	//CHEST
	_spriteSheets["chest"] = loadTextureAutoDetect(renderer, std::string(SOURCE_DIR) + "sprites/chest_money.png", _autoTiles["chest"], { 0,128,128 }, { 0, 255, 0 });


	//BREAKABLE BLOCK
	_spriteSheets["block1"] = loadTexture(renderer, std::string(SOURCE_DIR) + "sprites/blocco.png");
	_spriteSheets["block"] = loadTextureAutoDetect(renderer, std::string(SOURCE_DIR) + "sprites/blocchi.png", _autoTiles["block"], { 0,128,128 }, { 0, 255, 0 });
	_spriteSheets["block_small_animated"] = loadTextureAutoDetect(renderer, std::string(SOURCE_DIR) + "sprites/block_small_animation.png", _autoTiles["block_small_animated"], { 0,128,128 }, { 0, 255, 0 });
	_spriteSheets["block_small"] = loadTexture(renderer, std::string(SOURCE_DIR) + "sprites/block_small.png");
	_spriteSheets["block_destroyed"] = loadTextureAutoDetect(renderer, std::string(SOURCE_DIR) + "sprites/animation.png", _autoTiles["block_destroyed"], { 0,128,128 }, { 0, 255, 0 });

	//PLATTER
	_spriteSheets["platter"] = loadTextureAutoDetect(renderer, std::string(SOURCE_DIR) + "sprites/platter.png", _autoTiles["platter"], { 0,128,128 }, { 0, 255, 0 });
	_spriteSheets["chicken"] = loadTextureAutoDetect(renderer, std::string(SOURCE_DIR) + "sprites/chicken.png", _autoTiles["chicken"], { 0,128,128 }, { 0, 255, 0 });
	//BUBBLE
	_spriteSheets["bubble"] = loadTextureAutoDetect(renderer, std::string(SOURCE_DIR) + "sprites/digPileBubbles.png", _autoTiles["bubble"], { 0,128,128 }, { 0, 255, 0 });

	//GROUND
	_spriteSheets["ground_vertical"] = loadTextureAutoDetect(renderer, std::string(SOURCE_DIR) + "sprites/ground_vertical.png", _autoTiles["ground_vertical"], { 0, 128, 128 }, { 0, 255, 0 });
	_spriteSheets["ground"] = loadTextureAutoDetect(renderer, std::string(SOURCE_DIR) + "sprites/terra.png", _autoTiles["ground"], { 0,128,128 }, { 0, 255, 0 });

	//GEMS
	_spriteSheets["gems"] = loadTextureAutoDetect(renderer, std::string(SOURCE_DIR) + "sprites/gems.png", _autoTiles["gems"], { 0,128,128 }, { 0, 255, 0 });
	_spriteSheets["gems_animation"] = loadTextureAutoDetect(renderer, std::string(SOURCE_DIR) + "sprites/gems_animation.png", _autoTiles["gems_animation"], { 0,128,128 }, { 0, 255, 0 });

	//NUMBER
	_spriteSheets["number"] = loadTextureAutoDetect(renderer, std::string(SOURCE_DIR) + "sprites/moneyNums.png", _autoTiles["number"], { 0,128,128 }, { 0, 255, 0 });

	//CHECKPOINT
	_spriteSheets["checkpoint"] = loadTextureAutoDetect(renderer, std::string(SOURCE_DIR) + "sprites/checkpoint.png", _autoTiles["checkpoint"], { 0,128,128 }, { 0, 255, 0 }, 10, true, false, false);

	_spriteSheets["hud_1"] = loadTextureAutoDetect(renderer, std::string(SOURCE_DIR) + "sprites/HUD_border.png", _autoTiles["hud_1"], { 0,128,128 }, { 0, 255, 0 });
	_spriteSheets["hud_icons"] = loadTextureAutoDetect(renderer, std::string(SOURCE_DIR) + "sprites/HUD_icons.png", _autoTiles["hud_icons"], { 0,128,128 }, { 0, 255, 0 });

	_spriteSheets["beeto"] = loadTextureAutoDetect(renderer, std::string(SOURCE_DIR) + "sprites/beeto.png", _autoTiles["beeto"], { 0,128,128 }, { 0, 255, 0 });
	_spriteSheets["poofs"] = loadTextureAutoDetect(renderer, std::string(SOURCE_DIR) + "sprites/poofs.png", _autoTiles["poofs"], { 0,128,128 }, { 0, 255, 0 });
	_spriteSheets["Midair_poof"] = loadTextureAutoDetect(renderer, std::string(SOURCE_DIR) + "sprites/Midair_poof.png", _autoTiles["Midair_poof"], { 0,128,128 }, { 0, 255, 0 });
	//DOZEDRAKE
	_spriteSheets["Dozedrake"] = loadTextureAutoDetect(renderer, std::string(SOURCE_DIR) + "sprites/Dozedrake.png", _autoTiles["Dozedrake"], { 0,128,128 }, { 0, 255, 0 });
	_spriteSheets["explosionSmall"] = loadTextureAutoDetect(renderer, std::string(SOURCE_DIR) + "sprites/explosionSmall.png", _autoTiles["explosionSmall"], { 0,128,128 }, { 0, 255, 0 });
	//BREAKABLE BIG BLOCK
	_spriteSheets["block_total"] = loadTexture(renderer, std::string(SOURCE_DIR) + "sprites/block_destroyed.png");
	_spriteSheets["Block_3x10"] = loadTexture(renderer, std::string(SOURCE_DIR) + "sprites/blocco3x10.png");
	_spriteSheets["Block_6x9"] = loadTexture(renderer, std::string(SOURCE_DIR) + "sprites/6x9_Block.png");
	_spriteSheets["Block_6x9_2"] = loadTexture(renderer, std::string(SOURCE_DIR) + "sprites/6x9_2.png");
	_spriteSheets["Block_6x9_1"] = loadTexture(renderer, std::string(SOURCE_DIR) + "sprites/6x9_1.png");
	_spriteSheets["Block_6x9_3"] = loadTexture(renderer, std::string(SOURCE_DIR) + "sprites/6x9_3.png");
	_spriteSheets["Block_6x9_4"] = loadTexture(renderer, std::string(SOURCE_DIR) + "sprites/6x9_4.png");
	_spriteSheets["Block_3x2"] = loadTexture(renderer, std::string(SOURCE_DIR) + "sprites/blocco3x2.png");
	_spriteSheets["right_up"] = loadTexture(renderer, std::string(SOURCE_DIR) + "sprites/right_up.png");
	_spriteSheets["row_1"] = loadTexture(renderer, std::string(SOURCE_DIR) + "sprites/row_1.png");
	_spriteSheets["right_center"] = loadTexture(renderer, std::string(SOURCE_DIR) + "sprites/right_center.png");
	_spriteSheets["right_under"] = loadTexture(renderer, std::string(SOURCE_DIR) + "sprites/right_under.png");
	_spriteSheets["left_up"] = loadTexture(renderer, std::string(SOURCE_DIR) + "sprites/left_up.png");
	_spriteSheets["left_under"] = loadTexture(renderer, std::string(SOURCE_DIR) + "sprites/left_under.png");
	_spriteSheets["left_center"] = loadTexture(renderer, std::string(SOURCE_DIR) + "sprites/left_center.png");
	_spriteSheets["row_2"] = loadTexture(renderer, std::string(SOURCE_DIR) + "sprites/row_2.png");
	_spriteSheets["row_3"] = loadTexture(renderer, std::string(SOURCE_DIR) + "sprites/row_3.png");

	_spriteSheets["menu_screen"] = loadTexture(renderer, std::string(SOURCE_DIR) + "sprites/titleScreen.png", { 0, 255, 0 });
	_spriteSheets["menu_shovel"] = loadTextureAutoDetect(renderer, std::string(SOURCE_DIR) + "sprites/menu_shovel.png", _autoTiles["menu_shovel"], { 0,128,128 }, { 0, 255, 0 });
	_spriteSheets["pause_menu"] = loadTexture(renderer, std::string(SOURCE_DIR) + "sprites/pause_menu.png");
	_spriteSheets["corners"] = loadTextureAutoDetect(renderer, std::string(SOURCE_DIR) + "sprites/corners.png", _autoTiles["corners"], { 0,128,128 }, { 0, 255, 0 }, 5, true, false, false);

}

// anchors
static RectI hud_letter(519, 254, 8, 8);
static RectI hud_number(519, 263, 8, 8);
static RectI hud_letter_disabled(519, 366, 8, 8);
static RectI hud_number_disabled(519, 375, 8, 8);
static RectI hud_coin(519, 289, 8, 8);

Sprite* SpriteFactory::get(const std::string& id)
{
	std::vector< RectI> rects;

	// overworld
	if (id == "overworld")
		return new Sprite(_spriteSheets["overworld"]);

	// background
	else if (id == "sky_bg")
		return new Sprite(_spriteSheets["sky_bg"]);
	else if (id == "castle_bg")
		return new FilledSprite(_spriteSheets["castle_bg"]);
	else if (id == "trees1_bg")
		return new FilledSprite(_spriteSheets["trees1_bg"]);
	else if (id == "trees2_bg")
		return new FilledSprite(_spriteSheets["trees2_bg"]);


	//Dozedrake
	else if (id == "Dozedrake_spawn")
        return new Sprite(_spriteSheets["Dozedrake"], _autoTiles["Dozedrake"][2][0], { 0.f, 4.f });
	else if (id == "Dozedrake_waiting")
        return new Sprite(_spriteSheets["Dozedrake"], _autoTiles["Dozedrake"][3][0], { 0.f, 4.f });
	else if (id == "Dozedrake_dies")
        return new Sprite(_spriteSheets["Dozedrake"], _autoTiles["Dozedrake"][4][0], { 0.f, 4.f });
	// single-frame sprites
	else if (id == "welcome")
		return new Sprite(_spriteSheets["hud"], RectI(1, 2 + 16 * 2, 16 * 16, 13 * 16));
	else if (id == "gameover")
		return new Sprite(_spriteSheets["hud"], RectI(260, 253, 16 * 16, 15 * 16));

	//CHEST
	else if (id == "chest_closed")
		return new Sprite(_spriteSheets["chest"], _autoTiles["chest"][0][0]);
	else if (id == "Padlock")
		return new Sprite(_spriteSheets["chest"], _autoTiles["chest"][2][0]);
	else if (id == "chest_open")
		return new Sprite(_spriteSheets["chest"], _autoTiles["chest"][3][0]);

	//PLATFORM
	else if (id == "platform")
		return new Sprite(_spriteSheets["platform"], RectI(0, 0, 3 * 16, 1 * 16));

	//BREAKABLE BIGBLOCK (PEZZI SINGOLI)
	else if (id == "left_up")
		return new Sprite(_spriteSheets["left_up"], RectI(0, 0, 1 * 16, 1 * 16));
	else if (id == "right_up")
		return new Sprite(_spriteSheets["right_up"], RectI(0, 0, 1 * 16, 1 * 16));
	else if (id == "left_center")
		return new Sprite(_spriteSheets["left_center"], RectI(0, 0, 1 * 16, 1 * 16));
	else if (id == "right_center")
		return new Sprite(_spriteSheets["right_center"], RectI(0, 0, 1 * 16, 1 * 16));
	else if (id == "left_under")
		return new Sprite(_spriteSheets["left_under"], RectI(0, 0, 1 * 16, 1 * 16));
	else if (id == "right_under")
		return new Sprite(_spriteSheets["right_under"], RectI(0, 0, 1 * 16, 1 * 16));
	else if (id == "row_1")
		return new Sprite(_spriteSheets["row_1"], RectI(0, 0, 1 * 16, 1 * 16));
	else if (id == "row_2")
		return new Sprite(_spriteSheets["row_2"], RectI(0, 0, 1 * 16, 1 * 16));
	else if (id == "row_3")
		return new Sprite(_spriteSheets["row_3"], RectI(0, 0, 1 * 16, 1 * 16));
	else if (id == "Block_6x9_2")
		return new Sprite(_spriteSheets["Block_6x9_2"], RectI(0, 0, 1 * 16, 1 * 16));
	else if (id == "Block_6x9_1")
		return new Sprite(_spriteSheets["Block_6x9_1"], RectI(0, 0, 1 * 16, 1 * 16));
	else if (id == "Block_6x9_3")
		return new Sprite(_spriteSheets["Block_6x9_3"], RectI(0, 0, 1 * 16, 1 * 16));
	else if (id == "Block_6x9_4")
		return new Sprite(_spriteSheets["Block_6x9_4"], RectI(0, 0, 1 * 16, 1 * 16));

	//NUMBER
	else if (id == "number_0")
		return new Sprite(_spriteSheets["number"], _autoTiles["number"][0][0]);
	else if (id == "number_1")
		return new Sprite(_spriteSheets["number"], _autoTiles["number"][0][1]);
	else if (id == "number_2")
		return new Sprite(_spriteSheets["number"], _autoTiles["number"][0][2]);
	else if (id == "number_3")
		return new Sprite(_spriteSheets["number"], _autoTiles["number"][0][3]);
	else if (id == "number_4")
		return new Sprite(_spriteSheets["number"], _autoTiles["number"][0][4]);
	else if (id == "number_5")
		return new Sprite(_spriteSheets["number"], _autoTiles["number"][0][5]);
	else if (id == "number_6")
		return new Sprite(_spriteSheets["number"], _autoTiles["number"][0][6]);
	else if (id == "number_7")
		return new Sprite(_spriteSheets["number"], _autoTiles["number"][0][7]);
	else if (id == "number_8")
		return new Sprite(_spriteSheets["number"], _autoTiles["number"][0][8]);
	else if (id == "number_9")
		return new Sprite(_spriteSheets["number"], _autoTiles["number"][0][9]);

	//BREAKABLE BLOCK
	else if (id == "block1")
		return new Sprite(_spriteSheets["block1"], RectI(0, 0, 2 * 16, 2 * 16));
	else if (id == "block_small")
		return new Sprite(_spriteSheets["block_small"], RectI(0, 0, 1 * 16, 1 * 16));


	//BUBBLE
	/*else if(id=="bubble")
		return new Sprite(_spriteSheets["bubble"], _autoTiles["bubble"][0][0]);*/
		/*else if(id=="bubble_die")
			return new Sprite(_spriteSheets["bubble"], _autoTiles["bubble"][1][0]);*/
			//GROUND
	else if (id == "ground_1a")
		return new Sprite(_spriteSheets["ground"], _autoTiles["ground"][0][0]);
	else if (id == "ground_2a")
		return new Sprite(_spriteSheets["ground"], _autoTiles["ground"][3][0]);
	else if (id == "ground_3a")
		return new Sprite(_spriteSheets["ground"], _autoTiles["ground"][4][0]);
	else if (id == "ground_4a")
		return new Sprite(_spriteSheets["ground"], _autoTiles["ground"][5][0]);
	else if (id == "ground_5a")
		return new Sprite(_spriteSheets["ground"], _autoTiles["ground"][6][0]);
	else if (id == "ground_vertical1")
		return new Sprite(_spriteSheets["ground_vertical"], _autoTiles["ground_vertical"][1][0]);
	else if (id == "ground_vertical2")
		return new Sprite(_spriteSheets["ground_vertical"], _autoTiles["ground_vertical"][2][0]);
	else if (id == "ground_vertical3")
		return new Sprite(_spriteSheets["ground_vertical"], _autoTiles["ground_vertical"][4][0]);


	//PLATTER
	else if (id == "platter")
		return new Sprite(_spriteSheets["platter"], _autoTiles["platter"][0][0]);
	else if (id == "platter_right")
		return new Sprite(_spriteSheets["platter"], _autoTiles["platter"][1][0]);
	else if (id == "platter_left")
		return new Sprite(_spriteSheets["platter"], _autoTiles["platter"][2][0]);
	else if (id == "chicken")
		return new Sprite(_spriteSheets["chicken"], _autoTiles["chicken"][0][0]);

	//BREAKABLE BIGBLOCK (BLOCCHI INTERI)
	else if (id == "block_total")
		return new Sprite(_spriteSheets["block_total"], RectI(0, 0, 8 * 16, 3 * 16));
	else if (id == "Block_3x10")
		return new Sprite(_spriteSheets["Block_3x10"], RectI(0, 0, 10 * 16, 3 * 16));
	else if (id == "Block_3x2")
		return new Sprite(_spriteSheets["Block_3x2"], RectI(0, 0, 2 * 16, 3 * 16));
	else if (id == "Block_6x9")
		return new Sprite(_spriteSheets["Block_6x9"], RectI(0, 0, 9 * 16, 6 * 16));


	//CHECKPOINT
	else if (id == "checkpoint_high")
		return new Sprite(_spriteSheets["checkpoint"], _autoTiles["checkpoint"][5][0], { -7, 0 });
	else if (id == "checkpoint_low")
		return new Sprite(_spriteSheets["checkpoint"], _autoTiles["checkpoint"][3][0], { +3, 0 });

	//KNIGHT
	else if (id == "knight_hurt")
		return new Sprite(_spriteSheets["knight"], _autoTiles["knight"][22][0]);
	else if (id == "knight_fall")
		return new Sprite(_spriteSheets["knight"], _autoTiles["knight"][6][0]);
	else if (id == "knight_midairAttack")
		return new Sprite(_spriteSheets["knight"], _autoTiles["knight"][14][0]);
	else if (id == "knight_climb_exit")
		return new Sprite(_spriteSheets["knight"], _autoTiles["knight"][13][0], { 4.f, 0.f });
	else if (id == "knight_jump")
		return new Sprite(_spriteSheets["knight"], _autoTiles["knight"][5][0]);
	else if (id == "knight_skid")
		return new Sprite(_spriteSheets["knight"], _autoTiles["knight"][4][0]);
	else if (id == "knight_died")
		return new Sprite(_spriteSheets["knight"], _autoTiles["knight"][13][0]);
	else if (id == "hammer_brother_jump")
		return new Sprite(_spriteSheets["enemies"], _autoTiles["enemies"][0][24]);
	else if (id == "knight_stand")
	{
		return new Sprite(_spriteSheets["knight"], _autoTiles["knight"][0][0]);
	}

	// MENU
	else if (id == "menu_background")
		return new Sprite(_spriteSheets["menu_screen"], RectI(0, 0, 25 * 16, 15 * 16));
	else if (id == "menu_shovel")
		return new Sprite(_spriteSheets["menu_shovel"], _autoTiles["menu_shovel"][1][0]);
	else if (id == "pause_menu")
		return new Sprite(_spriteSheets["pause_menu"], RectI(0, 0, 15 * 16, 10 * 16));


	// HUD
	else if (id == "hud_background")
		return new Sprite(_spriteSheets["hud_1"], _autoTiles["hud_1"][0][0]);
	else if (id == "hud_objects")
		return new Sprite(_spriteSheets["hud_1"], _autoTiles["hud_1"][1][0]);

	// HUD icons
	else if (id == "health_full")
		return new Sprite(_spriteSheets["hud_icons"], _autoTiles["hud_icons"][0][0]);
	else if (id == "health_half")
		return new Sprite(_spriteSheets["hud_icons"], _autoTiles["hud_icons"][0][1]);
	else if (id == "health_empty")
		return new Sprite(_spriteSheets["hud_icons"], _autoTiles["hud_icons"][0][2]);
	else if (id == "boss_full")
		return new Sprite(_spriteSheets["hud_icons"], _autoTiles["hud_icons"][1][0]);
	else if (id == "boss_half")
		return new Sprite(_spriteSheets["hud_icons"], _autoTiles["hud_icons"][1][1]);
	else if (id == "boss_empty")
		return new Sprite(_spriteSheets["hud_icons"], _autoTiles["hud_icons"][1][2]);


	//GEMS
	else if (id == "gem_1")
	{
		return new Sprite(_spriteSheets["gems"], _autoTiles["gems"][0][0], { -7,0 });
	}
	else if (id == "gem_2")
	{
		return new Sprite(_spriteSheets["gems"], _autoTiles["gems"][0][1], { -6,0 });
	}
	else if (id == "gem_3")
	{
		return new Sprite(_spriteSheets["gems"], _autoTiles["gems"][0][2], { -6,0 });
	}
	else if (id == "gem_4")
	{
		return new Sprite(_spriteSheets["gems"], _autoTiles["gems"][0][3], { -4,0 });
	}
	else if (id == "gem_5")
	{
		return new Sprite(_spriteSheets["gems"], _autoTiles["gems"][0][4], { -2,0 });
	}
	else if (id == "gem_6")
	{
		return new Sprite(_spriteSheets["gems"], _autoTiles["gems"][0][5]);
	}
	else if (id == "gem_7")
	{
		return new Sprite(_spriteSheets["gems"], _autoTiles["gems"][1][0]);
	}


	//CORNERS
	else if (id == "corner_tl")
		return new AnimatedSprite(_spriteSheets["corners"], { _autoTiles["corners"][0].begin(), _autoTiles["corners"][0].begin() + 2 }, 2);
	else if (id == "corner_tr")
		return new AnimatedSprite(_spriteSheets["corners"], { _autoTiles["corners"][1].begin(), _autoTiles["corners"][1].begin() + 2 }, 2);
	else if (id == "corner_bl")
		return new AnimatedSprite(_spriteSheets["corners"], { _autoTiles["corners"][2].begin(), _autoTiles["corners"][2].begin() + 2 }, 2);
	else if (id == "corner_br")
		return new AnimatedSprite(_spriteSheets["corners"], { _autoTiles["corners"][3].begin(), _autoTiles["corners"][3].begin() + 2 }, 2);


	// animated sprites

	//KNIGHT
	else if (id == "knight_walk")
		return new AnimatedSprite(_spriteSheets["knight"], { _autoTiles["knight"][3].begin(), _autoTiles["knight"][3].begin() + 5 }, 10);
	else if (id == "knight_attack")
		return new AnimatedSprite(_spriteSheets["knight"], { _autoTiles["knight"][15].begin(), _autoTiles["knight"][15].begin() + 4 }, 15, std::vector<int>(), { -3.f, 3.f }, 1);
	else if (id == "knight_die")
		return new AnimatedSprite(_spriteSheets["knight"], { _autoTiles["knight"][23].begin(), _autoTiles["knight"][23].begin() + 3 }, 2, std::vector<int>(), { 0.f, 5.f }, 1);
	else if (id == "knight_climb")
		return new AnimatedSprite(_spriteSheets["knight"], { _autoTiles["knight"][12].begin(), _autoTiles["knight"][12].begin() + 2 }, 4, std::vector<int>(), { 4.f, 0.f });
	else if (id == "knight_spawn")
		return new AnimatedSprite(_spriteSheets["knight"], { _autoTiles["knight"][7].begin(), _autoTiles["knight"][7].begin() + 6 }, 4);
	else if (id == "knight_search")
		return new AnimatedSprite(_spriteSheets["knight"], { _autoTiles["knight"][24].begin(), _autoTiles["knight"][24].begin() + 2 }, 4);
	else if (id == "knight_raise")
		return new AnimatedSprite(_spriteSheets["knight"], { _autoTiles["knight"][26].begin(), _autoTiles["knight"][26].begin() + 2 }, 4, std::vector<int>(), { -23.4f, 0.f }, 2);


	//other animated sprite
	if (id == "waterfall")
		return new AnimatedSprite(_spriteSheets["waterfall"], _autoTilesFolder["waterfall"], 5);
	else if (id == "menu_shovel_animated")
		return new AnimatedSprite(_spriteSheets["menu_shovel"], { _autoTiles["menu_shovel"][0].begin(), _autoTiles["menu_shovel"][0].begin() + 2 }, 3);
	else if (id == "box")
		return new AnimatedSprite(_spriteSheets["tiles"], { _autoTiles["tiles"][3].begin(), _autoTiles["tiles"][3].begin() + 3 }, 5, { 0, 1, 2, 1, 0 });

	//GROUND ANIMATED
	else if (id == "ground_1b")
		return new AnimatedSprite(_spriteSheets["ground"], { _autoTiles["ground"][2].begin(), _autoTiles["ground"][2].begin() + 4 }, 5);
	else if (id == "ground_2b")
		return new AnimatedSprite(_spriteSheets["ground"], { _autoTiles["ground"][3].begin(), _autoTiles["ground"][3].begin() + 4 }, 5);
	else if (id == "ground_3b")
		return new AnimatedSprite(_spriteSheets["ground"], { _autoTiles["ground"][4].begin(), _autoTiles["ground"][4].begin() + 4 }, 5);
	else if (id == "ground_4b")
		return new AnimatedSprite(_spriteSheets["ground"], { _autoTiles["ground"][5].begin(), _autoTiles["ground"][5].begin() + 4 }, 5);
	else if (id == "ground_5b")
		return new AnimatedSprite(_spriteSheets["ground"], { _autoTiles["ground"][6].begin(), _autoTiles["ground"][6].begin() + 4 }, 5);
	else if (id == "ground_vertical")
		return new AnimatedSprite(_spriteSheets["ground_vertical"], { _autoTiles["ground_vertical"][3].begin(), _autoTiles["ground_vertical"][3].begin() + 4 }, 5);
	else if (id == "gravity_ball")
		return new AnimatedSprite(_spriteSheets["ground"], { _autoTiles["ground"][1].begin(), _autoTiles["ground"][1].begin() + 1 }, 5);

	//BIGBLOCK
	else if (id == "block_destroyed")
		return new AnimatedSprite(_spriteSheets["block_destroyed"], { _autoTiles["block_destroyed"][0].begin(), _autoTiles["block_destroyed"][0].begin() + 7 }, 10);
	else if (id == "block_destroyed_small")
		return new AnimatedSprite(_spriteSheets["block_destroyed"], { _autoTiles["block_destroyed"][1].begin(), _autoTiles["block_destroyed"][1].begin() + 7 }, 15);


	//GEMS
	else if (id == "gems_animation")
		return new AnimatedSprite(_spriteSheets["gems_animation"], { _autoTiles["gems_animation"][0].begin(), _autoTiles["gems_animation"][0].begin() + 3 }, 5);
	//DOZEDRAKE
	else if (id == "Dozedrake_standing")
		return new AnimatedSprite(_spriteSheets["Dozedrake"], { _autoTiles["Dozedrake"][0].begin(), _autoTiles["Dozedrake"][0].begin() + 12 }, 5,std::vector<int>(), { -0.f, 4.f });
	else if (id == "Dozedrake_walk_forward")
		return new AnimatedSprite(_spriteSheets["Dozedrake"], { _autoTiles["Dozedrake"][1].begin(), _autoTiles["Dozedrake"][1].begin() + 6 }, 5, std::vector<int>(), { -0.f, 4.f });
	else if (id == "Dozedrake_walk_backward")
		return new AnimatedSprite(_spriteSheets["Dozedrake"], { _autoTiles["Dozedrake"][5].begin(), _autoTiles["Dozedrake"][5].begin() + 6 }, 5, std::vector<int>(), { -0.f, 4.f });
	else if(id== "explosionSmall")
		return new AnimatedSprite(_spriteSheets["explosionSmall"], { _autoTiles["explosionSmall"][0].begin(), _autoTiles["explosionSmall"][0].begin() + 5 }, 5);

	//CHECKPOINT
	else if (id == "checkpoint_activate_start")
		return new AnimatedSprite(_spriteSheets["checkpoint"], { _autoTiles["checkpoint"][18].begin(), _autoTiles["checkpoint"][18].begin() + 5 }, 5);
	else if (id == "checkpoint_activate_loop")
		return new AnimatedSprite(_spriteSheets["checkpoint"], { _autoTiles["checkpoint"][19].begin(), _autoTiles["checkpoint"][19].begin() + 3 }, 5);

	// Poofs uccisioni
	else if (id == "beeto_walk")
		return new AnimatedSprite(_spriteSheets["beeto"], { _autoTiles["beeto"][0].begin(), _autoTiles["beeto"][0].begin() + 3 }, 10);
	else if (id == "beeto_dead")
		return new AnimatedSprite(_spriteSheets["beeto"], { _autoTiles["beeto"][1].begin(), _autoTiles["beeto"][1].begin() + 1 }, 10);
	else if (id == "beeto_stand")
		return new AnimatedSprite(_spriteSheets["beeto"], { _autoTiles["beeto"][1].begin(), _autoTiles["beeto"][1].begin() + 2 }, 10);
	else if (id == "dead_poof")
		return new AnimatedSprite(_spriteSheets["poofs"], { _autoTiles["poofs"][0].begin(), _autoTiles["poofs"][0].begin() + 5 }, 7, std::vector<int>(), { 0.f, 0.f }, 1);
	else if (id == "dead_midair_poof")
		return new AnimatedSprite(_spriteSheets["Midair_poof"], { _autoTiles["Midair_poof"][0].begin(), _autoTiles["Midair_poof"][0].begin() + 4 }, 10, std::vector<int>(), { -10.0f, 0.f }, 1);
	else if (id == "hud_coin")
	{
		rects.push_back(moveBy(hud_coin, 0, 0));
		rects.push_back(moveBy(hud_coin, 1, 0, 8, 8));
		rects.push_back(moveBy(hud_coin, 2, 0, 8, 8));
		rects.push_back(moveBy(hud_coin, 1, 0, 8, 8));
		rects.push_back(moveBy(hud_coin, 0, 0));
		rects.push_back(moveBy(hud_coin, 0, 0));
		return new AnimatedSprite(_spriteSheets["hud"], rects, 6);
	}

	//BREAKABLE BLOCK
	else if (id == "block_animated")
		return new AnimatedSprite(_spriteSheets["block"], { _autoTiles["block"][0].begin(),_autoTiles["block"][0].begin() + 3 }, 4, std::vector<int>(), { -7.f, 0.f }, 1);
	else if (id == "bubble")
		return new AnimatedSprite(_spriteSheets["bubble"], { _autoTiles["bubble"][0].begin(),_autoTiles["bubble"][0].begin() + 4 }, 4);
	else if (id == "bubble_die")
		return new AnimatedSprite(_spriteSheets["bubble"], { _autoTiles["bubble"][1].begin(),_autoTiles["bubble"][1].begin() + 2 }, 4);
	else if (id == "block_small_animated")
		return new AnimatedSprite(_spriteSheets["block_small_animated"], { _autoTiles["block_small_animated"][0].begin(),_autoTiles["block_small_animated"][0].begin() + 3 }, 10);


	else if (id == "hammer_brother_walk")
		return new AnimatedSprite(_spriteSheets["enemies"], { _autoTiles["enemies"][0].begin() + 21, _autoTiles["enemies"][0].begin() + 23 }, 8);
	else if (id == "hammer_brother_throw")
		return new AnimatedSprite(_spriteSheets["enemies"], { _autoTiles["enemies"][0].begin() + 23, _autoTiles["enemies"][0].begin() + 25 }, 8);
	// tiled sprites
	if (id.compare(0, 4, "pipe") == 0)
	{
		std::string digits = id.substr(4);
		int length = std::stoi(digits);
		rects.push_back(_autoTiles["tiles"][2][6]);
		rects.push_back(_autoTiles["tiles"][2][7]);
		for (int i = 0; i < length; i++)
		{
			rects.push_back(_autoTiles["tiles"][3][6]);
			rects.push_back(_autoTiles["tiles"][3][7]);
		}
		return new TiledSprite(_spriteSheets["tiles"], rects);
	}


	else
	{
		std::cerr << "Cannot find sprite \"" << id << "\"\n";
		return nullptr;
	}
}

Sprite* SpriteFactory::getText(std::string text, const Vec2Df& size, int fillN, char fillChar, bool enabled, int r, int g, int b)
{
	std::vector< RectI> tiles;

	if (fillN)
		while (text.size() != fillN)
			text = fillChar + text;

	RectI& number_anchor = enabled ? hud_number : hud_number_disabled;
	RectI& letter_anchor = enabled ? hud_letter : hud_letter_disabled;

	for (auto& c : text)
	{
		if (isdigit(c))
			tiles.push_back(moveBy(number_anchor, c - '0', 0, 8, 8));
		else if (isalpha(c))
			tiles.push_back(moveBy(letter_anchor, toupper(c) - 'A', 0, 8, 8));
		else if (c == '-')
			tiles.push_back(moveBy(number_anchor, 10, 0, 8, 8));
		else if (c == '*')
			tiles.push_back(moveBy(number_anchor, 11, 0, 8, 8));
		else if (c == '!')
			tiles.push_back(moveBy(number_anchor, 12, 0, 8, 8));
		//else if (c == '©')
			//tiles.push_back(moveBy(number_anchor, 13, 0, 8, 8));
		else if (c == '.')
			tiles.push_back(moveBy(number_anchor, 14, 0, 8, 8));
		else
			tiles.push_back(moveBy(hud_letter, 0, -5, 8, 8));	// empty space
	}

	TiledSprite* sprite = new TiledSprite(_spriteSheets["hud"], tiles, size);
	sprite->setColor(r, g, b);
	return sprite;
}
