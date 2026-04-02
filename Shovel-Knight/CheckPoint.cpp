#include "BreakableObject.h"
#include "Knight.h"
#include "Scene.h"
#include "SpriteFactory.h"
#include "AnimatedSprite.h"
#include "shovel.h"
#include "Gems.h"
#include "Audio.h"

using namespace agp;

CheckPoint::CheckPoint(Scene* scene, const RotatedRectF& rect, int layer)
    : StaticObject(scene, rect, nullptr, layer)
{
    _compenetrable = true;
    _layer = 1;

    Sprite* topSprite = SpriteFactory::instance()->get("checkpoint_high");
    Sprite* bottomSprite = SpriteFactory::instance()->get("checkpoint_low");

    float w = rect.size.x;
    float h = rect.size.y;
    Vec2Df offset(0, h / 4.0f);

    RotatedRectF topRect(rect.center + offset, Vec2Df(w, h / 2.0f), rect.angle, rect.yUp);
    RotatedRectF bottomRect(rect.center + offset, Vec2Df(w, h / 2.0f), rect.angle, rect.yUp);

    topPart = new StaticObject(scene, topRect, topSprite, layer=1);
    bottomPart = new StaticObject(scene, bottomRect, bottomSprite, layer=1);

    scene->newObject(topPart);
    scene->newObject(bottomPart);
    _scene->changeLayerObject(topPart, 1);
    _scene->changeLayerObject(bottomPart, 1);
    topPart->setFit(false);
    bottomPart->setFit(false);

    topPart->SetCompenetrable(topPart);
    bottomPart->SetCompenetrable(bottomPart);
}

bool CheckPoint::collision(CollidableObject* other, bool began, Direction)
{
    if (began && dynamic_cast<Knight*>(other)) {
        if(!_active)
            Audio::instance()->playSound("checkpoint_activate", 0);

        if (enter) return false;
        enter = true;
        _active = true;

        Sprite* animStart = SpriteFactory::instance()->get("checkpoint_activate_start");
        Sprite* animLoop = SpriteFactory::instance()->get("checkpoint_activate_loop");
        if (!animStart || !animLoop) return true;

        RotatedRectF topRect = topPart->rect();
        auto* activation = new StaticObject(_scene, topRect, animStart, _layer=0);
        _scene->changeLayerObject(activation, 0);
        activation->SetCompenetrable(activation);
        _scene->newObject(activation);

        if (auto* animated = dynamic_cast<AnimatedSprite*>(animStart)) {
            float duration = animated->duration();
            activation->schedule("acp_" + std::to_string(_id), duration, [this, topRect, animLoop, activation]() {
                _scene->killObject(activation);
                auto* loop = new StaticObject(_scene, topRect, animLoop, _layer=0);
                _scene->changeLayerObject(loop, 0);
                loop->SetCompenetrable(loop);
                _scene->newObject(loop);
                
                });
        }
    }

    return true;
}
