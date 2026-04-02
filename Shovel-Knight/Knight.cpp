// ----------------------------------------------------------------
// From "Algorithms and Game Programming" in C++ by Alessandro Bria
// Copyright (C) 2024 Alessandro Bria (a.bria@unicas.it). 
// All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "Knight.h"
#include "SpriteFactory.h"
#include "Audio.h"
#include "AnimatedSprite.h"
#include "PlatformerGame.h"
#include "Scene.h"
#include "HUD.h"
#include "Shovel.h"

using namespace agp;

Knight::Knight(Scene* scene, const PointF& pos)
	: DynamicObject(scene, RectF(pos.x + 1 / 16.0f, pos.y, 2, 2), nullptr)
{
	//la dimensione della sprite caricata in spritefactory è di una rect in pixel, ad esempio knight stand size x è 34 pixel, dunque la rect del personaggio dovrebbe
	//avere larghezza pari a 34/16 ovvero 2.125f, facendolo e settando fit su true non cambia nulla essendo che è la size giusta
	//fosse stata minore o maggiore della rect della sprite si avrebbe distorsione 

	_collider.adjust(0.5f, 0, -0.5f,0);
	_fit = false;
	_layer = 2;
	_searching = false;
	_walking = false;
	_jumping = false;
	_dying = false;
	_dead = false;
	_invincible = false;
	_attacking = false;
	_midairAttacking = false;
	_climbing = false;
	_climbingExit = false;
	_climbReset = false;
	_hurt = false;
	_spawning = false;
	_raise = false;
	_shovel = nullptr;
	_stair = nullptr;
	_attackFlip = SDL_FLIP_NONE;
	_xSkiddingForce = 300.f;

	_xLastNonZeroVel = 0;
	_yLastNonZeroVel = 0;
	_sprites["spawn"] = SpriteFactory::instance()->get("knight_spawn");
	_sprites["stand"] = SpriteFactory::instance()->get("knight_stand");
	_sprites["climb_exit"] = SpriteFactory::instance()->get("knight_climb_exit");
	_sprites["walk"] = SpriteFactory::instance()->get("knight_walk");
	_sprites["skid"] = SpriteFactory::instance()->get("knight_skid");
	_sprites["jump"] = SpriteFactory::instance()->get("knight_jump");
	_sprites["fall"] = SpriteFactory::instance()->get("knight_fall");
	_sprites["die"] = SpriteFactory::instance()->get("knight_die");
	_sprites["died"] = SpriteFactory::instance()->get("knight_died");
	_sprites["climb"] = SpriteFactory::instance()->get("knight_climb");
	_sprites["attack"] = SpriteFactory::instance()->get("knight_attack");
	_sprites["hurt"] = SpriteFactory::instance()->get("knight_hurt");
	_sprites["search"] = SpriteFactory::instance()->get("knight_search");
	_sprites["raise"] = SpriteFactory::instance()->get("knight_raise");
	_sprites["midairAttacking"] = SpriteFactory::instance()->get("knight_midairAttack");

	if(_attacking)
		std::cout << "sto attaccando\n";

	
	
	//setto lo stand di "deafult"
	_sprite = _sprites["stand"];
}

