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
#include "PlayerMovement.h"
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
#include "PlayerAbilities.h"
#include "Particles.h"
#include "SoundEffects.h"
#include "ControllerManager.h"
#include<Xinput.h>

//------------------------------------------------------------------------------
// Private Constants:
//------------------------------------------------------------------------------
static const float groundHeight = -242.0f;
static const float moveVelocity = 500.0f;
static const float airVelocity = 375.0f;
static const float lightningMoveVelocity = 650.0f;
static const float fireJumpVelocity = 1000.0f;
static const float jumpVelocity = 1000.0f;
static const float DASHDURATION = .15f;
static const float CLIMBRECOVERYDUR = .30f;
static const float DRAGACCEL = 3000.0f;


static float rightDash = 2800.0f;
static float leftDash = -2800.0f;
static const Vector2D normalSpeed = { 0.0f, 0.0f };
//------------------------------------------------------------------------------
// Private Structures:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Variables:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Private Variables:
//------------------------------------------------------------------------------
float dashTimer;
float dashCD = 0.0f;
int jumping = 0;
int playerLives;
float jumpTimer = 0;
float IdleTimer = 20.0f;
float chargeTimer;
float climbTimer;
float climbRecovery = 0;





float deltaTime;
float y_scale = 0;
//------------------------------------------------------------------------------
// Private Function Declarations:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------

