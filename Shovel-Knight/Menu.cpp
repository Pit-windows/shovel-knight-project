// ----------------------------------------------------------------
// From "Algorithms and Game Programming" in C++ by Alessandro Bria
// Copyright (C) 2024 Alessandro Bria (a.bria@unicas.it). 
// All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "Menu.h"
#include "SpriteFactory.h"
#include "View.h"
#include "Game.h"
#include "Window.h"
#include "Audio.h"

using namespace agp;

MenuItem::MenuItem(Menu* container, int index, const std::string& text, std::function<void()> task, float offset)
	: RenderableObject(container, 
		RectF(
			container->menuRect().left()+0.5f, 
			container->menuRect().top() + 0.5f + offset * index, 
			container->menuRect().size.x, 0.5f),
		SpriteFactory::instance()->getText(text, { 0.55f, 0.55f }, 0, ' ', true), 1)
{
	_offset = offset;
	_container = container;
	_index = index;
	_text = text;
	_task = task;
	_selected = false;
}

void MenuItem::refresh()
{
	if (_container->Shovel())
	{
		_container->Shovel()->setPos(PointF(_container->Shovel()->pos().x, _container->menuRect().top() + 0.5f + 0.81f * _index));
	}
	if (_container->Corners(0))
	{
		_container->Corners(0)->setRect(RectF(_container->itemAt(_index)->rect().tl().x - 5.0f / 16.0f, _container->itemAt(_index)->rect().tl().y - 5.0f / 16.0f, 7.0f / 16.0f, 7.0f / 16.0f));
		_container->Corners(1)->setRect(RectF(_container->itemAt(_index)->rect().tl().x - 5.0f / 16.0f + _container->itemAt(_index)->text().length() * 0.58f, _container->itemAt(_index)->rect().tl().y - 5.0f / 16.0f, 7.0f / 16.0f, 7.0f / 16.0f));
		_container->Corners(2)->setRect(RectF(_container->itemAt(_index)->rect().tl().x - 5.0f / 16.0f, _container->itemAt(_index)->rect().tl().y - 5.0f / 16.0f + 0.7f, 7.0f / 16.0f, 7.0f / 16.0f));
		_container->Corners(3)->setRect(RectF(_container->itemAt(_index)->rect().tl().x - 5.0f / 16.0f + _container->itemAt(_index)->text().length() * 0.58f, _container->itemAt(_index)->rect().tl().y - 5.0f / 16.0f + 0.7f, 7.0f / 16.0f, 7.0f / 16.0f));

	}
}

void MenuItem::update(float dt)
{
	RenderableObject::update(dt);
}

Menu::Menu(const PointF& position, float width, Menu* parent, bool closable, bool pause)
	: UIScene(RectF(0, 0, 25, 14), { 16,16 })
{
	_parent = parent;
	_itemSelected = 0;
	_menuRect = { position.x, position.y, width, 0.5f };
	_closable = closable;
	_pause = pause;
	_screenMode = 0;
	_vsync = false;


	// menu layer
	_menuBackground = new RenderableObject(this, RectF(_menuRect.pos.x -(pause? -0.1f:2.5f), _menuRect.pos.y, 10, 5), Color(0, 0, 0, 255));
	_menuShovel = nullptr;

	for (int i = 0;i < 4;i++)
		_menuCorners[i] = nullptr;

	// default: modal menu (blocks all lower scenes)
	_blocking = true;

	// setup view (NES aspect ratio)
	_view->setFixedAspectRatio(Game::instance()->aspectRatio());
}

Menu::Menu(Menu* parent)
	: Menu(parent->menuRect().tl(), parent->menuRect().size.x, parent)
{
	_view->setFixedAspectRatio(Game::instance()->aspectRatio());
	_view->setRect(RectF(0, 0, 25, 14));
}

MenuItem* Menu::addItem(const std::string& text, std::function<void()> task, float offset)
{
	MenuItem* item = new MenuItem(this, int(_items.size()), text, task, offset);
	_items.push_back(item);
	if (_items.size() == 1)
		item->setSelected(true);

	/*_menuRect.size.y = 0.5f + _items.size() * 0.7f + 0.3f;
	_menuBackground->setRect(_menuRect);*/

	return item;
}

