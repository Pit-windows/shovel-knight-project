#include "Knight.h"
#include "Scene.h"
#include "SpriteFactory.h"
#include "AnimatedSprite.h"
#include "Gems.h"
#include "shovel.h"
#include "CollidableObject.h"
#include "BreakableObject.h"
#include "DynamicObject.h"
#include "Bubble.h"
#include "Audio.h"

using namespace agp;

Sprite* _topSprite = nullptr;
Sprite* _bottomSprite = nullptr;

BreakableGround::BreakableGround(Scene* scene, const RotatedRectF& rect, Sprite* sprite, int layer)
    : StaticObject(scene, rect, sprite, layer), _spriteTimer(0.f), _toggleSprite(false)
{
    _cols = std::round(_rect.size.x);
    _rows = std::round(_rect.size.y);
    _compenetrable = true;
    _layer = 1;
    if (_cols == 2 && _rows == 1) {
        _sprites["gr1a"] = SpriteFactory::instance()->get("ground_1a");
        _sprites["gr1b"] = SpriteFactory::instance()->get("ground_1b");
        _sprites["gr2a"] = SpriteFactory::instance()->get("ground_2a");
        _sprites["gr2b"] = SpriteFactory::instance()->get("ground_2b");
        _sprites["gr3a"] = SpriteFactory::instance()->get("ground_3a");
        _sprites["gr3b"] = SpriteFactory::instance()->get("ground_3b");
        _sprites["gr4a"] = SpriteFactory::instance()->get("ground_4a");
        _sprites["gr4b"] = SpriteFactory::instance()->get("ground_4b");
        _sprites["gr5a"] = SpriteFactory::instance()->get("ground_5a");
        _sprites["gr5b"] = SpriteFactory::instance()->get("ground_5b");
        _sprite = _sprites["gr1a"];
        _fit = false;
        life = 500;
    }

    if (_cols == 1 && _rows == 2) {
        life = 100;
        _topSprite = SpriteFactory::instance()->get("ground_vertical2");
        _bottomSprite = SpriteFactory::instance()->get("ground_vertical2");
        _sprite = SpriteFactory::instance()->get("ground_vertical");
        _flip = SDL_FLIP_HORIZONTAL;
        _fit = false;
    }
}

bool BreakableGround::collision(CollidableObject* other, bool began, Direction)
{
    Shovel* shovel = dynamic_cast<Shovel*>(other);
    if (began && !Hit && shovel) {
        Audio::instance()->playSound("2xgravelblock_break", 0);
        Knight* knight = shovel->knight();

        if (!knight || !knight->isAttacking() || knight->isMidAirAttacking())
            return false;

        Hit = true;
        life -= damage;
        updateRectOnDamage();

        if (_cols == 2 && _rows == 1) {
            if (life == 500) _sprite = _sprites[_toggleSprite ? "gr1b" : "gr1a"];
            else if (life == 400) _sprite = _sprites[_toggleSprite ? "gr2b" : "gr2a"];
            else if (life == 300) _sprite = _sprites[_toggleSprite ? "gr3b" : "gr3a"];
            else if (life == 200) _sprite = _sprites[_toggleSprite ? "gr4b" : "gr4a"];
            else if (life == 100) _sprite = _sprites[_toggleSprite ? "gr5b" : "gr5a"];

            spawnGems();
            spawnballs();
        }
        
        else if (_cols == 1 && _rows == 2) {
            spawnball();
        }

        if (life <= 0) {
            _scene->killObject(this);
            Audio::instance()->playSound("2xgravelblock_damage", 0);
        }

        _scene->schedule("", 0.55f, [this]() { this->Hit = false; });
    }

    return true;
}

bool BreakableGround::spawnball()
{
    if (!(_cols == 1 && _rows == 2)) return false;

    PointF pos = _rect.pos;
    Sprite* sprite = SpriteFactory::instance()->get("ground_vertical1");
    if (!sprite) return false;

    auto* ball = new DynamicObject(_scene, { pos.x - 0.4f, pos.y, 0.7f, 0.7f }, sprite);
    if (!ball) return false;

    ball->ignoreShovelCollision = true;
    ball->isBreakable = true;
    ball->SetCompenetrable(ball);
    ball->setGravityToZero(ball);
    ball->setVel(2.f, -10.f);

    _scene->schedule("cl_", 0.10f, [ball]() {
        ball->setVel(-5.f, -10.f);
        });

    _scene->schedule("cb_", 0.20f, [ball]() {
        ball->setVel(-7.f, -5.f);
        });

    _scene->schedule("bl_", 0.35f, [ball]() {
        ball->setVel(-10.f, -2.f);
        });

    _scene->schedule("ds_", 0.50f, [ball]() {
        ball->ignoreShovelCollision = false;
        ball->ResetGravity(ball);
        });

    _scene->newObject(ball);
    _scene->setVisible(ball);

    if (_topSprite && _bottomSprite) {
        auto* topPart = new StaticObject(_scene, { pos.x + 0.7f, pos.y + 1.5f, 0.7f, 0.7f }, _topSprite);
        auto* bottomPart = new StaticObject(_scene, { pos.x + 0.7f, pos.y + 1.8f, 0.7f, 0.7f }, _bottomSprite);

        topPart->setFlip(_flip);
        bottomPart->setFlip((SDL_RendererFlip)(SDL_FLIP_HORIZONTAL | SDL_FLIP_VERTICAL));
        topPart->setFit(false);
        bottomPart->setFit(false);

        _scene->newObject(topPart);
        _scene->newObject(bottomPart);
        _scene->setVisible(topPart);
        _scene->setVisible(bottomPart);

        for (int i = 0; i < 6; ++i) {
            float t = 1.f * i;

            _scene->schedule("btop_" + std::to_string(_id) + "_" + std::to_string(i), t, [topPart]() {
                topPart->setVisible(!topPart->visible());
                });

            _scene->schedule("bbot_" + std::to_string(_id) + "_" + std::to_string(i), t, [bottomPart]() {
                bottomPart->setVisible(!bottomPart->visible());
                });
        }

        _scene->schedule("dparts_", 0.6f, [topPart, bottomPart]() {
            topPart->SetUnCollidable(topPart);
            bottomPart->SetUnCollidable(bottomPart);
            });
    }

    return true;
}