void PlayerRunning(Player* player)
{
	if (player->playerObject)
	{
		PhysicsPtr physics = GameObjectGetPhysics(player->playerObject);
		TransformPtr transform = GameObjectGetTransform(player->playerObject);
		HorizontalDisplacement horiDisplacement = GetHorizontalDisplacement();
		//VerticalDisplacement vertDisplacement = GetVerticalDisplacement();
		State state = getPlayerState();
		AttackingStance stance = getPlayerStance();
		Direction dir = GetPlayerDir();
		float dodgeTimer = GetDodgeTimer();
		float fireAttackTimer = GetFireAttackTimer();

		//ManaPtr mana = GameObjectGetMana(player->playerObject);

		if (physics && transform)
		{
			Vector2D velocity = *PhysicsGetVelocity(physics);
			int left = AEInputCheckCurr(VK_LEFT);
			int right = AEInputCheckCurr(VK_RIGHT);
			(left);
			(right);
			if ((AEInputCheckCurr(VK_LEFT) || AEInputCheckCurr(VK_RIGHT)) ||
				(InputGetKeyHold(XINPUT_GAMEPAD_DPAD_LEFT) || InputGetKeyHold(XINPUT_GAMEPAD_DPAD_RIGHT)||
				 InputGetKeyHold(XINPUT_GAMEPAD_LEFT_ANALOG_LEFT) || InputGetKeyHold(XINPUT_GAMEPAD_LEFT_ANALOG_RIGHT))
				&& !fireAttackTimer && !dodgeTimer && jumping != 2 && state != DASHING && stance != 3)
			{
				if ((AEInputCheckCurr(VK_LEFT) || 
					 InputGetKeyHold(XINPUT_GAMEPAD_DPAD_LEFT) ||
					 InputGetKeyHold(XINPUT_GAMEPAD_LEFT_ANALOG_LEFT)) && !right)
				{
					if (state != JUMPING &&
						state != DASHING &&
						state != ATTACKING &&
						state != CLIMBING &&
						state != INTERACTING &&
						state != DODGING)
					{
						setHorizontalDisplacement(Moving);
						player->currAnim = RUNNINGANIM;
						player->nextState = RUNNING;
						SetPlayerState(player, RUNNING);
						stance = Relaxed;

					}

					Vector2D flip = *TransformGetScale(transform);
					if (flip.x < 0)
					{
						flip.x = -flip.x;
					}
					TransformSetScale(transform, &flip);
					dir = LEFT;

					if (((getElement() == LIGHTNING && stance == Release) ||
						((getElement() == EARTH && stance == WindUp || stance == Charged))))
					{
						//velocity.x = 0;
						/*velocity.x *= GetDrag();*/
						ApplyDrag(physics, &velocity);

					}
					else
					{
						if (jumping == 2)
							velocity.x = -moveVelocity / 2.0f;
						else if (state == DODGING)
							velocity.x = -moveVelocity * 1.5f;
						else if (getElement() == LIGHTNING)
							velocity.x = -lightningMoveVelocity;
						else
							velocity.x = -moveVelocity;

					}
				}
				else if ((AEInputCheckCurr(VK_RIGHT) || 
						  InputGetKeyHold(XINPUT_GAMEPAD_DPAD_RIGHT) ||
						  InputGetKeyHold(XINPUT_GAMEPAD_LEFT_ANALOG_RIGHT)) && !left)
				{
					if (state != JUMPING &&
						state != DASHING &&
						state != ATTACKING &&
						state != CLIMBING &&
						state != INTERACTING &&
						state != DODGING)
					{
						setHorizontalDisplacement(Moving);
						player->currAnim = RUNNINGANIM;
						player->nextState = RUNNING;
						SetPlayerState(player, RUNNING);
						stance = Relaxed;

					}

					Vector2D flip = *TransformGetScale(transform);
					if (flip.x > 0)
					{
						flip.x = -flip.x;
					}
					TransformSetScale(transform, &flip);
					dir = RIGHT;

					if (((getElement() == LIGHTNING && stance == Release) ||
						((getElement() == EARTH && stance == WindUp || stance == Charged))))
					{
						//velocity.x = 0;
						/*velocity.x *= GetDrag();*/
						ApplyDrag(physics, &velocity);

					}
					else
					{
						if (jumping == 2)
							velocity.x = moveVelocity / 2.0f;
						else if (state == DODGING)
							velocity.x = moveVelocity * 1.5f;
						else if (getElement() == LIGHTNING)
							velocity.x = lightningMoveVelocity;
						else
							velocity.x = moveVelocity;
					}
				}
				else if (AEInputCheckCurr(VK_LEFT) && AEInputCheckCurr(VK_RIGHT) ||
						(InputGetKeyHold(XINPUT_GAMEPAD_DPAD_LEFT) &&
						 InputGetKeyHold(XINPUT_GAMEPAD_DPAD_RIGHT)))
				{
					//velocity.x = 0;
					/*velocity.x *= GetDrag();*/
					ApplyDrag(physics, &velocity);
					//horiDisplacement = Stopping;
					dir = NONE;

					if (state != JUMPING &&
						state != ATTACKING &&
						state != DASHING &&
						state != IDLE2 &&
						state != CLIMBING &&
						state != INTERACTING &&
						state != DODGING)
					{
						player->currAnim = IDLEANIM;
						SetPlayerState(player, IDLE);
						if (horiDisplacement != stationary)
						{
							setHorizontalDisplacement(Stopping);
							if (state != ATTACKING)
								SetPlayerState(player, RUNNING);
						}
						//dir = NONE;
						if (state != JUMPING &&
							state != ATTACKING &&
							state != DASHING &&
							state != IDLE2 &&
							state != INTERACTING &&
							state != CLIMBING)
						{
							if (horiDisplacement != Stopping)
							{
								player->currAnim = IDLEANIM;
								SetPlayerState(player, IDLE);
							}
							if (velocity.x < 15.0f && velocity.x > -15.0f)
							{
								setHorizontalDisplacement(stationary);
							}

						}
					}
				}
			}
		
			else if (!dodgeTimer)
			{
					//velocity.x = 0;
					if (jumping == 2 || jumping == 3)
					{
						if ((AEInputCheckCurr(VK_RIGHT) ||
							InputGetKeyHold(XINPUT_GAMEPAD_DPAD_RIGHT) ||
							InputGetKeyHold(XINPUT_GAMEPAD_LEFT_ANALOG_RIGHT)) &&
							GetPlayerDir() == RIGHT)
							velocity.x = moveVelocity;
						else if ((AEInputCheckCurr(VK_LEFT) ||
							   	  InputGetKeyHold(XINPUT_GAMEPAD_DPAD_LEFT) ||
								  InputGetKeyHold(XINPUT_GAMEPAD_LEFT_ANALOG_LEFT)) && 
								  GetPlayerDir() == LEFT)
							velocity.x = -moveVelocity;
						else if (GetPlayerDir() == RIGHT)
							velocity.x = airVelocity;
						else if (GetPlayerDir() == LEFT)
							velocity.x = -airVelocity;


					}
					else
					{
						//velocity.x *= GetDrag();
						ApplyDrag(physics, &velocity);

					}
					if (horiDisplacement != stationary)
					{
						setHorizontalDisplacement(Stopping);
						if (state != ATTACKING && state != DODGING && state != INTERACTING)
							SetPlayerState(player, RUNNING);
					}


				//dir = NONE;
				if (state != JUMPING &&
					state != ATTACKING &&
					state != DASHING &&
					state != IDLE2 &&
					state != CLIMBING &&
					state != INTERACTING &&
					state != DODGING)
				{
					if (horiDisplacement != Stopping)
					{
						player->currAnim = IDLEANIM;
						SetPlayerState(player, IDLE);
					}
					if (velocity.x < 100.0f && velocity.x > -100.0f)
					{
						setHorizontalDisplacement(stationary);
					}

				}
			}
			SetPlayerDir(dir);
			PhysicsSetVelocity(physics, &velocity);
		}
	}
}

