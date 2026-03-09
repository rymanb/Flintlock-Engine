//------------------------------------------------------------------------------
//
// File Name:	Stub.c
// Author(s):	Cyrus Bozorgzad (cyrus.bozorgzad)
// Project:		Project 0
// Course:		CS230S22
//
// Copyright © 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "PlayerAbilities.h"
#include "AEEngine.h"
#include "player.h"
#include "GameObject.h"
#include "GameObjectFactory.h"
#include "Physics.h"
#include "Transform.h"
#include "Vector2D.h"
#include "elements.h"
#include "Mesh.h"
#include "SpriteSource.h"
#include "Transform.h"
#include "Sprite.h"
#include "BulletManager.h"
#include "LightningManager.h"
#include "Bullet.h"
#include "Health.h"
#include "Mana.h"
#include "Collision.h"
#include "GameStateManager.h"
#include "GameStateDeath.h"
#include "Animation.h"
#include "ParticleEmitter.h"
#include "TileSet.h"
#include "MapManager.h"
#include "Matrix2D.h"
#include "Map.h"
#include "wisp.h"
#include "LightingManager.h"
#include "ParticleEmitter.h"
#include "SoundEffects.h"
#include "PlayerMovement.h"
#include "ControllerManager.h"
#include <Xinput.h>


//------------------------------------------------------------------------------
// Private Constants:
//------------------------------------------------------------------------------
static const float FIREBALLCD = .25f;
static const float DODGECD = .65f;
static const float DODGESPEED = 500;
static const Vector2D OriginalScale = { 100.0f, 100.0f };
static const Vector2D DodgeScale = { 50.0f, 50.0f };
//------------------------------------------------------------------------------
// Private Structures:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Variables:
//------------------------------------------------------------------------------
float fireAttackTimer;
float dodgeTimer = 0;
float chargeTimer;
int earthStrenght = 10;
//------------------------------------------------------------------------------
// Private Variables:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Private Function Declarations:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------