void Menu::event(SDL_Event& evt)
{
	UIScene::event(evt);

	if (evt.type == SDL_KEYDOWN)
	{
		if (evt.key.keysym.scancode == SDL_SCANCODE_DOWN)
		{
			Audio::instance()->playSound("menu_selected");
			_items[_itemSelected]->setSelected(false);
			_itemSelected = (_itemSelected + 1) % int(_items.size());
			_items[_itemSelected]->setSelected(true);
		}
		else if (evt.key.keysym.scancode == SDL_SCANCODE_UP)
		{
			Audio::instance()->playSound("menu_selected");
			_items[_itemSelected]->setSelected(false);
			_itemSelected = (_itemSelected - 1) < 0 ? int(_items.size()) - 1 : _itemSelected - 1;
			_items[_itemSelected]->setSelected(true);
		}
		else if (evt.key.keysym.scancode == SDL_SCANCODE_RETURN && _items[_itemSelected]->text() == "START GAME")
		{
			Audio::instance()->playSound("start_game");
			_items[_itemSelected]->run();
		}
		else if (evt.key.keysym.scancode == SDL_SCANCODE_RETURN)
		{
			Audio::instance()->playSound("menu_forward");
			_items[_itemSelected]->run();
		}
		
		else if (_closable && evt.key.keysym.scancode == SDL_SCANCODE_ESCAPE)
		{
			Audio::instance()->playSound("menu_back");
			Game::instance()->popSceneLater();
			if (_items[0]->text() == "RESUME") {
				Audio::instance()->resumeMusic();
			}
		}
		else if (evt.key.keysym.scancode == SDL_SCANCODE_LEFT)
		{
			if (_items[_itemSelected]->text() == "SOUND VOLUME")
			{
				Audio::instance()->modSoundVol(false);
				_items[_itemSelected]->run();
			}
			else if (_items[_itemSelected]->text() == "MUSIC VOLUME")
			{
				Audio::instance()->modMusicVol(false);
				_items[_itemSelected]->run();
			}
			else if (_items[_itemSelected]->text() == "FULLSCREEN")
			{
				if (_screenMode == 0)
					_screenMode = 3;
				_screenMode--;
				_screenMode %= 3;
				std::cout << _screenMode << std::endl;
				_items[_itemSelected]->run();
			}
			else if (_items[_itemSelected]->text() == "VSYNC")
			{
				_vsync = !_vsync;
				_items[_itemSelected]->run();
			}
		}
		else if (evt.key.keysym.scancode == SDL_SCANCODE_RIGHT)
		{
			if (_items[_itemSelected]->text() == "SOUND VOLUME")
			{
				Audio::instance()->modSoundVol(true);
				_items[_itemSelected]->run();
			}
			else if (_items[_itemSelected]->text() == "MUSIC VOLUME")
			{
				Audio::instance()->modMusicVol(true);
				_items[_itemSelected]->run();
			}
			else if (_items[_itemSelected]->text() == "FULLSCREEN")
			{
				_screenMode++;
				_screenMode %= 3;
				_items[_itemSelected]->run();
			}
			else if (_items[_itemSelected]->text() == "VSYNC")
			{
				_vsync = !_vsync;
				_items[_itemSelected]->run();
			}
		}
	}
}

Menu* Menu::mainMenu()
{
	Menu* menu = new Menu({ 9.6f, 7.4f }, 6.0, 0, false, false);

	new RenderableObject(menu, RectF(0, -0.5f, 25, 15), SpriteFactory::instance()->get("menu_background"), -1);
	menu->_menuShovel = new RenderableObject(menu, RectF(7.6f, 7.9f, 2, 0.5f), SpriteFactory::instance()->get("menu_shovel_animated"), 1);


	menu->addItem("START GAME", [menu]() 
	{
		Game::instance()->popSceneLater();
		menu->schedule("game_start", 0.5f, []() {
			Audio::instance()->playMusic("overworld");
			});
		
	});
	menu->addItem("TEMP", []() {printf("Nessuna funzione assegnata \n"); });
	menu->addItem("TEMP", []() {printf("Nessuna funzione assegnata \n"); });
	menu->addItem("OPTIONS", []() {Game::instance()->pushScene(optionsMenu()); });
	menu->addItem("EXIT", []() {Game::instance()->quit(); });

	return menu;
}