void PlayerDashing(Player* player, float dt)
{
	if (player->playerObject)
	{
		PhysicsPtr physics = GameObjectGetPhysics(player->playerObject);
		TransformPtr transform = GameObjectGetTransform(player->playerObject);
		CollisionRecordPtr collision = GameObjectGetCollisionRecord(player->playerObject);
		CollisionType collisionType = *getHorizontalCollision(collision);
		VerticalDisplacement vertDisplacement = GetVerticalDisplacement();
		(vertDisplacement);

		State state = getPlayerState();
		Direction dir = GetPlayerDir();

		if (physics && transform)
		{
			Vector2D velocity = *PhysicsGetVelocity(physics);


			if (getElement() == LIGHTNING)
			{
				if (dashTimer == 0 && dashCD == 0.0f)
				{
					if (AEInputCheckTriggered(VK_SPACE) ||
						InputGetKeyTriggered(XINPUT_GAMEPAD_LEFT_TRIGGER))
					{

						if (player->currAnim == JUMPINGANIM)
						{
							player->currAnim = DASHINGANIM;
						}
						if (state != DASHING)
						{
							player->currAnim = DASHINGANIM;
							SetPlayerState(player, DASHING);
						}

						if (dir == RIGHT)
						{
							dashCD = 1.0f;
							dashTimer = DASHDURATION;
							velocity.y = 0;
						}
						if (dir == LEFT)
						{
							dashCD = 1.0f;
							dashTimer = DASHDURATION;
							velocity.y = 0;
						}
					}
				}
				if (dashTimer > 0)
				{
					player->currAnim = DASHINGANIM;
					SetPlayerState(player, DASHING);

					ParticleSpawn(PlayerGetParticle(LIGHTNING), 3, ParticleEmitterSpawnFollowLine, ParticleEmitterUpdateDefault, 1.0f);
					velocity.y = 0;
					if (!collisionType)
					{
						if (dir == LEFT)
						{
							velocity.x = leftDash;
						}

						if (dir == RIGHT)
						{
							velocity.x = rightDash;
						}
					}
					else
					{
						PhysicsSetAcceleration(physics, &normalSpeed);
						//velocity.x = 0;
						//velocity.x *= GetDrag();
						ApplyDrag(physics, &velocity);

					}

					dashTimer -= dt;
				}

				if (dashTimer < 0)
				{
					if (collisionType)
					{
						PhysicsSetAcceleration(physics, &normalSpeed);
						//velocity.x = 0;
						//velocity.x *= GetDrag();
						ApplyDrag(physics, &velocity);

					}
					if (state != ATTACKING && state != RUNNING && state != INTERACTING)
					{
						SetPlayerState(player, IDLE);
					}
					
					if (dir == RIGHT)
					{
						velocity.x = rightDash * .3f;
					}
					else
					{
						velocity.x = leftDash * .3f;
					}
					PhysicsSetAcceleration(physics, &normalSpeed);
					dashTimer = 0;
				}
			}
			if (dashCD > 0)
			{
				dashCD -= dt;
			}

			if (dashCD <= 0)
			{
				dashCD = 0;
			}
			PhysicsSetVelocity(physics, &velocity);
		}
	}
}

