#include "shovel.h"
#include "Knight.h"
#include "Scene.h"
#include "AnimatedSprite.h"
#include "Enemy.h"
#include "BreakableObject.h"
#include "SpriteFactory.h"
#include "Bubble.h"
#include"Gems.h"

using namespace agp;

Shovel::Shovel(Knight* knight)
    : DynamicObject(knight->scene(), RectF(knight->pos().x, knight->pos().y, 2, 2), nullptr, knight->layer() + 1)
{
    _knight = knight;
    _facingDir = _knight->facingDir();
    _yGravityForce = 0;
    _CCD = false;
    _midairAttack = false;

    _spawnFlip = (_knight->facingDir() == Direction::LEFT)
        ? SDL_FLIP_HORIZONTAL
        : SDL_FLIP_NONE;
}

void Shovel::update(float dt)
{
    _facingDir = _knight->facingDir();
    _angle = 0;
    _flip = (_facingDir == Direction::LEFT) ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE;

    if (!_knight->isMidAirAttacking())
    {
        _midairAttack = false;
        if (_knight->isAttacking())
        {
            _rect.pos = (_spawnFlip == SDL_FLIP_HORIZONTAL)
                ? _knight->pos() + PointF(-2.0f, 0.0f)
                : _knight->pos();
            shovelCollider();
            _flip = _spawnFlip;
        }
    }
    else
    {
        _midairAttack = true;
        _rect.pos = _knight->sceneCollider().pos;
        midairShovelCollider();
    }

    AnimatedSprite* animSprite = dynamic_cast<AnimatedSprite*>(_sprite);
    if (animSprite)
    {
        float tparam = 1 - 2 * std::fabs(animSprite->currentTime() - 0.5f);

        if (_facingDir == Direction::RIGHT)
        {
            _collider.adjust(0.5f, std::min(0.1f + tparam, 0.9f), std::min(-1.5f + tparam * 2, -0.2f), std::max(-tparam - 0.1f, -0.9f));
        }
        else
        {
            _collider.adjust(std::max(1.5f - tparam * 2, 0.2f), std::min(0.1f + tparam, 0.9f), -0.5f, std::max(-tparam - 0.1f, -0.9f));
        }
    }

    DynamicObject::update(dt);
}

bool Shovel::collidableWith(CollidableObject* obj)
{
    return dynamic_cast<BreakableObject*>(obj)
        || dynamic_cast<BreakableGround*>(obj)
        || dynamic_cast<Chest*>(obj)
        || dynamic_cast<BreakableBigBlock*>(obj)
        || dynamic_cast<Platter*>(obj)
        || dynamic_cast<Enemy*>(obj)
        || dynamic_cast<Bubble*>(obj)
        || dynamic_cast<DynamicObject*>(obj);
}

bool Shovel::collisionEnemy(CollidableObject* with, bool begin, Direction fromDir)
{
    Enemy* enemy = dynamic_cast<Enemy*>(with);
    if (enemy)
    {
        if (_midairAttack)
        {
            std::cout << "enemy";
            _knight->velAdd(Vec2Df(0, -10.0f));
            spawnMidairPoof();
        }
        enemy->smash();
    }
    return true;
}

bool Shovel::collision(CollidableObject* with, bool began, Direction dir)
{
    if (!began) return false;


    DynamicObject* dyn = dynamic_cast<DynamicObject*>(with);
    if (dyn && dyn->isBreakable && !dyn->ignoreShovelCollision)
    {
        spawnFragments(dyn->scene(), dyn->pos());
        _scene->killObject(dyn);
        Knight* player = nullptr;
        for (auto* obj : _scene->objects()) {
            player = dynamic_cast<Knight*>(obj);
            if (player) break;
        }

        float lastVelX = player ? player->_xLastNonZeroVel : 0.f;
        int gemId = rand()%5;
        PointF pos = { _rect.pos.x + (rand() % 10 - 5) * 0.1f, _rect.pos.y + (rand() % 10 - 5) * 0.1f };
        Gem *gem =new Gem(_scene, pos, gemId, lastVelX, GemSpawnStyle::Default);
        return true;
    }

    return false;
}

void Shovel::spawnFragments(Scene* scene, PointF pos)
{
    float offsetX = 1.f;
    float velX = 5.f;
    float velY = -100.f;
    Sprite* sprite = SpriteFactory::instance()->get("gravity_ball");

    for (int i = -2; i < 2; i += 2)
    {
        DynamicObject* frag = new DynamicObject(scene, { pos.x + i * offsetX, pos.y, 0.3f, 0.3f }, sprite);
        frag->SetUnCollidable(frag);
        frag->setVel(i * velX / 2, velY);
        scene->newObject(frag);
        scene->setVisible(frag);
    }
}

void Shovel::spawnMidairPoof()
{
    float animationDuration = 0.3f;

    // Posizione esatta della pala con poof più basso
    RectF poofRect = {
        _rect.pos.x,
        _rect.pos.y,
        0.5f,
        0.5f
    };

    // Abbassiamo ulteriormente il poof
    poofRect.pos.y += 1.5f;  // puoi aumentare questo valore se vuoi ancora più in basso

    StaticObject* poof = new StaticObject(_scene, poofRect, SpriteFactory::instance()->get("dead_midair_poof"), _layer);
    poof->setFit(false);
    poof->SetUnCollidable(poof);
    _scene->newObject(poof);

    _scene->schedule("poof_" + std::to_string(reinterpret_cast<std::uintptr_t>(poof)), animationDuration, [poof]() {
        poof->scene()->killObject(poof);
        });
}
