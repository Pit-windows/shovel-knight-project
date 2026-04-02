
#include "Dozedrake.h"
#include "SpriteFactory.h"
#include "AnimatedSprite.h"
#include "Scene.h"
#include "Knight.h"
#include "PlatformerGame.h"
#include "HUD.h"
#include "Bubble.h"
#include "shovel.h"
#include "Gems.h"
#include "Audio.h"

using namespace agp;

Dozedrake::Dozedrake(Scene* scene, const PointF& pos)
    : Enemy(scene, RectF(pos.x, pos.y, 9.f, 5.f), nullptr), _canBeHit(true)
{
    _fit = false;
    _flip = SDL_FLIP_HORIZONTAL;
    _dead = false;
    _layer = 1;
    _compenetrable = true;
    _activated = false;
    _activationDistance = 15.0f;
    _position = 0;
    _comingFromLeft = false;

    RectF bodyRect(pos.x + 3.0f, pos.y, 6.f, 5.f);
    RectF headRect(pos.x, pos.y + 3.0f, 3.f, 2.f);

    _head = new DozedrakeHead(scene, headRect, this);
    _body = new DozedrakeBody(scene, bodyRect, this);

    scene->newObject(_body);
    scene->newObject(_head);

    _sprites["stand"] = SpriteFactory::instance()->get("Dozedrake_standing");
    _sprites["walk_foreward"] = SpriteFactory::instance()->get("Dozedrake_walk_forward");
    _sprites["dying"] = SpriteFactory::instance()->get("Dozedrake_walk_backward");
    _sprites["wait"] = SpriteFactory::instance()->get("Dozedrake_waiting");
    _sprites["died"] = SpriteFactory::instance()->get("Dozedrake_dies");
    _sprites["spawn"] = SpriteFactory::instance()->get("Dozedrake_spawn");
    initial_position=_rect.pos;
    _sprite = _sprites["stand"];
}

bool Dozedrake::spawnBubbleLaunched()
{
    for (int j = 0; j < 3; j++) {
        _scene->schedule("y_" + std::to_string(j), 0.1f + j * 0.15f, [this, j]() {
            PointF pos = _head->rect().pos;
            float offsetX = (j == 1 ? +1.f : (j == 2 ? -1.f : 0.f));
            float offsetY = (j == 0 ? -0.3f : (j == 2 ? 0.5f : 0.f));

            Audio::instance()->playSound("bubbleblock_dissolve", 0);

            auto* bubble = new Bubble(_scene, RectF(pos.x + offsetX, pos.y, 1.7f, 1.7f), nullptr, BubbleType::Launched);
            bubble->setVel(-7.f, offsetY);
            bubble->setGravityToZero(bubble);
            _scene->newObject(bubble);
            _scene->setVisible(bubble);
        });
    }
    return true;
}




void Dozedrake::die()
{
    if (_dead) return;

    _dead = true;
    _sprite->setColor({ 255, 32, 32, 255 });

    _canBeHit = false;
    Hit = true;
    _scene->killObject(_head);
    _scene->killObject(_body);

    std::vector<PointF> explosionOffsets = {
        {1.f, 1.f}, {4.f, 2.f}, {2.f, 3.f}, {6.f, 1.f}, {3.f, 0.f}
    };

    float baseDelay = 0.2f;
    for (size_t i = 0; i < explosionOffsets.size(); ++i) {
        float delay = i * baseDelay;
        _scene->schedule("ds_explosion_" + std::to_string(i), delay, [this, i, offset = explosionOffsets[i]]() {
            PointF pos = _rect.pos;
            RectF animRect(pos.x + offset.x, pos.y + offset.y, 1.0f, 1.0f);
            AnimatedSprite* explosion = dynamic_cast<AnimatedSprite*>(SpriteFactory::instance()->get("explosionSmall"));
            if (explosion) {
                explosion->setFPS(10.f);
                explosion->reset();
                StaticObject* explosionObj = new StaticObject(_scene, animRect, explosion);
                _scene->newObject(explosionObj);
                _scene->schedule("ds_explosion_kill_" + std::to_string(i), 0.4f, [this, explosionObj]() {
                    _scene->killObject(explosionObj);
                    });
            }
            });
    }

    float totalDelay = explosionOffsets.size() * baseDelay + 1.0f;
    Audio::instance()->playSound("dragon_die", 0);
    _scene->schedule("ds_cleanup", totalDelay, [this]() {
        PointF pos = _rect.pos;
        Gem* gem = new Gem(_scene, { pos.x + 3.0f, pos.y }, 3, 0.f, GemSpawnStyle::Dragon);
        _scene->newObject(gem);
        _scene->setVisible(gem);
        _scene->killObject(this);

        RectF finalAnimRect(pos.x + 3.0f, pos.y, 2.0f, 2.0f);
        AnimatedSprite* finalExplosion = dynamic_cast<AnimatedSprite*>(SpriteFactory::instance()->get("explosionSmall"));
        if (finalExplosion) {
            finalExplosion->setFPS(8.f);
            finalExplosion->reset();
            StaticObject* finalExplosionObj = new StaticObject(_scene, finalAnimRect, finalExplosion);
            _scene->newObject(finalExplosionObj);

            finalExplosionObj->SetCompenetrable(finalExplosionObj);
            Scene* scene1 = _scene;

            scene1->schedule("ds_final_explosion_kill_", 0.5f, [finalExplosionObj, scene1]() {
                if (finalExplosionObj)
                {
                    scene1->killObject(finalExplosionObj);
                }
                });
        }
        });
}

