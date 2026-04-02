#include "Gems.h"
#include "Knight.h"
#include "SpriteFactory.h"
#include "HUD.h"
#include "PlatformerGame.h"
#include "Scene.h"
#include "Audio.h"

using namespace agp;

Chicken::Chicken(Scene* scene, const PointF& pos)
    : DynamicObject(scene, { pos.x, pos.y, 1.f, 1.f }, nullptr),
    timeSinceSpawn(0.f), collectDelayTime(0.05f), collected(false)
{
    _sprite = SpriteFactory::instance()->get("chicken");
    setVel(0.f, -1000.f);
    _compenetrable = true;
    _fit = false;
    _layer = 3;
    scene->newObject(this);
    scene->setVisible(this);
}

bool Chicken::collision(CollidableObject* other, bool began, Direction)
{
    if (!began || collected || timeSinceSpawn < collectDelayTime) return false;

    Knight* knight = dynamic_cast<Knight*>(other);
    if (!knight) return false;
    Audio::instance()->playSound("food", 0);
    collected = true;

    if (PlatformerGame* game = dynamic_cast<PlatformerGame*>(agp::Game::instance())) {
        if (HUD* hud = game->hud())
            hud->healthGain(1); 
    }

    scene()->killObject(this);
    return false;
}

void Chicken::update(float deltaTime)
{
    DynamicObject::update(deltaTime);
    timeSinceSpawn += deltaTime;
}
