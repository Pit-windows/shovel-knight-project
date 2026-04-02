#pragma once

#include "DynamicObject.h"
#include "Knight.h"

namespace agp {

    class Knight;  // Forward declaration per evitare inclusioni non necessarie

    class Shovel : public DynamicObject
    {
    public:
        // Costruttore: prende un puntatore al Knight che brandisce la pala
        Shovel(Knight* knight);

        // Aggiorna la posizione e lo stato della pala
        void update(float dt) override;

        // Definisce con chi collide (nemici, oggetti distruttibili, ecc.)
        bool collidableWith(CollidableObject* obj) override;

        // Gestisce la logica quando avviene una collisione con un nemico
        bool collisionEnemy(CollidableObject* with, bool begin, Direction fromDir);

        // Gestisce collisioni generiche con altri oggetti
        bool collision(CollidableObject* with, bool began, Direction dir) override;
        void spawnMidairPoof();
        // Metodo statico per generare frammenti quando un oggetto si rompe
        static void spawnFragments(Scene* scene, PointF pos);

        // Restituisce il puntatore al Knight proprietario
        Knight* knight() const { return _knight; }

        // Controlla se la pala sta eseguendo un attacco a mezz'aria
        bool isMidair() const { return _midairAttack; }

    private:
        Knight* _knight;       // Riferimento al Knight che possiede la pala
        Direction _facingDir;  // Direzione della pala
        bool _midairAttack;    // Stato dell'attacco a mezz'aria
        SDL_RendererFlip _spawnFlip;  // Flip al momento dello spawn
        bool Hit = false;

        virtual std::string name() override { return strprintf("Shovel[%d]", _id); }
    };

} // namespace agp