void Dozedrake::onHeadHit(CollidableObject* other)
{
    if (_dead) return;

    Shovel* shovel = dynamic_cast<Shovel*>(other);
    if (shovel) {
        Knight* knight = shovel->knight();
        if (knight->isMidAirAttacking()) {
            knight->midairImpulse();
            shovel->spawnMidairPoof();
            if (_state == DozedrakeState::Walking || _state == DozedrakeState::WalkingBackward)
            {
            }

            if (_state != DozedrakeState::Walking && _state != DozedrakeState::WalkingBackward)
            {
                _walkTimer=0.f;
                if (_position == 2)
                {
                    _comingFromLeft = true;
                }
                if (_position == 1)
                {
                    if (_lastPosition == 2)
                    {
                        _comingFromLeft = true;
                    }
                    else
                    {
                        _comingFromLeft = false;
                    }

                }
                _state = DozedrakeState::Spawning;
            }
           
        }
        else if (knight->isAttacking())
        {
            _walkTimer = 0.f;
            if (_state != DozedrakeState::Walking && _state != DozedrakeState::WalkingBackward)
            {
                _comingFromLeft = true;
                _state = DozedrakeState::Spawning;
                _isAttacking = true;
            }
        }
        else {
            // Se il knight NON sta attaccando o midair attaccando --> SUBISCE danno
            knight->hurt();
        }

        if (knight && !Hit && _canBeHit) {
            Audio::instance()->playSound("dragon_shoot", 0);
            
            _canBeHit = false;
            auto* game = dynamic_cast<PlatformerGame*>(Game::instance());
            if (game && game->hud()) {
                game->hud()->bossDamage();
            }
            
            std::vector<SDL_Color> flashColors = {
                {255, 64, 64, 255}, {255, 128, 128, 255}, {255, 192, 192, 255},
                {255, 255, 255, 255}, {255, 192, 192, 255}, {255, 128, 128, 255},
                {255, 64, 64, 255}
            };
            
            for (int i = 0; i < 7; ++i) {
                _scene->schedule("hit_flash_" + std::to_string(i), i * 0.09f, [this, color = flashColors[i]]() {
                    if (!_dead && _sprite) _sprite->setColor(color);
                });
            }
            
            _scene->schedule("reset_hit", 7 * 0.09f, [this]() {
                if (!_dead && _sprite) _sprite->resetColor();
                Hit = false;
                _canBeHit = true;
            });
        }
        
    }
}

void Dozedrake::onBodyHit(CollidableObject* other)
{
    if (_dead) return;

    Shovel* shovel = dynamic_cast<Shovel*>(other);
    if (shovel) {
        Knight* knight = shovel->knight();
        if (knight->isMidAirAttacking()) {
            knight->midairImpulse();
            shovel->spawnMidairPoof();
        }
        else {
            // Se il knight NON sta attaccando o midair attaccando --> SUBISCE danno
            knight->hurt();
        }
    }
    
}