void PlayerJumping(Player* player, float dt)
{
	if (player->playerObject)
	{
		PhysicsPtr physics = GameObjectGetPhysics(player->playerObject);
		TransformPtr transform = GameObjectGetTransform(player->playerObject);
		CollisionRecordPtr collision = GameObjectGetCollisionRecord(player->playerObject);
		//ManaPtr mana = GameObjectGetMana(player->playerObject);
		VerticalDisplacement vertDisplacement = GetVerticalDisplacement();
		State state = getPlayerState();
		float dodgeTimer = GetDodgeTimer();


		if (physics && transform)
		{
			Vector2D velocity = *PhysicsGetVelocity(physics);
			//Vector2D acc = *PhysicsGetAcceleration(physics);

			if ((AEInputCheckTriggered(VK_UP) ||
				InputGetKeyTriggered(XINPUT_GAMEPAD_DPAD_UP) ||
				InputGetKeyTriggered(XINPUT_GAMEPAD_LEFT_ANALOG_UP)) &&
				player->currState != CLIMBING && state != INTERACTING && !dodgeTimer && state != DASHING)
			{
				if (jumping == 0)
				{
					if (vertDisplacement == GROUNDED || getElement() == FIRE)
					{
						jumping = 1;
						velocity.y = jumpVelocity;
						if (getElement() == FIRE)
							ParticleSpawn(PlayerGetParticle(FIRE), 3, ParticleEmitterSpawnJet, ParticleEmitterUpdateGravity, .5f);

						SoundEffectsPlayGloablSFX(PLAYERJUMPSFX);
					}
				}
				else if (getElement() == FIRE && jumping == 1)
				{
					jumpTimer += 0.5f;
					jumping = 2;
					//velocity.x = 0;
					velocity.y = fireJumpVelocity;
					SoundEffectsPlayGloablSFX(PLAYERJUMP2SFX);
					ParticleSpawn(PlayerGetParticle(FIRE), 12, ParticleEmitterSpawnJet, ParticleEmitterUpdateGravity, .5f);
				}

				if (state != JUMPING)
				{
					state = JUMPING;
					jumpTimer = .85f;
				}
			}
			else if (!*getVerticalCollision(collision))
			{
				if (state != DASHING &&
					state != JUMPING &&
					state != INTERACTING &&
					state != CLIMBING)
				{
					SetPlayerState(player, JUMPING);
				}
			}

			if (state == JUMPING)
			{
				player->currAnim = JUMPINGANIM;
				if (player->nextState == ATTACKING)
				{
					if (state != ATTACKING)
					{
						SetPlayerState(player, ATTACKING);
					}
				}
				else if (player->nextState == CLIMBING)
				{
					if (state != CLIMBING)
					{
						SetPlayerState(player, CLIMBING);
					}
				}
				else
				{
					SetPlayerState(player, JUMPING);
				}

				if (getElement() != EARTH)
				{
					jumpTimer -= dt;
				}

				if (vertDisplacement == GROUNDED)
				{
					if (getElement() != EARTH)
					{
						jumpTimer -= 1.25f * dt;
					}
					else
					{
						jumpTimer -= 5.0f * dt;
						velocity.x = velocity.x / 2;
					}
				}

				if (player->nextState == ATTACKING)
				{
					state = INVALID;
				}
			}


			if (vertDisplacement == GROUNDED)
			{
				if (state != RUNNING &&
					state != JUMPING &&
					state != ATTACKING &&
					state != DASHING &&
					state != IDLE2 &&
					state != DODGING &&
					state != INTERACTING &&
					state != CLIMBING)
				{
					SetPlayerState(player, IDLE);
				}

				if (jumpTimer < 0)
				{
					if (state != RUNNING &&
						state != ATTACKING &&
						state != DASHING &&
						state != DODGING &&
						state != IDLE2 &&
						state != INTERACTING &&
						state != CLIMBING)
					{
						SetPlayerState(player, IDLE);
					}

					jumpTimer = 0;
				}
			}

			PhysicsSetVelocity(physics, &velocity);
			//PhysicsSetAcceleration(physics, &acc);
		}
	}
}

