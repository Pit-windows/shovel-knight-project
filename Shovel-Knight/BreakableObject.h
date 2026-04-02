#pragma once
#include "StaticObject.h"
#include "DynamicObject.h"

 
namespace agp
{
    class Knight;
    class BreakableObject : public StaticObject
    {
    public:
        BreakableObject(Scene* scene, const RotatedRectF& rect, Sprite* sprite, int layer = 0);  
        virtual ~BreakableObject() {}

        // Override collision handling to destroy the block
        virtual bool collision(CollidableObject* other, bool began, Direction dir) override; 

        virtual std::string name() override {
            return strprintf("BreakableObject[%d]", _id);
        } 
    private: 
        bool shouldSpawnGem();
        bool _hasNearbyBlock = false;
        bool gem_spawned = false;
        bool spawnGem();
        float _cols = 0;  
        float _rows = 0;
        std::map<std::string, Sprite*> _sprites;
        bool _destroying = false; // Indica se la distruzione è già in corso
    

    };

    class BreakableGround : public StaticObject
    {
    public:
        BreakableGround(Scene* scene, const RotatedRectF& rect, Sprite* sprite, int layer = 0);

        virtual ~BreakableGround() {}

        virtual bool collision(CollidableObject* other, bool began, Direction dir) override;
        void update(float deltaTime) override;

        virtual std::string name() override {
            return strprintf("BreakableGround[%d]", _id);
        }

    private:
        float _spriteTimer = 0.f;
        bool _toggleSprite = false;

        bool updateRectOnDamage();
        float _cols = 0;
        float _rows = 0;
        int life = 500;
        const int damage = 100;
        bool Hit = false;
        std::map<std::string, Sprite*> _sprites;
        bool spawnballs();
        bool spawnGems();
        bool spawnball();
        int i = 0;
    };
    class BreakableBigBlock :public StaticObject
    {
    public:
        BreakableBigBlock(Scene* scene, const RotatedRectF& rect, Sprite* sprite, int layer = 0);
        virtual ~BreakableBigBlock() {}

        virtual bool collision(CollidableObject* other, bool began, Direction dir) override;
        virtual std::string name() override {
            return strprintf("BreakableBigBlock[%d]", _id);
        }
    private:
        std::map<std::string, Sprite*> _sprites;
        bool Being_Destroyed = false;
        float _cols = 0;
        float _rows = 0;
        bool _destroying = false;

    };
    class Platter : public StaticObject
    {
    public:
        Platter(Scene* scene, const RotatedRectF& rect, Sprite* sprite, int layer = 0);
        virtual ~Platter() {}

        virtual bool collision(CollidableObject* other, bool began, Direction dir) override;
        virtual std::string name() override {
            return strprintf("Platter[%d]", _id);
        }
    private:
        std::map<std::string, Sprite*> _sprites;
        bool chicken_spawned = false;
        bool spawnchicken();
        bool spawnplatter();
        int i = 0;

    };
    class CheckPoint : public StaticObject {
    public:
        CheckPoint(Scene* scene, const RotatedRectF& rect, int layer = 0);
        virtual ~CheckPoint() {}
        bool collision(CollidableObject* other, bool began, Direction dir) override;

        std::string name() override {
            return strprintf("CheckPoint[%d]", _id);
        }

    private:
        StaticObject* topPart = nullptr;
        bool _active = false;
        StaticObject* bottomPart = nullptr;
        bool enter = false;
    };
    class Chest : public StaticObject
    {
    public:
        Chest(Scene* scene, const RotatedRectF& rect, Sprite* sprite, int layer = 0);
        virtual ~Chest() {}
        bool collidableWith(CollidableObject* obj) override;
        bool collision(CollidableObject* other, bool began, Direction dir) override;
        void update(float deltaTime) override;

        std::string name() override {
            return strprintf("Chest[%d]", _id);
        }

    private:
        Direction _openDir; // per ricordare da che lato è stato colpito
        Direction _expectedAttackDir;
        bool _canSearch;
        bool spawnPadlock();
        bool spawnGem();
        bool Hit = false;
        bool _opened = false;
        bool _gemSpawned = false;
        Knight* _knight = nullptr;

    };
    class Tips : public StaticObject
    {
    public:
        Tips(Scene* scene, const RotatedRectF& rect, int layer = 0);
        virtual ~Tips() {}
        bool collision(CollidableObject* other, bool began, Direction dir) override;
        std::string name() override {
            return strprintf("Tips[%d]", _id);
        }
    private:
        bool Died;
    };


} 