Menu* Menu::pauseMenu()
{
	Menu* menu = new Menu({ 5, 3.5f }, 15, 0, true, true);
	menu->_menuBackground= new RenderableObject(menu, RectF(5, 2, 15, 10), SpriteFactory::instance()->get("pause_menu"),0);
	new RenderableObject(menu, RectF(10.5f, 2.5f, 4, 1), SpriteFactory::instance()->getText("-PAUSED-", { 0.55f, 0.55f }, 0, ' ', true, 56, 192, 252), 1);

	menu->addItem("RESUME", []() 
		{
			Game::instance()->popSceneLater(); 
			Audio::instance()->resumeMusic();
		}, 1.0f);
	menu->addItem("OPTIONS", []() {Game::instance()->pushScene(optionsMenu()); }, 1.0f);
	menu->addItem("TEMP", []() {printf("Nessuna funzione assegnata \n");}, 1.0f);
	menu->addItem("TEMP", []() {printf("Nessuna funzione assegnata \n");}, 1.0f);
	menu->addItem("BACK TO TITLE SCREEN", []()
		{
			Game::instance()->reset();
		}, 1.25f);
	menu->addItem("QUIT TO DESKTOP", []() {Game::instance()->quit(); }, 1.2f);
	
	menu->_menuCorners[0]= new RenderableObject(menu, RectF(menu->itemAt(0)->rect().tl().x - 5.0f / 16.0f, menu->itemAt(0)->rect().tl().y- 5.0f / 16.0f, 7.0f / 16.0f, 7.0f / 16.0f), SpriteFactory::instance()->get("corner_tl"), 1);
	menu->_menuCorners[1] = new RenderableObject(menu, RectF(menu->itemAt(0)->rect().tl().x - 5.0f / 16.0f + menu->itemAt(0)->text().length() * 0.58f, menu->itemAt(0)->rect().tl().y - 5.0f / 16.0f, 7.0f / 16.0f, 7.0f / 16.0f), SpriteFactory::instance()->get("corner_tr"), 1);
	menu->_menuCorners[2] = new RenderableObject(menu, RectF(menu->itemAt(0)->rect().tl().x - 5.0f / 16.0f, menu->itemAt(0)->rect().tl().y - 5.0f / 16.0f + 0.7f, 7.0f / 16.0f, 7.0f / 16.0f), SpriteFactory::instance()->get("corner_bl"), 1);
	menu->_menuCorners[3] = new RenderableObject(menu, RectF(menu->itemAt(0)->rect().tl().x - 5.0f / 16.0f + menu->itemAt(0)->text().length() * 0.58f, menu->itemAt(0)->rect().tl().y - 5.0f / 16.0f + 0.7f, 7.0f / 16.0f, 7.0f / 16.0f), SpriteFactory::instance()->get("corner_br"), 1);

	
	Audio::instance()->playSound("pause_menu");
	Audio::instance()->pauseMusic();

	return menu;
}

Menu* Menu::optionsMenu()
{
	Menu* nestedmenu = new Menu({ 5, 3.5f }, 15, 0, true, true);
	nestedmenu->_menuBackground = new RenderableObject(nestedmenu, RectF(5, 2, 15, 10), SpriteFactory::instance()->get("pause_menu"), 0);
	new RenderableObject(nestedmenu, RectF(10, 2.5f, 4.5f, 1), SpriteFactory::instance()->getText("-OPTIONS-", { 0.55f, 0.55f }, 0, ' ', true, 56, 192, 252), 1);

	nestedmenu->addItem("BACK", []()
		{
			Game::instance()->popSceneLater();
			Audio::instance()->resumeMusic();
		}, 1.0f);
	nestedmenu->addItem("GAME", []() {printf("Nessuna funzione assegnata \n");}, 1.0f);
	nestedmenu->addItem("CONTROLS", []() {printf("Nessuna funzione assegnata \n");}, 1.0f);
	nestedmenu->addItem("AUDIO", []() {Game::instance()->pushScene(audioMenu());}, 1.0f);
	nestedmenu->addItem("VIDEO", []() {Game::instance()->pushScene(videoMenu());}, 1.0f);
	nestedmenu->addItem("ACCESSIBILITY", []() {printf("Nessuna funzione assegnata \n");}, 1.0f);

	nestedmenu->_menuCorners[0] = new RenderableObject(nestedmenu, RectF(nestedmenu->itemAt(0)->rect().tl().x - 5.0f / 16.0f, nestedmenu->itemAt(0)->rect().tl().y - 5.0f / 16.0f, 7.0f / 16.0f, 7.0f / 16.0f), SpriteFactory::instance()->get("corner_tl"), 1);
	nestedmenu->_menuCorners[1] = new RenderableObject(nestedmenu, RectF(nestedmenu->itemAt(0)->rect().tl().x - 5.0f / 16.0f + nestedmenu->itemAt(0)->text().length() * 0.58f, nestedmenu->itemAt(0)->rect().tl().y - 5.0f / 16.0f, 7.0f / 16.0f, 7.0f / 16.0f), SpriteFactory::instance()->get("corner_tr"), 1);
	nestedmenu->_menuCorners[2] = new RenderableObject(nestedmenu, RectF(nestedmenu->itemAt(0)->rect().tl().x - 5.0f / 16.0f, nestedmenu->itemAt(0)->rect().tl().y - 5.0f / 16.0f + 0.7f, 7.0f / 16.0f, 7.0f / 16.0f), SpriteFactory::instance()->get("corner_bl"), 1);
	nestedmenu->_menuCorners[3] = new RenderableObject(nestedmenu, RectF(nestedmenu->itemAt(0)->rect().tl().x - 5.0f / 16.0f + nestedmenu->itemAt(0)->text().length() * 0.58f, nestedmenu->itemAt(0)->rect().tl().y - 5.0f / 16.0f + 0.7f, 7.0f / 16.0f, 7.0f / 16.0f), SpriteFactory::instance()->get("corner_br"), 1);


	Audio::instance()->playSound("pause");
	Audio::instance()->pauseMusic();

	return nestedmenu;
}

