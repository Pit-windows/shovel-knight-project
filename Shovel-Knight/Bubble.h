#pragma once
#include "DynamicObject.h"

namespace agp {

    enum class BubbleType { Static, Launched };

    class Bubble : public DynamicObject {
    public:
        Bubble(Scene* scene, const RectF& rect, Sprite* sprite, BubbleType type, int layer = 0);
        virtual ~Bubble() {}

        bool collision(CollidableObject* other, bool began, Direction) override;
        bool collidableWith(CollidableObject* obj) override;
        void update(float dt) override;

        std::string name() override {
            return strprintf("Bubble[%d]", _id);
        }

        void setStartY(float y) { _startY = y; }
        void setStartX(float x) { _startX = x; }
        void setActivationDistance(float distance) { _activationDistance = distance; }

        void destroy();

    private:
        enum class BubbleState {
            Rising,
            MovingLeft,
            MovingRight,
            Stopped,
            RisingSinusoidal  
        };
        BubbleState _state = BubbleState::Rising;

        BubbleType _type = BubbleType::Static;

        bool _destroyed = false;
        bool _activated = false;
        bool _shouldBeDestroyed = false;

        float _startY = 0.f;
        float _startX = 0.f;
        float _elapsed = 0.0f;

        RectF _bubbleRect;

        float _riseSpeed = 1.0f;
        float _leftSpeed = 0.5f;
        float _moveLeftDuration = 3.0f;
        float _airSpeedMultiplier = 0.3f;

        float _riseOscillationTimer = 0.0f;
        float _riseOscillationAmplitude = 0.5f;
        float _riseOscillationSpeed = 1.5f;
        bool isMidair = false;
        float _activationDistance = 14.0f;
        int _id;
    };

}
