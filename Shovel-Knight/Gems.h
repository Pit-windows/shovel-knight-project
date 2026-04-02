#pragma once
#include "DynamicObject.h"
#include <map>

namespace agp {

    class Knight;
    class Scene;
    class Sprite;

    enum class GemSpawnStyle {
        None,
        Default,
        PopUp,
        StaticGems,
        BurstDrop,
        Dragon
    };

    class Gem : public DynamicObject {
    public:
        Gem(Scene* scene, PointF pos, int gemId, float dirX = 0.f, GemSpawnStyle style = GemSpawnStyle::None);

        bool collision(CollidableObject* other, bool began, Direction dir) override;
        void update(float deltaTime) override;
        static bool playedGroundSoundNextFrame;

    private:
        std::map<std::string, Sprite*> _sprites;
        int goldValue;
    private:
        float collectDelayTime = 0.0f;
        float timeSinceSpawn;
        bool _blinking;
        bool collected = false;
        bool destroyed;
        bool canBeCollected = false;  
        GemSpawnStyle _spawnStyle;
        bool playedGroundSound = false;
        bool isSpawned=false;
        int gemId;


        bool isAgainstTerrain();
        void Spawn(GemSpawnStyle style, PointF pos, float dir, int gemId);
        static void showGold(Scene* scene);
    };
    class Chicken : public DynamicObject {
    public:
        Chicken(Scene* scene, const PointF& pos);
        virtual bool collision(CollidableObject* other, bool began, Direction dir) override;
        virtual void update(float deltaTime) override;

    private:
        float timeSinceSpawn;
        float collectDelayTime;
        bool collected;
    };
}