Menu* Menu::audioMenu()
{
	Menu* nestedmenu = new Menu({ 5, 3.5f }, 15, 0, true, true);
	nestedmenu->_menuBackground = new RenderableObject(nestedmenu, RectF(5, 2, 15, 10), SpriteFactory::instance()->get("pause_menu"), 0);
	new RenderableObject(nestedmenu, RectF(11, 2.5f, 4.5f, 1), SpriteFactory::instance()->getText("-AUDIO-", { 0.55f, 0.55f }, 0, ' ', true, 56, 192, 252), 1);
	RenderableObject* sound = new RenderableObject(nestedmenu, RectF(18, 5, 4.5f, 1), SpriteFactory::instance()->getText(std::to_string(Audio::instance()->getSoundVol()), {0.55f, 0.55f}, 0, ' ', true), 1);
	RenderableObject* music = new RenderableObject(nestedmenu, RectF(18, 6, 4.5f, 1), SpriteFactory::instance()->getText(std::to_string(Audio::instance()->getMusicVol()), { 0.55f, 0.55f }, 0, ' ', true), 1);

	nestedmenu->addItem("BACK", []()
		{
			Game::instance()->popSceneLater();
			Audio::instance()->resumeMusic();
		}, 1.0f);

	nestedmenu->addItem("SOUND VOLUME", [sound]() {sound->setSprite(SpriteFactory::instance()->getText(std::to_string(Audio::instance()->getSoundVol()), { 0.55f, 0.55f }, 0, ' ', true));}, 1.0f);
	nestedmenu->addItem("MUSIC VOLUME", [music]() {music->setSprite(SpriteFactory::instance()->getText(std::to_string(Audio::instance()->getMusicVol()), { 0.55f, 0.55f }, 0, ' ', true));}, 1.0f);
	nestedmenu->addItem("SET TO DEFAULT", [sound, music]() 
	{
		Audio::instance()->setVolDefault();
		sound->setSprite(SpriteFactory::instance()->getText(std::to_string(Audio::instance()->getSoundVol()), { 0.55f, 0.55f }, 0, ' ', true));
		music->setSprite(SpriteFactory::instance()->getText(std::to_string(Audio::instance()->getMusicVol()), { 0.55f, 0.55f }, 0, ' ', true));
	}, 1.0f);


	nestedmenu->_menuCorners[0] = new RenderableObject(nestedmenu, RectF(nestedmenu->itemAt(0)->rect().tl().x - 5.0f / 16.0f, nestedmenu->itemAt(0)->rect().tl().y - 5.0f / 16.0f, 7.0f / 16.0f, 7.0f / 16.0f), SpriteFactory::instance()->get("corner_tl"), 1);
	nestedmenu->_menuCorners[1] = new RenderableObject(nestedmenu, RectF(nestedmenu->itemAt(0)->rect().tl().x - 5.0f / 16.0f + nestedmenu->itemAt(0)->text().length() * 0.58f, nestedmenu->itemAt(0)->rect().tl().y - 5.0f / 16.0f, 7.0f / 16.0f, 7.0f / 16.0f), SpriteFactory::instance()->get("corner_tr"), 1);
	nestedmenu->_menuCorners[2] = new RenderableObject(nestedmenu, RectF(nestedmenu->itemAt(0)->rect().tl().x - 5.0f / 16.0f, nestedmenu->itemAt(0)->rect().tl().y - 5.0f / 16.0f + 0.7f, 7.0f / 16.0f, 7.0f / 16.0f), SpriteFactory::instance()->get("corner_bl"), 1);
	nestedmenu->_menuCorners[3] = new RenderableObject(nestedmenu, RectF(nestedmenu->itemAt(0)->rect().tl().x - 5.0f / 16.0f + nestedmenu->itemAt(0)->text().length() * 0.58f, nestedmenu->itemAt(0)->rect().tl().y - 5.0f / 16.0f + 0.7f, 7.0f / 16.0f, 7.0f / 16.0f), SpriteFactory::instance()->get("corner_br"), 1);

	return nestedmenu;
}

