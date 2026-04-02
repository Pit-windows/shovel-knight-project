#include "BreakableObject.h"
#include "Knight.h"
#include "Scene.h"
#include "SpriteFactory.h"
#include "AnimatedSprite.h"
#include "shovel.h"
#include "Gems.h"
#include <GameScene.h>
#include <iostream>
#include "Audio.h"

using namespace agp;

BreakableObject::BreakableObject(Scene* scene, const RotatedRectF& rect, Sprite* sprite, int layer)
    : StaticObject(scene, rect, sprite, layer), _destroying(false), _hasNearbyBlock(false)
{
    _cols = std::round(_rect.size.x);
    _rows = std::round(_rect.size.y);
    _layer = 1;

    if (_cols == 1 && _rows == 1) {
        _sprite = SpriteFactory::instance()->get("block_small");
        _sprites["bloc"] = SpriteFactory::instance()->get("block_small_animated");
    }
    else if (_cols == 2 && _rows == 2) {
        _sprite = SpriteFactory::instance()->get("block1");
        _sprites["bloc"] = SpriteFactory::instance()->get("block_animated");
    }
}

bool BreakableObject::collision(CollidableObject* other, bool began, Direction fromDir)
{
    if (!began || _destroying || !dynamic_cast<Shovel*>(other)) return false;

    Shovel* shovel = static_cast<Shovel*>(other);
    Knight* knight = shovel->knight();

    if (shovel)
    {
        if ((knight->isMidAirAttacking() && fromDir == Direction::UP) || knight->isAttacking())
        {
            if (knight->isMidAirAttacking()) {
                knight->midairImpulse();
                knight->shovel()->spawnMidairPoof(); // Sposta la logica del poof nella shovel
            }

            _destroying = true;

            // Controllo blocchi vicini
            RectF zone = {
                _rect.pos.x - 1.0f,
                _rect.pos.y - 1.0f,
                _rect.size.x + 2.0f,
                _rect.size.y + 2.0f
            };

            for (Object* obj : _scene->objects()) {
                if (obj == this) continue;

                BreakableObject* nearby = dynamic_cast<BreakableObject*>(obj);
                if (nearby && zone.intersects(nearby->rect())) {
                    _hasNearbyBlock = true;
                    nearby->_hasNearbyBlock = true;
                }
            }

            if (!_sprite || _sprite != _sprites["bloc"])
                _sprite = _sprites["bloc"];

            AnimatedSprite* animSprite = dynamic_cast<AnimatedSprite*>(_sprite);
            if (!animSprite) return false;

            animSprite->setPaused(false);
            if (animSprite->FPS() < 30)
                animSprite->setFPS((_cols == 2 && _rows == 2) ? animSprite->FPS() * 2 : animSprite->FPS());

            if (shouldSpawnGem()) {
                Sprite* destroySprite = SpriteFactory::instance()->get("block_destroyed");
                if (destroySprite) {
                    AnimatedSprite* destroyAnim = dynamic_cast<AnimatedSprite*>(destroySprite);
                    if (destroyAnim) {
                        destroyAnim->setPaused(false);
                        if (destroyAnim->FPS() < 30)
                            destroyAnim->setFPS((_cols == 2 && _rows == 2) ? destroyAnim->FPS() * 2 : destroyAnim->FPS());

                        StaticObject* effect = new StaticObject(_scene, _rect, destroyAnim, _layer);
                        effect->setFit(true);
                        _scene->newObject(effect);

                        float effectTime = std::max(0.05f, destroyAnim->duration() * 0.8f);

                        _scene->schedule("de_" + std::to_string(reinterpret_cast<std::uintptr_t>(effect)), effectTime, [effect]() {
                            effect->scene()->killObject(effect);
                            Audio::instance()->playSound("dirtblock_money", 0);
                            });
                    }
                }
            }

            float destroyTime = std::max(0.05f, animSprite->duration() * 0.8f);

            _scene->schedule("db_" + std::to_string(reinterpret_cast<std::uintptr_t>(this)), destroyTime, [this]() {
                _scene->killObject(this);
                Audio::instance()->playSound("dirtblock_break", 0);
                spawnGem();
                });
        }
    }

    return true;
}

bool BreakableObject::shouldSpawnGem()
{
    return !_hasNearbyBlock;
}

bool BreakableObject::spawnGem()
{
    if (gem_spawned) {
        gem_spawned = false;
        return true;
    }

    if (_hasNearbyBlock) return false;

    gem_spawned = true;
    int gemId = 1 + (std::rand() % 5);
    new Gem(_scene, _rect.pos, gemId, 0.f, GemSpawnStyle::PopUp);

    return true;
}
