#include "Bubble.h"
#include "SpriteFactory.h"
#include "Knight.h"
#include "Shovel.h"
#include "Scene.h"
#include <memory>
#include <cmath>
#include "Audio.h"

namespace agp {

    static int s_nextBubbleId = 0;

    Bubble::Bubble(Scene* scene, const RectF& rect, Sprite* sprite, BubbleType type, int layer)
        : DynamicObject(scene, rect, sprite, layer), _type(type)
    {
        _sprite = SpriteFactory::instance()->get("bubble");
        _fit = false;
        _layer = 3;
        _startY = rect.pos.y;
        _startX = rect.pos.x;
        _bubbleRect = rect;

        if (_type == BubbleType::Static) {
            float initialYOffset = 6.5f;
            _bubbleRect.pos.y = _startY + initialYOffset;
            _rect.pos = _bubbleRect.pos;
            _state = BubbleState::Rising;
        }
        else if (_type == BubbleType::Launched) {
            _rect.pos = _bubbleRect.pos;
            _state = BubbleState::MovingLeft;
            setVel(-10.f, 0.f);
            setGravityToZero(this);
        }

        _elapsed = 0.f;
        _destroyed = false;
        _activated = false;
        _riseOscillationTimer = 0.f;

        _id = s_nextBubbleId++;
    }

    bool Bubble::collision(CollidableObject* other, bool began, Direction fromDir)
    {
        if (!began || _destroyed) return false;

        if (Shovel* shovel = dynamic_cast<Shovel*>(other)) {
            Knight* knight = shovel->knight();
            if (knight && knight->isMidAirAttacking()) {
                float knightBottom = knight->rect().pos.y + knight->rect().size.y;
                float bubbleTop = _rect.pos.y;
                knight->midairImpulse();
                shovel->spawnMidairPoof();
                
            }

            destroy();
            return true;
        }

        if (Knight* knight = dynamic_cast<Knight*>(other)) {
            if (_destroyed) return false;
            knight->hurt();
            destroy();
            return true;
        }

        return false;
    }

    void Bubble::update(float dt)
    {
        if (!_activated) {
            for (auto obj : _scene->objects()) {
                Knight* knight = dynamic_cast<Knight*>(obj);
                if (knight) {
                    float knightX = knight->rect().pos.x;
                    if (knightX >= _rect.pos.x - _activationDistance) {
                        _activated = true;
                    }
                    break;
                }
            }

            if (!_activated) return;
        }
        for (auto obj : _scene->objects()) {
            Knight* knight = dynamic_cast<Knight*>(obj);
            if (knight && (this->intersectsRect(knight->rect()) || this->intersectsRect(knight->rect()))) {
                knight->hurt();
                destroy();
                if (knight->isMidAirAttacking()) {
                    continue;
                }
            }
        }

        _elapsed += dt;

        if (_type != BubbleType::Launched) {
            _vel = { 0.f, 0.f };
            _yGravityForce = 0;
        }

        _riseOscillationTimer += dt;

        if (_type == BubbleType::Static) {
            switch (_state) {
            case BubbleState::Rising:
                _rect.pos.y -= _riseSpeed * dt;
                _rect.pos.x += std::sin(_riseOscillationTimer * _riseOscillationSpeed) * _riseOscillationAmplitude * dt;

                if (_rect.pos.y <= _startY) {
                    _rect.pos.y = _startY;
                    _state = BubbleState::MovingLeft;
                    _elapsed = 0.0f;
                }
                break;

                case BubbleState::MovingLeft:
                    _rect.pos.x -= _leftSpeed * dt;
                    if (_elapsed >= _moveLeftDuration)
                    {
                        _state = BubbleState::MovingRight;
                        _elapsed = 0.0f;
                    }
                        _elapsed += dt;
                        break;

                case BubbleState::MovingRight:
                    _rect.pos.x += _leftSpeed * dt;
                    if (_elapsed >= _moveLeftDuration)
                    {
                        _state = BubbleState::MovingLeft;
                        _elapsed = 0.0f;
                    }
                    _elapsed += dt;
                        break;

            default:
                break;
            }
        }
        else if (_type == BubbleType::Launched) {
            switch (_state) {
            case BubbleState::MovingLeft:
                _rect.pos.x += _vel.x * dt * 2.5f;

                if (_elapsed >= 0.3f) {
                    setVel(0.f, -_riseSpeed);
                    _state = BubbleState::RisingSinusoidal;
                }
                break;

            case BubbleState::RisingSinusoidal:
                _rect.pos.y += _vel.y * dt;
                _rect.pos.x += std::sin(_riseOscillationTimer * _riseOscillationSpeed) * _riseOscillationAmplitude * dt;
                break;

            default:
                break;
            }
        }

        DynamicObject::update(dt);
    }

    void Bubble::destroy()
    {
        if (_destroyed) return;

        _destroyed = true;

        _sprite = SpriteFactory::instance()->get("bubble_die");

        float animationDuration = 0.3f;
        auto alreadyKilled = std::make_shared<bool>(false);

        _scene->schedule(strprintf("bubble_kill_%d", _id), animationDuration, [scene = _scene, alreadyKilled, this]() {
            if (*alreadyKilled) return;
            *alreadyKilled = true;
            scene->killObject(this);
            Audio::instance()->playSound("bubble_cork_pop", 0);
        }, 1, false);

        if (_type != BubbleType::Static) return;

        Scene* scene = _scene;
        int id = _id;
        float startX = _startX;
        float startY = _startY;
        float width = _rect.size.x;
        float height = _rect.size.y;

        auto alreadySpawned = std::make_shared<bool>(false);
        std::string schedulerId = strprintf("bubble_respawn_%d", id);

        scene->schedule(schedulerId, 3.0f, [scene, startX, startY, width, height, id, alreadySpawned]() {
            if (*alreadySpawned) return;
            *alreadySpawned = true;

            Sprite* sprite = SpriteFactory::instance()->get("bubble");
            RectF spawnRect(startX, startY, width, height);
            auto newBubble = new Bubble(scene, spawnRect, sprite, BubbleType::Static);
            scene->newObject(newBubble);
        }, 1, false);
    }

    bool Bubble::collidableWith(CollidableObject* obj)
    {
        return dynamic_cast<Knight*>(obj) || dynamic_cast<Shovel*>(obj);
    }

}
