#include "BreakableObject.h"
#include "Knight.h"
#include "Scene.h"
#include "SpriteFactory.h"
#include "AnimatedSprite.h"
#include "shovel.h"
#include "Gems.h"
#include "Bubble.h"
#include "Audio.h"

using namespace agp;

Platter::Platter(Scene* scene, const RotatedRectF& rect, Sprite* sprite, int layer)
    : StaticObject(scene, rect, sprite, layer)
{
    _sprite = SpriteFactory::instance()->get("platter");
    _compenetrable = true;
    _layer = 1;
}
bool Platter::collision(CollidableObject* other, bool began, Direction)
{
    Shovel* shovel = dynamic_cast<Shovel*>(other);
    if (began && shovel) {
        Audio::instance()->playSound("food_tray", 0);

        printf("collision detected \n");
        Knight* knight = shovel->knight();

        if (!knight || !knight->isAttacking() || knight->isMidAirAttacking())
            return false;

        spawnplatter();
        spawnchicken();
        _scene->killObject(this);

        return true;
    }
    return false;
}


bool Platter::spawnplatter()
{
    PointF pos = _rect.pos;
    float offsetX = 1.f;
    float velY = -100.f;

    Sprite* platterRight = SpriteFactory::instance()->get("platter_right");
    Sprite* platterLeft = SpriteFactory::instance()->get("platter_left");

    if (!platterRight || !platterLeft) return false;

    auto* first = new DynamicObject(_scene, { pos.x + offsetX, pos.y, 1.f, 1.f }, platterRight);
    auto* second = new DynamicObject(_scene, { pos.x - offsetX, pos.y, 1.f, 1.f }, platterLeft);

    if (!first || !second) return false;

    first->SetUnCollidable(first);
    second->SetUnCollidable(second);

    first->setVel(5.f, velY);
    second->setVel(-5.f, velY);

    _scene->newObject(first);
    _scene->setVisible(first);

    _scene->newObject(second);
    _scene->setVisible(second);

    return true;
}

bool Platter::spawnchicken()
{
    if (chicken_spawned) {
        chicken_spawned = false;
        return true;
    }

    chicken_spawned = true;
    PointF pos = _rect.pos;

    new Chicken(_scene, pos);
    return true;
}