void PlayerIdle(Player* player, float dt)
{
	if (player)
	{
		State state = getPlayerState();

		if (IdleTimer > 0)
		{
			IdleTimer -= dt;
		}

		if (IdleTimer < 5.0f)
		{
			if (state != JUMPING &&
				state != ATTACKING &&
				state != DASHING &&
				state != RUNNING &&
				state != CLIMBING &&
				state != INTERACTING &&
				state != DODGING)
			{
				if (state != IDLE && state != INTERACTING)
				{
					SetPlayerState(player, IDLE);
				}
			}
		}


		if (IdleTimer < 0)
		{
			if (state != IDLE2 &&
				state != INTERACTING &&
				state != DODGING)
			{
				SetPlayerState(player, IDLE2);
			}

			IdleTimer = 20.0f;
		}
	}
}

void PlayerClimbing(Player* player, float dt)
{
	if (player->playerObject)
	{
		PhysicsPtr physics = GameObjectGetPhysics(player->playerObject);
		TransformPtr transform = GameObjectGetTransform(player->playerObject);
		CollisionRecordPtr collision = GameObjectGetCollisionRecord(player->playerObject);
		CollisionType hCol = *getHorizontalCollision(collision);
		CollisionType vCol = *getVerticalCollision(collision);
		TileType tile = GetCollidingTile(collision);
		//	CollisionType vCol = *getVerticalCollision(collision);
			//ManaPtr mana = GameObjectGetMana(player->playerObject);
		Vector2D velocity = *PhysicsGetVelocity(physics);
		State state = getPlayerState();
		Direction dir = GetPlayerDir();
		VerticalDisplacement vertDisplacement = GetVerticalDisplacement();

		if (physics && transform)
		{
			//Vector2D velocity = *PhysicsGetVelocity(physics);


			if (getElement() == EARTH && state != CLIMBING && !climbRecovery)
			{
				if ((hCol == 4 || hCol == 8))
				{
					if (tile == LEFTWALL || tile == RIGHTWALL 
						|| tile == CORNER0 || tile == CORNER1 || tile == CORNER2 || tile == CORNER3)
					{
						jumping = 0;
						state = CLIMBING;

						if (hCol == 4 && dir == LEFT)
						{
							velocity.x = -60;
						}
						if (hCol == 8 && dir == RIGHT)
						{
							velocity.x = 60;
						}
					}
				}
			}

			if (state == CLIMBING)
			{
				if (dir == LEFT)
				{
					velocity.x = -moveVelocity;
				}
				if (dir == RIGHT)
				{
					velocity.x = moveVelocity;
				}
				player->currAnim = CLIMBINGANIM;
				climbTimer += dt;
				velocity.y = 0;
				if (state != Climbing)
				{
					SetPlayerState(player, CLIMBING);
				}
				player->nextState = Climbing;

				if (AEInputCheckTriggered(VK_UP) || 
					InputGetKeyTriggered(XINPUT_GAMEPAD_DPAD_UP) ||
					InputGetKeyTriggered(XINPUT_GAMEPAD_LEFT_ANALOG_UP))
				{
					if (dir == RIGHT)
					{
						velocity.x = -moveVelocity * 1.75f;
						Vector2D flip = *TransformGetScale(transform);
						if (flip.x > 0)
						{
							flip.x = -flip.x;
						}
						TransformSetScale(transform, &flip);
						SetPlayerDir(LEFT);
						jumping = 3;
					}
					else
					{
						velocity.x = moveVelocity * 1.75f;
						Vector2D flip = *TransformGetScale(transform);
						if (flip.x > 0)
						{
							flip.x = -flip.x;
						}
						TransformSetScale(transform, &flip);
						SetPlayerDir(RIGHT);
						jumping = 3;
					}

					velocity.y = jumpVelocity;
					if (state != JUMPING &&
						state != ATTACKING &&
						state != DASHING &&
						state != DODGING &&
						state != INTERACTING &&
						state != RUNNING)
					{
						SetPlayerState(player, JUMPING);
						climbRecovery = CLIMBRECOVERYDUR;
						climbTimer = 0;
					}
				}

				if (climbTimer > 5.0f)
				{
					if (state != JUMPING &&
						state != ATTACKING &&
						state != DASHING &&
						state != DODGING &&
						state != INTERACTING &&
						state != RUNNING)
					{
						SetPlayerState(player, IDLE);
						climbRecovery = CLIMBRECOVERYDUR;
						climbTimer = 0;
					}
				}

				if (AEInputCheckTriggered(VK_LEFT) || AEInputCheckTriggered(VK_RIGHT) || (hCol == 0 || (vCol != 0)))
				{
					if (state != INTERACTING)
						SetPlayerState(player, IDLE);
					climbRecovery = CLIMBRECOVERYDUR;
					climbTimer = 0;
				}

				if (vertDisplacement == GROUNDED)
				{
					if (state != RUNNING &&
						state != JUMPING &&
						state != ATTACKING &&
						state != DASHING &&
						state != INTERACTING &&
						state != IDLE2)
					{
						SetPlayerState(player, IDLE);

						if (player->nextState == CLIMBING)
						{
							SetPlayerState(player, IDLE);
							climbRecovery = CLIMBRECOVERYDUR;
							climbTimer = 0;
						}
					}
				}

			}
			else
			{
				climbTimer = 0;
			}
			climbRecovery = AEClamp(climbRecovery - dt, 0, 1);

			PhysicsSetVelocity(physics, &velocity);
		}
	}
}