bool BreakableGround::spawnballs()
{
    PointF pos = _rect.pos;
    float sp = 0;
    float velX = 5.f;

    Knight* player = nullptr;
    for (auto* obj : _scene->objects()) {
        player = dynamic_cast<Knight*>(obj);
        if (player) break;
    }

    if (player) {
        if (player->_xLastNonZeroVel < 0) {
            velX = -5.f;
            sp = -1.f;
        }
        else if (player->_xLastNonZeroVel > 0) {
            sp = 1.f;
        }
    }

    for (int i = 0; i < 4; ++i) {
        Sprite* sprite = SpriteFactory::instance()->get("gravity_ball");
        if (!sprite) continue;

        float offsetY = 1.f + i;
        auto* piece = new DynamicObject(_scene, { pos.x + i + sp, pos.y - offsetY, 0.3f, 0.3f }, sprite);
        if (!piece) continue;

        _scene->newObject(piece);
        _scene->setVisible(piece);
        piece->SetUnCollidable(piece);
        piece->setVel(velX, -100.f);

        _scene->schedule("", 0.3f, [piece, velX]() { piece->setVel(velX * 1.5f, 80.f); });
    }

    return true;
}

bool BreakableGround::spawnGems()
{
    static bool seeded = false;
    if (!seeded) {
        std::srand(static_cast<unsigned int>(std::time(nullptr)));
        seeded = true;
    }

    Knight* player = nullptr;
    for (auto* obj : _scene->objects()) {
        player = dynamic_cast<Knight*>(obj);
        if (player) break;
    }

    float lastVelX = player ? player->_xLastNonZeroVel : 0.f;
    int numGems = rand() % 5 + 1;
    static int gemId = 0;

    for (int i = 0; i < numGems; ++i) {
        if (life == 400) gemId = rand() % 2;
        else if (life == 300 || life == 200 || life == 100) gemId = rand() % 3;
        else if (life == 0) gemId = (i == numGems - 1) ? 4 : rand() % 4;

        PointF pos = { _rect.pos.x + (rand() % 10 - 5) * 0.1f, _rect.pos.y + (rand() % 10 - 5) * 0.1f };
        new Gem(_scene, pos, gemId, lastVelX, GemSpawnStyle::Default);
    }

    return true;
}

bool BreakableGround::updateRectOnDamage()
{
    float shrinkFactor = 1.0f;

    if (life == 400) shrinkFactor = 0.9f;
    else if (life == 300) shrinkFactor = 0.8f;
    else if (life == 200) shrinkFactor = 0.8f;
    else if (life == 100) shrinkFactor = 0.8f;

    float oldSizeX = _rect.size.x;
    float newSizeX = oldSizeX * shrinkFactor;

    float deltaX = (oldSizeX - newSizeX) / 2.0f;
    _rect.pos.x += deltaX;
    _rect.size.x = newSizeX;

    _collider = { 0, 0, _rect.size.x, _rect.size.y };

    return true;
}

void BreakableGround::update(float deltaTime)
{
    StaticObject::update(deltaTime);

    if (_cols == 2 && _rows == 1 ) {
        _spriteTimer += deltaTime;
        float duration = _toggleSprite ? 0.82f : 4.0f;

        if (_spriteTimer >= duration) {
            _toggleSprite = !_toggleSprite;
            _spriteTimer = 0.f;
            if (life == 500) _sprite = _sprites[_toggleSprite ? "gr1b" : "gr1a"];
            else if (life == 400) _sprite = _sprites[_toggleSprite ? "gr2b" : "gr2a"];
            else if (life == 300) _sprite = _sprites[_toggleSprite ? "gr3b" : "gr3a"];
            else if (life == 200) _sprite = _sprites[_toggleSprite ? "gr4b" : "gr4a"];
            else if (life == 100) _sprite = _sprites[_toggleSprite ? "gr5b" : "gr5a"];
        }
    }
}