void Knight::update(float dt)
{
	// physics
	DynamicObject::update(dt);


	// dynamic_cast<PlatformerGame*>(Game::instance())->hud()->addGold(1); Update dato HUD
	//_jumping ? printf("jumping \n") : printf("NOT JUMPING \n");

	// state logic
	if (_jumping && grounded()) // problema con il one way top, vel y non è mai 0 e grounded non si attivava mai, necessario verificare che il player bottom è sotto il top della scala (one way top attivo) e che il top stair non sia nullo (altrimenti il player non potrebbe saltare se sta nella scala)
		_jumping = false;
	if (_vel.x != 0 && !_jumping)
		_xLastNonZeroVel = _vel.x;
	_walking = (_vel.x != 0 && !_vel.y);
	if (_vel.y != 0)
		_yLastNonZeroVel = _vel.y;


	if (_climbReset && !_vel.y)
		_climbReset = false;

	if (_climbing) // gestione uscita dal climbing 
	{
		_climbingExit = (_rect.center().y <= _stair->rect().top() -0.2f); // check dell'uscita dalla Stair

		if (_rect.center().y<= _stair->rect().top()-0.3f) // condizione di uscita dal top
		{
			_climbing = false;
			_climbingExit = false;
			setPos(PointF(_stair->rect().left() - 0.5f, _stair->rect().top()- sceneCollider().size.y)); // tp necessario (cosi avviene nel gioco)
			_stair = nullptr;
			_yGravityForce = 100;
		}
		else if (_rect.bottom() > _stair->rect().bottom()) // condizione di uscita dal bottom 
		{
			_climbing = false;
			_climbingExit = false;
			_stair = nullptr;
			_yGravityForce = 100;
		}
	}

	if (_climbing && _jumping) // gestione gerarchia di azioni (climbing ha priorità sul jumping)
		_jumping = false;
	if (_climbing && _walking) // gestione gerarchia di azioni (climbing ha priorità sul walking)
		_walking = false;

	// animations
	if (_dying)
		_sprite = _sprites["die"];
	else if (_spawning)
		_sprite = _sprites["spawn"];
	else if (_searching)
		_sprite = _sprites["search"];
	else if (_dead)
		_sprite = _sprites["died"];
	else if (_attacking)
		_sprite = _sprites["attack"];
	else if (_jumping && !_midairAttacking && _yGravityForce != 100)
		_sprite = _sprites["jump"];
	else if (_jumping && _midairAttacking)
		_sprite = _sprites["midairAttacking"];
	else if (_jumping && _attacking)
		_sprite = _sprites["jump"];
	else if (midair() && _midairAttacking)
		_sprite = _sprites["midairAttacking"];
	else if (midair() && _yGravityForce == 100 && (!_midairAttacking && (_jumping || _climbReset)))
		_sprite = _sprites["fall"];
	else if (skidding() && !_hurt)
		_sprite = _sprites["skid"];
	else if (_walking)
		_sprite = _sprites["walk"];
	else if (_hurt)
		_sprite = _sprites["hurt"];
	else if (_raise)
		_sprite = _sprites["raise"];
	else if (_climbing)	
		_sprite = _climbingExit ? _sprites["climb_exit"] : _sprites["climb"];
	else
		_sprite = _sprites["stand"];

	if (_attacking || _hurt || _midairAttacking)
	{
		// Salvo la direzione
		_flip = _attackFlip;
	}
	else
	{
		// Altrimenti fai la logica di flipping normale
		if (_vel.x < 0 || _xLastNonZeroVel<0)
			_flip = SDL_FLIP_HORIZONTAL;		
		else
			_flip = SDL_FLIP_NONE;
	};
}

void Knight::spawn()
{
	// Indica che sto spawnando
	_spawning = true;

	//store dei parametri originali
	float oldXVelMax = _xVelMax;
	float oldXMoveForce = _xMoveForce;
	float oldYGravity = _yGravityForce;

	//modifica delle forze in dir X
	_xVelMax = 30.0f;   
	_xMoveForce = 1.0f;    

	setVel(15.0f, -12.0f);   // Spinta orizzontale e verticale

	_yGravityForce = 20.0f;  // Gravità un po’ ridotta per scendere più lentamente
	
	schedule("spawn_arc_off", 1.5f, [this, oldXVelMax, oldXMoveForce, oldYGravity]()
		{
			// fermo tutto
			setVel(0.0f, 0.0f);

			// Ripristio i valori originali di move force e gravity
			_xVelMax = oldXVelMax;
			_xMoveForce = oldXMoveForce;
			_yGravityForce = oldYGravity;
			//spawn finito Passo all raise
			_spawning = false;
			_raise = true;

			Audio::instance()->playMusic("knight_intro_jump", 2);

			// Programmo la fine del raise
			schedule("raise_off", 1.7f, [this]()
				{
					_raise = false;
				});
		});
}

void Knight::move(Direction dir)
{
	if (_dying || _dead|| _climbing || _raise || _spawning || _searching || _attacking)
		return;

	DynamicObject::move(dir);
}

void Knight::jump(bool on)
{
	if (_dying || _dead || _raise || _spawning || _searching )
		return;

	if (on && _stair)
	{
		if (_rect.bottom() < _stair->rect().bottom() - 0.4f)
		{
			_climbing = false;
			_jumping = false;
			_stair = nullptr;
			_climbReset = true;
			setVelY(0.0f);
			_yGravityForce = 100;
		}
	}

	if (on && !midair() && !_climbReset)
	{

		_yJumpImpulse = 13.0f;
		velAdd(Vec2Df(0, -_yJumpImpulse));

		if (std::abs(_vel.x) < 9)
			_yGravityForce = 24;
		else
			_yGravityForce = 22;

		_jumping = true;
		Audio::instance()->playMusic("knight_jump", 0);
	}
	else if (!on && midair() && !_dying && !_climbing)
	{ 
		_yGravityForce = 100;
	}
}