void PlayerInteracting(Player* player, float dt)
{
	if (player)
	{
		TransformPtr transform = GameObjectGetTransform(player->playerObject);
		PhysicsPtr physics = GameObjectGetPhysics(player->playerObject);
		Vector2D scale = *TransformGetScale(transform);
		Vector2D velocity = *PhysicsGetVelocity(physics);
		State state = getPlayerState();


		if (player->Runes.pickupTimer > 0)
		{
			if (state != INTERACTING)
			{
				SetPlayerState(player, INTERACTING);
			}
			Vector2DSet(&velocity, 0, 0);
			Vector2DSet(&scale, 100, 150);
			player->Runes.pickupTimer -= dt;
		}

		if (player->Runes.pickupTimer < 0)
		{
			setElement(player->recentUnlocked);
			player->Runes.pickupTimer = 0;
			Vector2DSet(&scale, 100, 100);
			player->prevElement = getElement();
			if (state != ATTACKING && state != RUNNING)
			{
				SetPlayerState(player, IDLE);
			}
		}
		TransformSetScale(transform, &scale);
		PhysicsSetVelocity(physics, &velocity);
	}
}

void setJumpPress(int j)
{
	jumping = j;
}



void setDashTimer(float time)
{
	dashTimer = time;
}
//------------------------------------------------------------------------------
// Private Functions:
//------------------------------------------------------------------------------

void ApplyDrag(PhysicsPtr physics, Vector2D* velocity)
{
	if (velocity->x > 50)
	{
		if (getElement() == LIGHTNING)
		{
			PhysicsSetAccelerationX(physics, -DRAGACCEL * 1.5f);
		}
		else
			PhysicsSetAccelerationX(physics, -DRAGACCEL);

	}
	else if (velocity->x < -50)
	{
		if (getElement() == LIGHTNING)
		{
			PhysicsSetAccelerationX(physics, DRAGACCEL * 1.5f);
		}
		else
			PhysicsSetAccelerationX(physics, DRAGACCEL);
		printf("wtf");
	}
	else
	{
		PhysicsSetAccelerationX(physics, 0);
		velocity->x = 0;
		PhysicsSetVelocity(physics, velocity);
	}
	//else
	//{
	//	Vector2D stop = { 0,0 };
	//	PhysicsSetVelocity(physics, &stop);
	//	stop.x = 1;
	//}
}