void playerAbilitiesController(Player* player, float dt)
{
	if (player->playerObject)
	{

		PhysicsPtr physics = GameObjectGetPhysics(player->playerObject);
		TransformPtr  transform = GameObjectGetTransform(player->playerObject);
		Vector2D translation = *TransformGetTranslation(transform);
		//Vector2D scale = *TransformGetScale(transform);
		Vector2D velocity = *PhysicsGetVelocity(physics);
		TransformPtr  hitbox = GameObjectGetHitbox(player->playerObject);
		Elements element = getElement();
		State state = getPlayerState();
		VerticalDisplacement vertDisplacement = GetVerticalPosition();
		Direction dir = GetPlayerDir();
	//	Vector2D oldTranslation = {0,0};
		Vector2D newTranslation = {0,0};

		setPlayerStance(Relaxed);

		if (element == FIRE)
		{
			earthStrenght = 0;
			if (player->prevElement == element)
			{
				if ((AEInputCheckTriggered('Q') ||
					InputGetKeyTriggered(XINPUT_GAMEPAD_RIGHT_TRIGGER)) &&
					fireAttackTimer <= 0 && state != INTERACTING)
				{
					decreaseManaByAmount(player, 10);
					setPlayerStance(Release);
					fireAttackTimer = FIREBALLCD;
					Vector2D velo = { 0,0 };
					if (TransformGetScale(transform)->x > 0)
					{
						velo.x = -850;
						velo.y = 0;
					}
					if (TransformGetScale(transform)->x < 0)
					{
						velo.x = 850;
						velo.y = 0;
					}

					BulletManagerSpawn(&player->bullet, translation, velo);
				}

				if (fireAttackTimer > 0)
				{

					player->nextState = ATTACKING;
					if (state != ATTACKING)
					{
						player->currAnim = ATTACKINGANIM;
						SetPlayerState(player, ATTACKING);
					}

					//ApplyDrag(physics, velocity);
					ApplyDrag(physics, &velocity);
				}

				if (fireAttackTimer <= 0)
				{
					if (getPlayerState() != JUMPING &&
						state != RUNNING &&
						state != INTERACTING &&
						state != DASHING)
					{
						SetPlayerState(player, IDLE);
					}
					player->nextState = INVALID;
					fireAttackTimer = 0;
				}
			}
		}
		else if (element == POWERLESS)
		{
			earthStrenght = 0;
			if (vertDisplacement == GROUNDED)
			{
				if ((AEInputCheckTriggered(VK_SPACE) || 
					InputGetKeyTriggered(XINPUT_GAMEPAD_LEFT_TRIGGER)) &&
					state != INTERACTING)
				{
					//y_scale = size.y;
					if (!dodgeTimer)
					{
						HitboxSetScale(hitbox, &DodgeScale);
						Vector2D hitboxTranslation = *HitboxGetTranslation(hitbox);
						Vector2DSet(&newTranslation, translation.x, hitboxTranslation.y - DodgeScale.y/2);
						HitboxSetTranslation(hitbox, &newTranslation);

						//TransformSetTranslation(transform, &oldTranslation);
						//HitboxSetTranslation(hitbox, &newTranslation);
						dodgeTimer = DODGECD;
						player->nextState = DODGING;
						if (state != DODGING)
						{
							SoundEffectsPlayGloablSFX(PLAYERJUMPSFX);

							//	player->currAnim = ATTACKINGANIM;
							SetPlayerState(player, DODGING);
							if (TransformGetScale(transform)->x > 0)
							{
								velocity.x = -DODGESPEED;
							}
							if (TransformGetScale(transform)->x < 0)
							{
								velocity.x = DODGESPEED;
							}

							for (int i = 0; i < 20; ++i)
							{
								ParticleEmittterSpawn(GameObjectGetParticleEmitter(player->playerObject), ParticleEmitterSpawnJet, ParticleEmitterUpdateGravityAlpha, .5f, 1);
							}
						}
					}

					//size.y = size.y / 2;
					//translation.y = translation.y - y_scale/2;
				}

				if (dodgeTimer > 0)
				{
					Vector2D t;
					Vector2DSet(&t, translation.x, HitboxGetTranslation(hitbox)->y);
					HitboxSetTranslation(hitbox, &t);
					HitboxSetScale(hitbox, &DodgeScale);
					PhysicsSetVelocity(physics, &velocity);
					dodgeTimer -= dt;
				}

				if (dodgeTimer < 0)
				{
					if (state != JUMPING &&
						state != RUNNING &&
						state != INTERACTING &&
						state != DASHING)
					{
						SetPlayerState(player, IDLE);
					}
					Vector2DSet(&newTranslation, translation.x, translation.y+DodgeScale.y/2);
					HitboxSetScale(hitbox, &OriginalScale);
					HitboxSetTranslation(hitbox, &newTranslation);
					player->nextState = INVALID;
					dodgeTimer = 0;
				}


				if (fireAttackTimer < 0)
				{
					if (state != JUMPING &&
						state != RUNNING &&
						state != DODGING &&
						state != INTERACTING &&
						state != DASHING)
					{
						SetPlayerState(player, IDLE);
					}
					player->nextState = INVALID;
					fireAttackTimer = 0;
				}
			}
			else
			{
				if (state != JUMPING &&
					state != RUNNING &&
					state != INTERACTING &&
					state != DASHING)
				{
					SetPlayerState(player, IDLE);
				}
				player->nextState = INVALID;
				HitboxSetScale(hitbox, &OriginalScale);
				dodgeTimer = 0;
			}
		}
		else if (element == LIGHTNING && !GameObjectisHit(player->playerObject))
		{
			earthStrenght = 0;
			if (player->prevElement == element)
			{
				if ((AEInputCheckCurr('Q') || 
					InputGetKeyHold(XINPUT_GAMEPAD_RIGHT_TRIGGER)) &&
					state != INTERACTING)
				{
					//SoundEffectsPlay(LIGHTNINGSFX);
					SoundEffectsPlayAdvanced(GetLightningGameObject());
					decreaseManaByAmount(player, 1);
					player->currAnim = ATTACKINGANIM;
					player->nextState = ATTACKING;
					setPlayerStance(Release);
					if (state != ATTACKING)
					{
						SetPlayerState(player, ATTACKING);
					}

					if (dir == RIGHT)
					{
						translation.x = translation.x + 143;
						translation.y = translation.y + 6;
						LightningSpawn(translation);
					}

					if (dir == LEFT)
					{
						translation.x = translation.x - 143;
						translation.y = translation.y + 6;
						LightningSpawn(translation);
					}

					//velocity.x = 0;
					ApplyDrag(physics, &velocity);

					PhysicsSetVelocity(physics, &velocity);
				}
				//else if (AEInputCheckReleased('Q') && state != INTERACTING)
				//{
				//	SoundEffectsStop(LIGHTNINGSFX);
				//}
				else
				{
					player->nextState = INVALID;
					if (state != JUMPING &&
						state != RUNNING &&
						state != DODGING &&
						state != INTERACTING &&
						state != DASHING)
					{
						SetPlayerState(player, IDLE);
					}
					setPlayerStance(Relaxed);
					lightingKill();
					
				}

			}
			else
			{
				player->nextState = INVALID;
				if (state != JUMPING &&
					state != RUNNING &&
					state != DODGING &&
					state != INTERACTING &&
					state != DASHING)
				{
					SetPlayerState(player, IDLE);
				}
				setPlayerStance(Relaxed);
				lightingKill();
			}
		}
		else if (element == EARTH)
		{
			if (player->prevElement == element)
			{
				if (vertDisplacement == GROUNDED)
				{
					//if ((AEInputCheckCurr('Q') ||
					//	InputGetKeyHold(XINPUT_GAMEPAD_RIGHT_TRIGGER)) &&
					//	state != INTERACTING)
					//{
					//	earthStrenght = 0;
					//}
					if ((AEInputCheckCurr('Q') || 
						 InputGetKeyHold(XINPUT_GAMEPAD_RIGHT_TRIGGER)) && 
						 state != INTERACTING)
					{
						//SoundEffectsPlay(EARTHSFX);
						setPlayerStance(WindUp);
						decreaseManaByAmount(player, 1);
						if (state != ATTACKING)
						{
							SetPlayerState(player, ATTACKING);
							chargeTimer = .90f;
						}

						if (chargeTimer < 0.0f)
						{
							setPlayerStance(Charged);
							SetPlayerState(player, ATTACKING);

							chargeTimer = 0;
						}

						if (chargeTimer > 0)
						{
							earthStrenght = (int)AEClamp((float)earthStrenght + 1.0f, 0, 100);

							chargeTimer -= dt;

						}

						//velocity.x = 0;
						ApplyDrag(physics, &velocity);
					}
					else if ((AEInputCheckReleased('Q') ||
							  InputGetKeyReleased(XINPUT_GAMEPAD_RIGHT_TRIGGER)) &&
							  state != INTERACTING)
					{
						SoundEffectsPlayAdvanced(player->playerObject);
						fireAttackTimer = 1.0f;
						chargeTimer = 0;
						setPlayerStance(Release);
						SetPlayerState(player, ATTACKING);

						if (TransformGetScale(transform)->x > 0)
						{
							velocity.x = -DODGESPEED * (getEarthStrength() * .035f);
						}
						if (TransformGetScale(transform)->x < 0)
						{
							velocity.x = DODGESPEED * (getEarthStrength() * .035f);
						}

						PhysicsSetVelocity(physics, &velocity);
					}


					if (fireAttackTimer < 0)
					{
						if (state != JUMPING &&
							state != RUNNING &&
							state != DODGING &&
							state != INTERACTING &&
							state != DASHING)
						{
							SetPlayerState(player, IDLE);
						}
						player->nextState = INVALID;
						fireAttackTimer = 0;
					}
				}
			}
			else
			{
				if (state != JUMPING &&
					state != RUNNING &&
					state != DASHING &&
					state != CLIMBING &&
					state != DODGING &&
					state != INTERACTING &&
					state != IDLE2)
				{
					SetPlayerState(player, IDLE);
				}
			}
		}
		else
		{
			if (state != JUMPING &&
				state != RUNNING &&
				state != DASHING &&
				state != CLIMBING &&
				state != INTERACTING &&
				state != IDLE2 &&
				state != DODGING)
			{
				SetPlayerState(player, IDLE);
			}
			earthStrenght = 0;
		}
		if (fireAttackTimer > 0)
		{
			if (fireAttackTimer < 0.2f && player->nextState == RUNNING)
			{
				if (state != RUNNING)
				{
					SetPlayerState(player, RUNNING);
					fireAttackTimer = -1;
				}
			}
			fireAttackTimer -= dt;
		}
		if (fireAttackTimer < 0)
		{
			if (state != JUMPING &&
				state != RUNNING &&
				state != DODGING &&
				state != INTERACTING &&
				state != DASHING)
			{
				SetPlayerState(player, IDLE);
			}
			player->nextState = INVALID;
			fireAttackTimer = 0;
		}

		PhysicsSetVelocity(physics, &velocity);
	}
}

float GetDodgeTimer()
{
	return dodgeTimer;
}

float GetFireAttackTimer()
{
	return fireAttackTimer;
}

int getEarthStrength()
{
	return earthStrenght;
}

void setEarthStrength(int strength)
{
	earthStrenght = strength;
}




//------------------------------------------------------------------------------
// Private Functions:
//------------------------------------------------------------------------------