void Knight::run(bool on)
{
	if (_dying || _dead || _raise || _spawning || _searching)
		return;

	if (on &&  !_jumping)
	{
		_xVelMax = 10;
		_xMoveForce = 13;
	}
	else
	{
		_xVelMax = 6;
		_xMoveForce = 8;
	}
}

void Knight::attack(bool on)
{

	if (_dying || _dead || _climbing || _midairAttacking || _raise || _spawning || _searching)
	{
		return;
	}
	
	if (on && !_attacking)
	{
		_attacking = true;
		Audio::instance()->playMusic("knight_dig", 0);
		//fermo il knight
		if(!midair())
			(0.0f, 0.0f);
		
		//salvo la direzione dell attacco
		_attackFlip = _flip;

		_shovel = new Shovel(this); // Creo l’oggetto Shovel e lo passo a Knight

		schedule("attack_off", dynamic_cast<AnimatedSprite*>(_sprites["attack"])->duration(), [this]()
			{
				if (!midair())
					setVel(0.0f, 0.0f);

				_attacking = false;
				_scene->killObject(_shovel);
				_shovel = nullptr;
				dynamic_cast<AnimatedSprite*>(_sprites["attack"])->reset(); // reset sprite (frameIterator e loop)
			});
	}
}

void Knight::midairAttack(bool on) 
{

	if (_climbing || _raise || _spawning || _attacking)
		return;

	//controllo per evotare di spawnare 2 shovel
	if (on && midair() && !_midairAttacking)
	{
		_midairAttacking = true;
		if(!_shovel) //non ne creo all infinito
			_shovel = new Shovel(this);
	}
	else if(!on && _midairAttacking)
	{
		_midairAttacking = false;
		// Elimino lo shovel solo se esiste
		if (_shovel) {
			_scene->killObject(_shovel);
			_shovel = nullptr;
		}
	}	
}


void Knight::die()
{
	if (_invincible || _dying) // Se è già in fase di morte o è invincibile, esce
		return;
	
	_vel = { 0, 0 };
	_xVelMax = 0;

	if (midair())
	{
		
		_yGravityForce = 300;
		schedule("wait-grounded", 5.0f, [this]() {
			_dead = true; 
			});
		
	}
	_dead = false;

	// Ferma i movimenti
	_vel = { 0, 0 };


	_dying = true;

	Audio::instance()->playMusic("knight_die", 0);

	dynamic_cast<PlatformerGame*>(Game::instance())->freeze(true);
	{
		schedule("die", 3.5f, [this]()
			{
				_dying = false;
				// Chiama il game over
				dynamic_cast<PlatformerGame*>(Game::instance())->gameover();
			});

	}
}

void Knight::hurt()
{
	if (_invincible)
		return;

	_hurt = true;
	//suono
	Audio::instance()->playMusic("knight_hurt", 0);
	_compenetrable = true;
	_Dir = Direction::NONE;

	//forze di knockback
	float knockbackForceX = 159.0f;   
	float knockbackForceY = -100.0f; 

	// (se Knight sta guardando a destra, spingilo verso sinistra, e viceversa)
	if (_flip == SDL_FLIP_NONE)
		velAdd(Vec2Df(-knockbackForceX, knockbackForceY)); 
	else
		velAdd(Vec2Df(knockbackForceX, knockbackForceY));

	//fz dell HUD che gestisce la vita
	dynamic_cast<PlatformerGame*>(Game::instance())->hud()->healthDamage();
	
	//set invincibile non prendo danno per un certo periodo
	invincible();

	schedule("hurt_off", 1.0f, [this]()
	{
		_hurt = false;
		_compenetrable = false;
	});

}

void Knight::invincible()
{
	_invincible = true;
	//avvia il blink
	blink();

	//scheduler che gestisce il tempo di invincibilità
	schedule("invincible_doff", 2.0f, [this]()
	{
		
		_invincible = false;
		//setto la sprite a visible 
		this->setVisible(true);
	});	
}

void Knight::blink()
{
	//blink solo se invincibile
	if (!_invincible)
		return;
	
	for (int i = 0; i < 10; i++)
	{
		float t = i * 0.2f; // ogni 0.2 secondi 
		//scheduler che gestisce il tempo di blink 
		scene()->schedule("blink_" + std::to_string(_id) + "_" + std::to_string(i), t, [this]()
		{
			// Se  ancora invincibile blinka
			if (_invincible)
				this->setVisible(!this->visible());
		});
	}

}