void Dozedrake::update(float dt)
{
    Enemy::update(dt);
    if (!_head || !_body) return;


    PointF pos = _rect.pos;
    if (!_dead) {
        _body->setPos({ pos.x + 3.0f, pos.y });
        _head->setPos({ pos.x, pos.y + 3.0f });
    }
    for (auto obj : _scene->objects()) {
        Knight* knight = dynamic_cast<Knight*>(obj);
        if (knight) {
            RectF knightRect = knight->rect();
            RectF headRect = _head->rect();
            RectF bodyRect = _body->rect();

            bool overlapsXHead = (knightRect.pos.x + knightRect.size.x > headRect.pos.x) && (knightRect.pos.x < headRect.pos.x + headRect.size.x);
            bool overlapsXBody = (knightRect.pos.x + knightRect.size.x > bodyRect.pos.x) && (knightRect.pos.x < bodyRect.pos.x + bodyRect.size.x);

            bool closeYHead = (knightRect.pos.y + knightRect.size.y > headRect.pos.y - 0.2f) && (knightRect.pos.y < headRect.pos.y + headRect.size.y + 0.2f);
            bool closeYBody = (knightRect.pos.y + knightRect.size.y > bodyRect.pos.y - 0.2f) && (knightRect.pos.y < bodyRect.pos.y + bodyRect.size.y + 0.2f);

            if ((overlapsXHead && closeYHead) || (overlapsXBody && closeYBody)) {
                if (!knight->isInvincible()) {
                    knight->hurt();
                }
            }
        }
    }

    bool isAgainstWall = isAgainstTerrain();

    // Sempre controlla la distanza dal Knight
    bool knightInRange = false;

    for (auto obj : _scene->objects()) {
            Knight* knight = dynamic_cast<Knight*>(obj);
            if (knight) {
                // Calcola la distanza orizzontale
                float dx = std::abs(knight->rect().pos.x - _rect.pos.x);
                // Calcola la distanza verticale
                float dy = std::abs(knight->rect().pos.y - _rect.pos.y);

                // Verifica se il Knight è dentro una certa distanza orizzontale e verticale
                knightInRange = (dx <= _activationDistance) && (dy <= _activationDistance/2);

                if (!_activated && knightInRange) {
                    _activated = true;
                    if (!_hudTrack) {
                            dynamic_cast<PlatformerGame*>(Game::instance())->hud()->setBossFull(this);
                            _hudTrack = true;
                        }
                }
                break;
            }
        }

    if (_activated && !knightInRange) {
        _activated = false;
        _state = DozedrakeState::Idle;
        _sprite = _sprites["stand"];
        _position = 0;
        _walkTimer = 0.f;
        _spawnTimer = 0.f;
        _walkCycleCount = 0;
        _isMoving = false;
        _rect.pos=initial_position;
        dynamic_cast<PlatformerGame*>(Game::instance())->hud()->setBossZero(this);
        return;
    }

    // Se non attivato, esci
    if (!_activated) return;

    if (_dead) return;

    


    static const float WALK_DURATION = 0.8f;
    static const float WAIT_DURATION = 0.8f;
    static const float SPAWN_DURATION = 0.5f;

    switch (_state)
    {
        case DozedrakeState::Idle:
            _state = DozedrakeState::Standing;
            _walkTimer = 0.f;
            _spawnTimer = 0.f;
            _walkCycleCount = 0;
            _standTimer = 0.f;
            _hasSpawned = false;
            break;
            
        case DozedrakeState::Standing:
            _standTimer += dt;
            if (_standTimer <= WAIT_DURATION)
            {
                _sprite = _sprites["stand"];
            }
            else
            {
                _spawnTimer = 0.f;
                _standTimer = 0.f;
                _walkTimer = 0.f;
                _hasSpawned = false;
                _state = DozedrakeState::Spawning;
            }
            break;
            
        case DozedrakeState::Spawning:
            _spawnTimer += dt;
            if (_position == 2 && !_comingFromLeft)
            {
                if (_spawnTimer <= SPAWN_DURATION)
                {
                    if (!_hasSpawned)
                    {
                        spawnBubbleLaunched();
                    }
                    _hasSpawned = true;
                    _sprite = _sprites["spawn"];
                    _sprite->resetColor();
                    
                }
                else
                {
                    _standTimer = 0.f;
                    _spawnTimer = 0.f;
                    _walkTimer = 0.f;
                    _state = DozedrakeState::Standing;
                }
            }
            if (_position < 2 && !_comingFromLeft)
            {
                if (_spawnTimer <= SPAWN_DURATION)
                {
                    if (!_hasSpawned)
                    {
                        spawnBubbleLaunched();
                    }
                    _hasSpawned = true;
                    
                    _sprite = _sprites["spawn"];
                    _sprite->resetColor();
                    
                }
                else
                {
                    _standTimer = 0.f;
                    _spawnTimer = 0.f;
                    _walkTimer = 0.f;
                    _state = DozedrakeState::Walking;
                }
            }
            if (_position == 2 && _comingFromLeft)
            {
                if (_spawnTimer <= SPAWN_DURATION)
                {
                    if (!_hasSpawned)
                    {
                        spawnBubbleLaunched();
                    }
                    _hasSpawned = true;
                    _sprite = _sprites["spawn"];
                    _sprite->resetColor();
                    
                }
                else
                {
                    _standTimer = 0.f;
                    _spawnTimer = 0.f;
                    _walkTimer = 0.f;
                    _state = DozedrakeState::WalkingBackward;
                    if(_isAttacking)
                    {
                        _comingFromLeft = false;
                    }
                    else
                    {
                        _comingFromLeft = false;
                    }
                    
                }
            }
            if ((_position == 1 || _position==0) && _comingFromLeft)
            {
                if (_spawnTimer <= SPAWN_DURATION)
                {
                    if (!_hasSpawned)
                    {
                        spawnBubbleLaunched();
                    }
                    _hasSpawned = true;
                    _sprite = _sprites["spawn"];
                    _sprite->resetColor();
                    
                }
                else
                {
                    _standTimer = 0.f;
                    _spawnTimer = 0.f;
                    _walkTimer = 0.f;
                    _state = DozedrakeState::WalkingBackward;
                    if (_isAttacking)
                    {
                        _comingFromLeft = false;
                    }
                    else
                    {
                        _comingFromLeft = false;
                    }
                }
            }
            break;
            
        case DozedrakeState::Walking:
            _walkTimer += dt;
            _rect.pos.x += _walkSpeed * dt;
            if (_walkTimer <= WALK_DURATION)
            {
                _sprite = _sprites["walk_foreward"];
            }
            else
            {
                _lastPosition = _position;
                if (_position == 0) _position = 1;
                else if (_position == 1) _position = 2;
                _spawnTimer = 0.f;
                _standTimer = 0.f;
                _walkTimer = 0.f;
                _hasSpawned = false;
                _state = DozedrakeState::Standing;
            }
            break;
            
        case DozedrakeState::WalkingBackward:
            
            _walkTimer += dt;
            if(!isAgainstWall)
            {
                if(_position==0)
                {
                    _rect.pos.x += 0.f;
                }
                else
                {
                    _rect.pos.x -= _walkSpeed * dt;
                }
                if (_walkTimer <= WALK_DURATION)
                {
                    _sprite = _sprites["dying"];
                }
                else
                {
                    _lastPosition = _position;
                    if (_position == 2) _position = 1;
                    else if (_position == 1 ) _position = 0;
                    _spawnTimer = 0.f;
                    _standTimer = 0.f;
                    _walkTimer = 0.f;
                    _hasSpawned = false;
                    _state = DozedrakeState::Standing;
                }
                break;
            }
            if(isAgainstWall)
            {
                if (_walkTimer <= WALK_DURATION)
                {
                    _sprite = _sprites["dying"];
                }
                else{
                    _position=0;
                    _spawnTimer = 0.f;
                    _standTimer = 0.f;
                    _walkTimer = 0.f;
                    _hasSpawned = false;
                    _state = DozedrakeState::Standing;
                }
               
            }
            
        



    }
}

DozedrakeHead::DozedrakeHead(Scene* scene, const RectF& rect, Dozedrake* parent)
    : DynamicObject(scene, rect, nullptr, 3), _parent(parent) {
}

bool DozedrakeHead::collision(CollidableObject* other, bool began, Direction)
{
    if (_parent) _parent->onHeadHit(other);
    return true;
}

DozedrakeBody::DozedrakeBody(Scene* scene, const RectF& rect, Dozedrake* parent)
    : DynamicObject(scene, rect, nullptr), _parent(parent) {
}

bool DozedrakeBody::collision(CollidableObject* other, bool began, Direction)
{
    if (_parent) _parent->onBodyHit(other);
    return true;
}
bool Dozedrake::isAgainstTerrain()
{
    PointF pos = _rect.pos;
    float width = 0.1f;
    float height = _rect.size.y;

    RectF rightRay(pos.x + _rect.size.x, pos.y, width, height);

    for (auto obj : _scene->objects()) {
        if (obj == this) continue; 

        StaticObject* s = dynamic_cast<StaticObject*>(obj);
        if (s != nullptr && s->rect().intersects(rightRay)) {
            return true;
        }
    }

    return false;
}
