#include "Gems.h"
#include "DynamicObject.h"
#include "Knight.h"
#include "Scene.h"
#include "SpriteFactory.h"
#include "HUD.h"
#include "PlatformerGame.h"
#include "StaticObject.h"
#include "AnimatedSprite.h"
#include "Audio.h"
#include "BreakableObject.h"

using namespace agp;

static int goldComboValue = 0;
static float comboTimeout = 0.3f;
static bool comboActive = false;
static PointF lastGemPos = { 0.f, 0.f };

// Funzione helper per ottenere la dimensione del collider
static RectF gemColliderRect(PointF pos, int gemId) {
    float w = 0.4f, h = 0.4f; // default
    switch (gemId) {
    case 0: w = 0.4f; h = 0.4f; break;
    case 1: w = 0.5f; h = 0.5f; break;
    case 2: w = 0.6f; h = 0.8f; break;
    case 3: w = 0.8f; h = 0.5f; break;
    case 4: w = 1.0f; h = 0.8f; break;
    case 5: w = 0.5f; h = 0.5f; break;
    case 6: w = 1.2f; h = 1.2f; break;
    default: break;
    }
    return { pos.x+0.5f, pos.y, w, h };


}

Gem::Gem(Scene* scene, PointF pos, int gemId, float dirX, GemSpawnStyle style)
    : DynamicObject(scene, gemColliderRect(pos, gemId), nullptr, 1), _spawnStyle(style)
{
    timeSinceSpawn = 0.0f;
    _blinking = false;
    destroyed = false;
    _compenetrable = true;
    _fit = false;
    _layer = 3;
    collected = false;

    switch (gemId) {
    case 0: _sprite = SpriteFactory::instance()->get("gem_1"); goldValue = 1; break;
    case 1: _sprite = SpriteFactory::instance()->get("gem_2"); goldValue =5; break;
    case 2: _sprite = SpriteFactory::instance()->get("gem_3"); goldValue = 10; break;
    case 3: _sprite = SpriteFactory::instance()->get("gem_4"); goldValue = 20; break;
    case 4: _sprite = SpriteFactory::instance()->get("gem_5"); goldValue = 50; break;
    case 5: _sprite = SpriteFactory::instance()->get("gem_5"); goldValue = 50; break;
    case 6: _sprite = SpriteFactory::instance()->get("gem_6"); goldValue = 200; break;
    default: _sprite = nullptr; goldValue = 1; break;
    }

    _sprites["gems_a"] = SpriteFactory::instance()->get("gems_animation");

    if (!_sprite) return;

    setSprite(_sprite);
    setFit(false);

    scene->newObject(this);
    scene->setVisible(this);

    if (style != GemSpawnStyle::StaticGems && style != GemSpawnStyle::BurstDrop) {
        collectDelayTime = 0.01f;
    }

    if (style != GemSpawnStyle::None)
        Spawn(style, pos, dirX, gemId);

    this->gemId = gemId;


}

void Gem::Spawn(GemSpawnStyle style, PointF pos, float dir, int gemId)
{
    if (style == GemSpawnStyle::Default) {
        float offsetY = 1.f;
        float velX = (dir > 0) ? 5.f : ((dir < 0) ? -5.f : 7.f);
        float velY = -40.f;

        setPos({ pos.x, pos.y - offsetY });
        setVel(velX, velY);

        std::string idBase = std::to_string(gemId) + "_" + std::to_string(id());

        scene()->schedule("cv_" + idBase, 0.3f, [this, velX]() {
            setVel(velX * 1.5f, 80.f);
            });

        scene()->schedule("st_" + idBase, 0.4f, [this]() {
            setVel(0.f, 0.f);
            });
    }
    else if (style == GemSpawnStyle::PopUp) {
        setVel(0.f, -1000.f);
    }
    else if (style == GemSpawnStyle::StaticGems) {
        setVel(0.f, 0.f);
        setGravityToZero(this);

        // Offset verticale diverso a seconda della gemma
        float offsetY;
        if (gemId == 3)
        {
            offsetY = 0.5f;
        }
        else if (gemId == 1)
        {
            offsetY = 0.5f;
        }
        else

            offsetY = 0.2f;
        PointF p = pos;
        p.y += offsetY;
        setPos(p);
    }

    else if (style == GemSpawnStyle::BurstDrop) {
        const int numGems = 10;
        const float initialVelX = 7.0f;
        const float initialVelY = -30.0f;
        const float delayBetweenSpawns = 2.5f / (numGems - 1);

        for (int i = 0; i < numGems - 1; ++i) {
            float direction = (i % 2 == 0) ? 1.f : -1.f;
            float velocityX = direction * initialVelX * ((i / 2) + 1) * 0.5f;

            scene()->schedule("spawn_gem_" + std::to_string(i), i * delayBetweenSpawns, [this, pos, velocityX, initialVelY, i]() {
                Gem* newGem = new Gem(scene(), { pos.x, pos.y - 1.0f }, i % 5, 0.f, GemSpawnStyle::None);
                newGem->setVel(velocityX, initialVelY);
                scene()->newObject(newGem);
                scene()->setVisible(newGem);
                newGem->collectDelayTime = 1.0f;
                });
        }

        Gem* lastGem = new Gem(scene(), { pos.x, pos.y - 0.5f }, 6, 0.f, GemSpawnStyle::None);
        lastGem->setVel(0.f, 0.f);
        lastGem->setGravityToZero(lastGem);
        scene()->newObject(lastGem);
        scene()->setVisible(lastGem);
    }
    else if (style == GemSpawnStyle::Dragon) {
        const int numGems = 10;
        const float initialVelX = 7.0f;
        const float initialVelY = -30.0f;
        const float delayBetweenSpawns = 1.0f / (numGems - 1);

        for (int i = 0; i < numGems - 1; ++i) {
            float direction = (i % 2 == 0) ? 1.f : -1.f;
            float velocityX = direction * initialVelX * ((i / 2) + 1) * 0.5f;

            scene()->schedule("spawn_gem_" + std::to_string(i), i * delayBetweenSpawns, [this, pos, velocityX, initialVelY, i]() {
                Gem* newGem = new Gem(scene(), { pos.x, pos.y - 1.0f }, i % 5, 0.f, GemSpawnStyle::None);
                newGem->setVel(velocityX, initialVelY);
                scene()->newObject(newGem);
                scene()->setVisible(newGem);
                newGem->collectDelayTime = 1.0f;
                });
        }
    }
}