Menu* Menu::videoMenu()
{
	Menu* nestedmenu = new Menu({ 5, 3.5f }, 15, 0, true, true);
	nestedmenu->_menuBackground = new RenderableObject(nestedmenu, RectF(5, 2, 15, 10), SpriteFactory::instance()->get("pause_menu"), 0);
	new RenderableObject(nestedmenu, RectF(11, 2.5f, 4.5f, 1), SpriteFactory::instance()->getText("-VIDEO-", { 0.55f, 0.55f }, 0, ' ', true, 56, 192, 252), 1);
	RenderableObject* screen = new RenderableObject(nestedmenu, RectF(14, 5, 4.5f, 1), SpriteFactory::instance()->getText("OFF", {0.55f, 0.55f}, 0, ' ', true), 1);
	RenderableObject* vsync = new RenderableObject(nestedmenu, RectF(14, 6, 4.5f, 1), SpriteFactory::instance()->getText("DISABLED", { 0.55f, 0.55f }, 0, ' ', true), 1);


	nestedmenu->addItem("BACK", []()
		{
			Game::instance()->popSceneLater();
			Audio::instance()->resumeMusic();
		}, 1.0f);

	nestedmenu->addItem("FULLSCREEN", [nestedmenu, screen]()
		{
			if (nestedmenu->_screenMode == 0)
			{
				Game::instance()->window()->setScreenMode(0);
				screen->setSprite(SpriteFactory::instance()->getText("OFF", { 0.55f, 0.55f }, 0, ' ', true));
			}
			else if (nestedmenu->_screenMode == 1)
			{
				Game::instance()->window()->setScreenMode(1);
				screen->setSprite(SpriteFactory::instance()->getText("NO BORDER", { 0.55f, 0.55f }, 0, ' ', true));
			}
			else if (nestedmenu->_screenMode == 2)
			{
				Game::instance()->window()->setScreenMode(2);
				screen->setSprite(SpriteFactory::instance()->getText("ON", { 0.55f, 0.55f }, 0, ' ', true));
			}
				
		}, 1.0f);
	nestedmenu->addItem("VSYNC", [nestedmenu, vsync]()
		{
			if (nestedmenu->_vsync)
			{
				Game::instance()->window()->setVsync(true);
				vsync->setSprite(SpriteFactory::instance()->getText("ENABLED", { 0.55f, 0.55f }, 0, ' ', true));
			}
			else
			{
				Game::instance()->window()->setVsync(false);
				vsync->setSprite(SpriteFactory::instance()->getText("DISABLED", { 0.55f, 0.55f }, 0, ' ', true));
			}
		}, 1.0f);


	nestedmenu->_menuCorners[0] = new RenderableObject(nestedmenu, RectF(nestedmenu->itemAt(0)->rect().tl().x - 5.0f / 16.0f, nestedmenu->itemAt(0)->rect().tl().y - 5.0f / 16.0f, 7.0f / 16.0f, 7.0f / 16.0f), SpriteFactory::instance()->get("corner_tl"), 1);
	nestedmenu->_menuCorners[1] = new RenderableObject(nestedmenu, RectF(nestedmenu->itemAt(0)->rect().tl().x - 5.0f / 16.0f + nestedmenu->itemAt(0)->text().length() * 0.58f, nestedmenu->itemAt(0)->rect().tl().y - 5.0f / 16.0f, 7.0f / 16.0f, 7.0f / 16.0f), SpriteFactory::instance()->get("corner_tr"), 1);
	nestedmenu->_menuCorners[2] = new RenderableObject(nestedmenu, RectF(nestedmenu->itemAt(0)->rect().tl().x - 5.0f / 16.0f, nestedmenu->itemAt(0)->rect().tl().y - 5.0f / 16.0f + 0.7f, 7.0f / 16.0f, 7.0f / 16.0f), SpriteFactory::instance()->get("corner_bl"), 1);
	nestedmenu->_menuCorners[3] = new RenderableObject(nestedmenu, RectF(nestedmenu->itemAt(0)->rect().tl().x - 5.0f / 16.0f + nestedmenu->itemAt(0)->text().length() * 0.58f, nestedmenu->itemAt(0)->rect().tl().y - 5.0f / 16.0f + 0.7f, 7.0f / 16.0f, 7.0f / 16.0f), SpriteFactory::instance()->get("corner_br"), 1);

	return nestedmenu;
}