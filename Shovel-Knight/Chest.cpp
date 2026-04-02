#include "knight.h"
#include "Scene.h"
#include "SpriteFactory.h"
#include "AnimatedSprite.h"
#include "Gems.h"
#include "shovel.h"
#include "CollidableObject.h"
#include "BreakableObject.h"
#include "DynamicObject.h"
#include "Audio.h"

using namespace agp;

Chest::Chest(Scene* scene, const RotatedRectF& rect, Sprite* sprite, int layer)
    : StaticObject(scene, rect, nullptr, layer), _opened(false), _gemSpawned(false)
{
    _sprite = SpriteFactory::instance()->get("chest_closed");
    _compenetrable = true;
    _canSearch = false;
    _expectedAttackDir = Direction::LEFT;
    _layer = 1;

}

void Chest::update(float deltaTime)
{
    StaticObject::update(deltaTime);

    if (_opened && !_gemSpawned && _knight && _knight->isSearching()) {
        PointF knightPos = _knight->pos();
        float targetX = _rect.pos.x; 

       
        float moveSpeed = 5.0f;

          if (fabs(knightPos.x - targetX) > 0.1f) {
            
            float newX = knightPos.x + ((targetX > knightPos.x) ? moveSpeed * deltaTime : -moveSpeed * deltaTime);
            _knight->setPos({ newX, knightPos.y });
        }
        else {
            _knight->setPos({ targetX, knightPos.y });

            spawnGem();
            _gemSpawned = true;
        }
    }
}



bool Chest::collision(CollidableObject* other, bool began, Direction dir)
{
    if (began && dynamic_cast<Shovel*>(other)) {
        Shovel* shovel = dynamic_cast<Shovel*>(other);
        if (!shovel) return false;

        Knight* knight = shovel->knight();
        if (!knight) return false;


        if (knight->isMidAirAttacking()) {
            return true;
        }

        if (knight->isAttacking() && !_opened) {
            // Blocca apertura se arriva dal lato sbagliato
            if (dir != _expectedAttackDir)
            {
                if (getFlip() == SDL_FLIP_NONE)
                {
                    return false; 
                }
                else if (getFlip() == SDL_FLIP_HORIZONTAL)
                {
                    if (dir == Direction::RIGHT) 
                    {
                        setFlip(SDL_FLIP_HORIZONTAL);
                    }
                   
                }   
                if (dir == _expectedAttackDir)
                {
                    if (getFlip() == SDL_FLIP_HORIZONTAL)
                    {
                            return false;  
                    }
                }


                
            }

            Audio::instance()->playSound("chest_open", 0);
            _sprite = SpriteFactory::instance()->get("chest_open");
            _opened = true;
            _knight = knight;
            _openDir = dir;
            spawnPadlock();
            _collider = { 0.5, 0, _rect.size.x * 0.5f, _rect.size.y * 0.5f };
        }

    }
    else if (began && dynamic_cast<Knight*>(other) && _opened && !_gemSpawned) {
        Knight* knight = dynamic_cast<Knight*>(other);
        if (knight && !knight->isSearching()) {
            _knight = knight;
            _knight->search();
        }
    }

    return true;
}


bool Chest::spawnGem()
{
    PointF pos = _rect.pos;
    Gem* gem = new Gem(_scene, { pos.x, pos.y - 1.f }, 3, 0.f, GemSpawnStyle::BurstDrop);
    Audio::instance()->playSound("chest_item", 0);
    _scene->newObject(gem);
    _scene->setVisible(gem);
    return true;
}


bool Chest::spawnPadlock()
{
    PointF pos = _rect.pos;
    Sprite* sprite = SpriteFactory::instance()->get("Padlock");

    float offsetY = 1.f;
    float velX = 5.f;

    // Se il colpo arriva da sinistra, padlock vola verso destra
    bool fromLeft = (_openDir == Direction::LEFT);


    float spawnOffsetX = fromLeft ? 1.f : -1.f;
    float spawnVelX = fromLeft ? velX : -velX;

    DynamicObject* piece = new DynamicObject(
        _scene,
        { pos.x + spawnOffsetX, pos.y - offsetY, 1.f, 1.f },
        sprite
    );

    _scene->newObject(piece);
    _scene->setVisible(piece);
    piece->SetUnCollidable(piece);
    piece->setFit(false);

    piece->setVel(spawnVelX, -100.f);

    _scene->schedule("", 0.3f, [piece, spawnVelX]() {
        piece->setVel(spawnVelX * 1.2f, 60.f);
        });

    return true;
}

bool Chest::collidableWith(CollidableObject* obj)
{
    return dynamic_cast<Knight*>(obj);

}