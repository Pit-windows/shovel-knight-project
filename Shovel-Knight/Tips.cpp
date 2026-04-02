#include "BreakableObject.h"
#include "Knight.h"
#include "Scene.h"
#include "SpriteFactory.h"

namespace agp {

    Tips::Tips(Scene* scene, const RotatedRectF& rect, int layer)
        : StaticObject(scene, rect, nullptr, layer)
    {
        Died = false;
    }

    bool Tips::collision(CollidableObject* other, bool began, Direction)
    {
        if (Died) return false;

        if (!began) return false;  // Solo all'inizio della collisione
        Died = true;
        Knight* knight = dynamic_cast<Knight*>(other);
        if (!knight) return false; // Se non è un Knight, ignoriamo


        // 1. Applica il knockback
        float knockbackForceX = 60.0f;   // Aumenta il valore del knockback orizzontale
        float knockbackForceY = -150.0f;  // Aumenta il valore del knockback verticale
        knight->velAdd(Vec2Df(-knockbackForceX, knockbackForceY)); // Applica il knockback

        // 2. Chiama subito 'hurt()' per l'animazione del danno
        knight->hurt();  // Animazione del danno visibile immediatamente

        // 3. Dopo un breve ritardo, esegui la morte
        scene()->schedule("tips_death", 1.0f, [knight]() {
            // Se è invincibile, disabilita l'invincibilità temporaneamente
            if (knight && knight->isInvincible()) {
                knight->disableInvincibility(); // Disabilita invincibilità
                knight->setVisible(true);
                if (knight) {
                    knight->die();  // Chiama la morte
                }
            }
            });

        return true;  // La collisione è stata gestita correttamente
    }
}