bool Gem::collision(CollidableObject* other, bool began, Direction)
{
    if (!began || collected || timeSinceSpawn < collectDelayTime) return false;

    Knight* knight = dynamic_cast<Knight*>(other);
    if (!knight) return false;

    collected = true;
    destroyed = true;

    goldComboValue += goldValue;
    lastGemPos = _rect.pos;
    if (gemId == 0 || gemId == 1)
    {
        Audio::instance()->playSound("gem_01", 0);
    }
    else if (gemId == 2 || gemId == 3)
    {
        Audio::instance()->playSound("gem_02", 0);
    }
    else if (gemId == 4 || gemId == 5 || gemId == 6)
    {
        Audio::instance()->playSound("diamond", 0);
    }
    
    Scene* currentScene = scene();

    

    if (!comboActive) {
        comboActive = true;
        currentScene->schedule("sg_", comboTimeout, [currentScene]() {
            showGold(currentScene);
            });
    }

    if (PlatformerGame* game = dynamic_cast<PlatformerGame*>(agp::Game::instance())) {
        if (HUD* hud = game->hud())
            hud->addGold(goldValue);
    }

    _sprite = _sprites["gems_a"];
    AnimatedSprite* animSprite = dynamic_cast<AnimatedSprite*>(_sprite);
    if (!animSprite) return false;

    animSprite->setPaused(false);

    std::string destroyId = "db_" + std::to_string(reinterpret_cast<std::uintptr_t>(this));
    _scene->schedule(destroyId, animSprite->duration() - (1.0f / animSprite->FPS()), [this]() {
        _scene->killObject(this);
        });


    return false;
}

void Gem::update(float deltaTime)
{
    DynamicObject::update(deltaTime);
    timeSinceSpawn += deltaTime;
    
    if (_spawnStyle != GemSpawnStyle::StaticGems &&!playedGroundSound && isAgainstTerrain()) {
        
        Audio::instance()->playSound("coin_impact", 0);
        playedGroundSound = true;
    }

    // Logica per blinking, distruzione ecc.
    if (!collected && !_blinking && timeSinceSpawn >= 10.0f && _spawnStyle != GemSpawnStyle::StaticGems) {
        _blinking = true;
        for (int i = 0; i < 15; ++i) {
            float t = i * 0.2f;
            scene()->schedule("bl_" + std::to_string(_id) + "_" + std::to_string(i), t, [this]() {
                if (!destroyed) setVisible(!visible());
            });
        }

        scene()->schedule("ds_" + std::to_string(_id), 3.0f, [this]() {
            if (!destroyed) scene()->killObject(this);
        });
    }
}



void Gem::showGold(Scene* scene)
{
    if (goldComboValue <= 0) return;

    std::string goldText = std::to_string(goldComboValue);
    float startX = lastGemPos.x;
    float startY = lastGemPos.y - 1.f;
    float offsetX = 0.6f;

    std::vector<DynamicObject*> digits;

    for (size_t i = 0; i < goldText.length(); ++i) {
        std::string id = "number_" + std::string(1, goldText[i]);
        Sprite* sprite = SpriteFactory::instance()->get(id);
        if (!sprite) continue;

        auto* digit = new DynamicObject(scene, { startX + i * offsetX, startY, 0.5f, 0.5f }, sprite);
        digit->SetCompenetrable(digit);
        digit->setVel(0.f, -3.f);
        digit->setGravityToZero(digit);
        digit->setFit(false);
        scene->newObject(digit);
        scene->setVisible(digit);
        digits.push_back(digit);
    }

    float duration = 0.5f;
    for (DynamicObject* digit : digits) {
        scene->schedule("kd_" + std::to_string(digit->id()), duration, [scene, digit]() {
            scene->killObject(digit);
            });
    }

    goldComboValue = 0;
    comboActive = false;
}
bool Gem::isAgainstTerrain()
{
    PointF Pos = _rect.pos;
    float Width = 0.1f;
    float Height = _rect.size.y;

    RectF Rect(Pos.x, Pos.y+0.1f, Width, Height); // lato sinistro
    for (auto obj : _scene->objects()) {
        if (obj == this) continue;

        StaticObject* terrain = dynamic_cast<StaticObject*>(obj);
        if (terrain && terrain->rect().intersects(Rect)) {
            if (dynamic_cast<BreakableGround*>(terrain)) continue;
            if (dynamic_cast<Gem*>(terrain)) continue;
            Audio::instance()->playSound("coin_impact", 0);
            return true;
        }
    }

    return false;
}