void Knight::transition(Direction dir, float transitionTime, bool on) 
{
	if (on)
	{
		_xVelMax = 1.6f / transitionTime; // calcolo velocità necessaria per oltrepassare i trigger nelle transizioni 
		_yVelMax = 2.3f / transitionTime;                       
		move(dir);
	}
	else
		_yVelMax = 15; // resetta le variabili modificate se non si è in transizione 
}


bool Knight::raycast()
{
	if (Stair* temp = _scene->raycastObjectType<Stair>(LineF(sceneCollider().left(), sceneCollider().top() - 0.1f, sceneCollider().left(), sceneCollider().bottom() + 0.1f)))
		_stair = temp;
	else if (Stair* temp = _scene->raycastObjectType<Stair>(LineF(sceneCollider().center().x, sceneCollider().top() - 0.1f, sceneCollider().center().x, sceneCollider().bottom() + 0.1f)))
		_stair = temp;
	else if (Stair* temp = _scene->raycastObjectType<Stair>(LineF(sceneCollider().right(), sceneCollider().top() - 0.1f, sceneCollider().right(), sceneCollider().bottom() + 0.1f)))
		_stair = temp;
	else
		_stair = nullptr;

	return _stair;
}

void Knight::climb(Direction dir)
{
	if (_dying || _dead || _midairAttacking || _attacking || _climbReset) 
		return;

	if (!_climbing && dir != Direction::NONE) // gestione entrata in climbing (climbReset gestisce l'uscita dal climbing saltando)
	{
		if (raycast()) // raycast eseguito solo quando si preme UP o DOWN
		{
			if (dir == Direction::DOWN)
			{
				if (sceneCollider().bottom() <= _stair->rect().top()) // entrata da sopra il top
				{
					_climbing = true;
					setVel(0, 0); // necessario prima di ogni tp
					setPos(PointF(_stair->rect().left() - 0.5f, _stair->rect().top() - 1.3f));
				}
				else if (sceneCollider().bottom() <= _stair->rect().bottom() - 0.5f) // entrata mid stair
				{
					_climbing = true;
					setVel(0, 0); // necessario prima di ogni tp
					setPos(PointF(_stair->rect().left() - 0.5f, sceneCollider().pos.y));
				}
			}
			else if (dir == Direction::UP && sceneCollider().bottom() > _stair->rect().top()) // entrata dal bottom o mid stair
			{
				_climbing = true;
				setVel(0, 0); // necessario prima di ogni tp
				if (sceneCollider().bottom() > _stair->rect().bottom())
				{
					setPos(PointF(_stair->rect().left() - 0.5f, _stair->rect().bottom() - 2.0f));
				}
				else
					setPos(PointF(_stair->rect().left() - 0.5f, sceneCollider().pos.y));
			}
			else // raycast imposta stair, nel caso non si riesca ad entrare in climbing è necessario riportarlo a nullptr
			{
				_climbing = false;
				_stair = nullptr;
			}
		}
	}
	else if (_climbing)
	{
		_yGravityForce = 0;

		if (dir != Direction::NONE)
		{
			if (dynamic_cast<AnimatedSprite*>(_sprite)) // controllo che _sprite sia una AnimatedSprite altrimenti crasherebbe
				dynamic_cast<AnimatedSprite*>(_sprite)->setPaused(false);
			DynamicObject::move(dir);
		}
		else
		{
			if (dynamic_cast<AnimatedSprite*>(_sprite))
				dynamic_cast<AnimatedSprite*>(_sprite)->setPaused(true);

			_Dir = Direction::NONE;
			setVelY(0.0f); // player si ferma immediatamente 
		}
	}
} 

void Knight::midairImpulse()
{
	// controllo per evitare di passare il knight morto con crush
	if (_dying || _dead || _attacking)
		return;

	if (!this)
	{
		std::cout << "Impulso verso l'alto NULLPTR \n";
		return;
	}
	
	_yGravityForce = 25;
	_yVelMax = 100;
	velAdd(Vec2Df(0, -1000));

	Audio::instance()->playMusic("knight_bounce", 0);

	//rimetto true e ci rimane finche non tocca di nuovo terra
	_midairAttacking = true;

}


void Knight::search()
{

	_searching = true;
	_vel = { 0.0f, 0.0f };
	_Dir = Direction::NONE;


	schedule("serach_done", 3.0f, [this]()
		{
			_searching = false;

		});
}

void Knight::invincible_prof()
{
	_invincible = true;
}
void Knight::invincible_prof_off()
{
	_invincible = false;
}