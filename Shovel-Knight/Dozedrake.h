#pragma once

#include "Enemy.h"
#include "DynamicObject.h"
#include <map>
#include <string>

namespace agp
{
    class Dozedrake;

    enum class DozedrakeState {
        Idle,
        Walking,
        Spawning,
        Standing,
        WalkingBackward,
    };

    class DozedrakeHead : public DynamicObject {
    public:
        DozedrakeHead(Scene* scene, const RectF& rect, Dozedrake* parent);
        bool collision(CollidableObject* other, bool began, Direction dir) override;

    private:
        Dozedrake* _parent;
    };

    class DozedrakeBody : public DynamicObject {
    public:
        DozedrakeBody(Scene* scene, const RectF& rect, Dozedrake* parent);
        bool collision(CollidableObject* other, bool began, Direction dir) override;

    private:
        Dozedrake* _parent;
    };

    class Dozedrake : public Enemy {
    private:
        std::map<std::string, Sprite*> _sprites;
        DozedrakeHead* _head = nullptr;
        DozedrakeBody* _body = nullptr;

        bool _dead = false;
        bool _hudTrack = false;
        bool Hit = false;
        bool _activated = false;
        bool _comingFromLeft = false;
        bool _isAttacking = false;
        bool _hasSpawned = false;
        bool _isMoving = false;
        bool _canBeHit = false;
        float _activationDistance;

        int _walkCycleCount = 0;
        int _position = 0;
        int _lastPosition = 0;

        float _spawnTimer = 0.f;
        float _walkTimer = 0.f;
        float _standTimer = 0.f;
        float _walkSpeed = -1.5f;
        float _knockbackTimer = 0.f;
        bool isAgainstTerrain();

        PointF initial_position;

    public:
        Dozedrake(Scene* scene, const PointF& pos);
        bool spawnBubbleLaunched();
        void update(float dt) override;
        std::string name() override { return strprintf("Dozedrake[%d]", _id); }

        void onHeadHit(CollidableObject* other);
        void onBodyHit(CollidableObject* other);
        void die();

        DozedrakeState _state = DozedrakeState::Idle;
    };
}
