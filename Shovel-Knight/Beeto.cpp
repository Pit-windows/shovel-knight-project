// ----------------------------------------------------------------
// From "Algorithms and Game Programming" in C++ by Alessandro Bria
// Copyright (C) 2024 Alessandro Bria (a.bria@unicas.it).
// All rights reserved.
//
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "Beeto.h"
#include "SpriteFactory.h"
#include "AnimatedSprite.h"
#include "Scene.h"
#include "Gems.h"
#include "PlatformerGameScene.h"
#include "BreakableObject.h"
#include "StaticObject.h"
#include "shovel.h"
#include "Knight.h"

using namespace agp;

Beeto::Beeto(Scene* scene, const PointF& pos)
    : Enemy(scene, RectF(pos.x, pos.y, 1.6f, 1), nullptr)
{
    _fit = false;
    _flip = SDL_FLIP_HORIZONTAL;
    _temp = 0;
    _blockUnder = RectF(0, 0, 0, 0);
    _Dir = Direction::LEFT;

    _xSkiddingForce = 100000;
    _xVelMax = 1.5f;

    _shovel = nullptr;
    _player = nullptr;
    _walking = true;
    _standing = false;
    _dying = false;
    _dead = false;
    _deadFromMidair = false;

    _xLastNonZeroVel = 0;

    _sprites["stand"] = SpriteFactory::instance()->get("beeto_stand");
    _sprites["walk"] = SpriteFactory::instance()->get("beeto_walk");
    _sprites["dying"] = SpriteFactory::instance()->get("beeto_dead");
    _sprites["dead"] = SpriteFactory::instance()->get("dead_poof");

    _sprite = _sprites["stand"];
}

bool Beeto::collision(CollidableObject* with, bool begin, Direction fromDir)
{
    _shovel = dynamic_cast<Shovel*>(with);
    if (_shovel && begin && !(_dying || _dead))
    {
        // Controllo attacco midair
        if (_shovel->knight()->isMidAir())
        {
            _shovel->knight()->midairImpulse();
        }
        dying();
    }

    _player = dynamic_cast<Knight*>(with);
    if (_player && !(_dying || _dead))
    {
        _player->hurt();

        if (!begin)
            _player = nullptr;
    }

    return true;
}

bool Beeto::collidableWith(CollidableObject* obj)
{
    if (dynamic_cast<StaticObject*>(obj) || dynamic_cast<Knight*>(obj))
        return true;
    else return false;
}

void Beeto::update(float dt)
{
    Enemy::update(dt);

    if (!_blockUnder.size.x)
        _blockUnder = _scene->raycastNearest(LineF(_rect.center().x, _rect.bottom(), _rect.center().x, _rect.bottom() + 0.1f), _temp)->rect();

    if (_vel.x < 0)
        _flip = SDL_FLIP_HORIZONTAL;
    else
        _flip = SDL_FLIP_NONE;

    if (_vel.x)
        _xLastNonZeroVel = _vel.x;

    if (_standing)
        _sprite = _sprites["stand"];
    else if (_walking)
        _sprite = _sprites["walk"];
    else if (_dying)
        _sprite = _sprites["dying"];
    else if (_dead)
        _sprite = _sprites["dead"];

    if (_dying)
    {
        _walking = false;
        _standing = false;
        _compenetrable = true;

        if (_deadFromMidair)
        {
            _dying = false;
            _dead = true;

            schedule("beeto_despawn", dynamic_cast<AnimatedSprite*>(_sprites["dead"])->duration(), [this]() {
                _scene->killObject(this);
                });

            // Il poof viene ora gestito da Shovel::spawnMidairPoof()
            // NIENTE poof qui
        }
        else if (grounded())
        {
            setVel(0, 0);
            _dying = false;
            _dead = true;

            schedule("beeto_despawn", dynamic_cast<AnimatedSprite*>(_sprites["dead"])->duration(), [this]() {
                _scene->killObject(this);
                });

            new Gem(_scene, _rect.pos, 2, _xLastNonZeroVel, GemSpawnStyle::Default);
        }
    }
    else if (!_dead)
    {
        if (_rect.left() <= _blockUnder.left() + 0.01f)
            _Dir = Direction::RIGHT;
        else if (_rect.right() >= _blockUnder.right() - 0.01f)
            _Dir = Direction::LEFT;
    }
}

void Beeto::dying()
{
    _dying = true;
    _Dir = Direction::NONE;
    _xVelMax = 8.0f;

    _vel.y = -40.0f;

    if (_shovel->isMidair())
    {
        _vel.x = 0;
        _vel.y = 0;
        _deadFromMidair = true;

        // Usa la shovel per spawnare il midair poof nella posizione corretta
        _shovel->spawnMidairPoof();
    }
    else if (_shovel->sceneCollider().center().x <= this->sceneCollider().center().x)
        _vel.x = 8.0f;
    else
        _vel.x = -8.0f;
}