//------------------------------------------------------------------------------
//
// Filename: EnemyBehaviour.c
// Authors : Anthon Reid
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "Enemy_Goomba.h"
#include "AEEngine.h"
#include "Enemy.h"
#include "Mesh.h"
#include "SpriteSource.h"
#include "Vector2D.h"
#include "Transform.h"
#include "GameObject.h"
#include "GameObjectFactory.h"
#include "Sprite.h"
#include "Physics.h"
#include "Collision.h"
#include "EnemyBehaviour.h"
#include "player.h"
#include "Health.h"
#include "Animation.h"
#include "LightningManager.h"
#include "SoundEffects.h"
#include "LevelOverseer.h"
#include "ParticleEmitter.h"
#include "PlayerAbilities.h"
#include "Random.h"
//------------------------------------------------------------------------------
// Private Constants:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Private Structures:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Variables:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Private Variables:
//------------------------------------------------------------------------------
static const float gruntSpeed = 200.0f;
static const float BruteSpeed = 100.0f;
static const float GoombaSpeed = 350.0f;
static const float RangedSpeed = 300.0f;

//------------------------------------------------------------------------------
// Private Function Declarations:
//------------------------------------------------------------------------------
void setEnemyState(Enemy* enemy, EnemyState newState);
void EnemyReactionToPlayerInDetectionRange(Enemy* enemy, Player* player, float dt);
void EnemyReactionToPlayerInChaseRange(Enemy* enemy, Player* player, float dt);
void EnemyReactionToPlayerInAttackRange(Enemy* enemy, Player* player, float dt);
void EnemyReactionTohittingWall(Enemy* enemy, Player* player, float dt);
//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------

void EnemyDetectionResolve(Enemy* enemy, Player* player, Behaviour newBehaviour) {

	if (enemy->enemyObject)
	{
		(player);
		TransformPtr enemyTransform = GameObjectGetTransform(enemy->enemyObject);
		Vector2D enemyPos = *TransformGetTranslation(enemyTransform);
		PhysicsPtr physics = GameObjectGetPhysics(enemy->enemyObject);
		Vector2D velocity = *PhysicsGetVelocity(physics);
		CollisionRecordPtr collision = GameObjectGetCollisionRecord(enemy->enemyObject);
		CollisionType hCol = *getHorizontalCollision(collision);
		CollisionType vCol = *getVerticalCollision(collision);
		Vector2D flip = *TransformGetScale(enemyTransform);

		TextManagerUpdateText(&enemy->text, " ");


		if (EnemyIsGrunt(enemy->type))
		{
			enemy->detectionCol.Speed = gruntSpeed;
		}
		else if (EnemyIsBrute(enemy->type))
		{
			enemy->detectionCol.Speed = BruteSpeed;
		}
		else if (EnemyIsGoomba(enemy->type))
		{
			enemy->detectionCol.Speed = GoombaSpeed;
		}
		else if (EnemyIsRanged(enemy->type))
		{
			enemy->detectionCol.Speed = RangedSpeed;
		}


		bool notHit = !GameObjectisHit(enemy->enemyObject);
		bool isNotDying = !GameObjectisDying(enemy->enemyObject);


		enemy->behaviour = newBehaviour;
		switch (enemy->behaviour)
		{
		case Patrolling:
			enemy->detectionCol.canMove[left] = true;
			enemy->detectionCol.canMove[right] = true;
			enemy->timer.searchTimer = 10.0f;
			//enemyWaitTimer = 1.0f;

			if (velocity.x != enemy->detectionCol.Speed && velocity.x != -enemy->detectionCol.Speed) {
				if (vCol == 1) {
					if (notHit && isNotDying)
						velocity.x = enemy->detectionCol.Speed;
				}
				else
				{
					if (notHit && isNotDying)
						velocity.x = 0;
				}
			}
			if (enemy->state != MOVING && enemy->state != SLAIN)
			{
				setEnemyState(enemy, MOVING);
			}
			break;
			case Investigating:
				
				if (enemy->state != MOVING && enemy->state != SLAIN)
				{
					setEnemyState(enemy, MOVING);
				}
				TextManagerUpdateText(&enemy->text, "!");
				TextManagerSetTranslation(&enemy->text, enemyPos.x, enemyPos.y + 75.0f);

				if (!hCol)
				{
					if (enemy->detectionCol.canMove[right])
					{
						if (enemyPos.x < enemy->detectionCol.lastKnowPos.x - 100 && enemy->detectionCol.canMove[right])
						{
							enemy->moveDir = right;
						}
					}

					if (enemy->detectionCol.canMove[left])
					{
						if (enemyPos.x > enemy->detectionCol.lastKnowPos.x + 100 && enemy->detectionCol.canMove[left])
						{
							enemy->moveDir = left;
						}
					}
				}

				if (enemy->timer.searchTimer > 0)
				{


					if (!hCol)
					{
						if (enemy->moveDir == right)
						{
							if (notHit && isNotDying)
								velocity.x = enemy->detectionCol.dist / 2;
						}
						else if (enemy->moveDir == left )
						{
							if (notHit && isNotDying)
								velocity.x = -enemy->detectionCol.dist / 2;
						}
					}
					else 
					{
						if (enemy->moveDir == right)
						{
							enemy->detectionCol.canMove[right] = false;
							enemy->moveDir = left;
						}
						else if (enemy->moveDir == left)
						{
							enemy->detectionCol.canMove[left] = false;

							enemy->moveDir = right;
						}

						enemy->detectionCol.lastKnowPos.x = enemyPos.x;
					}
				}

				if (enemy->timer.searchTimer <= 0)
				{
					enemy->alertStatus = AreaSecure;
					AlertStatus(enemy,player, AreaSecure, 0);
				}

				if (enemy->moveDir == none)
				{
					if (notHit && isNotDying)
						velocity.x = 0.0f;
				}
				break;
			case Break:
				//TextManagerUpdateText(&enemy->text, " ");
				enemy->timer.searchTimer = 10.0f;
				
					if (notHit && isNotDying)
						velocity.x = 0;

					if (enemy->state != SLAIN)
					{
						setEnemyState(enemy, INACTIVE);
					}

				break;

			case Rushing:
				SoundEffectsStopAdvanced(enemy->enemyObject);
				enemy->alertStatus = Contact;
				//enemyWaitTimer = 1.0f;
				TextManagerUpdateText(&enemy->text, " ");
				setEnemyState(enemy, MOVING);
			
					if (!hCol)
					{
						if (enemy->moveDir == right)
						{
							if (notHit && isNotDying)
								velocity.x = 1.5f * enemy->detectionCol.Speed;
						}
						if (enemy->moveDir == left)
						{
							if (notHit && isNotDying)
								velocity.x = 1.5f * -enemy->detectionCol.Speed;
						}
					}
					else
					{
						if (EnemyIsRanged(enemy->type))
						{
							EnemyReactionToPlayerInAttackRange(enemy, player, GetDt());
						}
						else
						{
							if (hCol == 4 && enemy->moveDir == left)
							{
								enemy->detectionCol.canChase = false;
								EnemyReactionTohittingWall(enemy, player, GetDt());
							}
							else if(hCol == 8 && enemy->moveDir == right)
							{
								enemy->detectionCol.canChase = false;
								EnemyReactionTohittingWall(enemy, player, GetDt());
							}
							else
							{
								enemy->detectionCol.canChase = true;
							}
					
							velocity.x = 0;
						}
					}

				break;
			case Attacking:
				enemy->alertStatus = Contact;
				if (enemy->state != HOSTILE && enemy->state != SLAIN)
				{
					if (enemy->moveDir == right)
					{
						if (flip.x > 0)
						{
							flip.x = -flip.x;
						}
					}
					if (enemy->moveDir == left)
					{
						if (flip.x <= 0)
						{
							flip.x = -flip.x;
						}
					}

					setEnemyState(enemy, HOSTILE);
					SoundEffectsPlayAdvanced(enemy->enemyObject);
					GameObjectPtr playerObj = GetPlayerObj();
					if (getPlayerState() != 8)
					{
						if (getElement() == EARTH)
						{
							//no nothing
						}
						else if (!GameObjectisHit(playerObj))
						{
							float scale = 0;

							if (EnemyIsGoomba(enemy->type))
							{
								scale = 2.0f;
							}
							if (EnemyIsGrunt(enemy->type))
							{
								scale = 4.0f;
							}
							if (EnemyIsBrute(enemy->type))
							{
								scale = 6.0f;
							}

							GameObjectPushBack(playerObj, enemy->enemyObject, scale);
							GameObjectSetHitTimer(playerObj, 1.0f);
							lightingKill();
						}
					}
				}
				
				if (notHit && isNotDying)
					velocity.x = 0;

				break;

			case Dying:
				if (notHit)
					velocity.x = 0;
				if (enemy->state != SLAIN)
				{
					setEnemyState(enemy, SLAIN);
				}
				break;
			case SpecialBehaviour:

				if (enemy->moveDir == right)
				{
					if (flip.x > 0)
					{
						flip.x = -flip.x;
					}
				}
				if (enemy->moveDir == left)
				{
					if (flip.x <= 0)
					{
						flip.x = -flip.x;
					}
				}

				if (EnemyIsBrute)
				{
					if (enemy->moveDir == right)
					{
						if (notHit && isNotDying)
							velocity.x = 0.75f * enemy->detectionCol.Speed;
					}
					if (enemy->moveDir == left)
					{
						if (notHit && isNotDying)
							velocity.x = 0.75f * -enemy->detectionCol.Speed;
					}
				}
				else
				{
					velocity.x = 0;
				}

				if (enemy->state != SPECIALACTION)
				{
					setEnemyState(enemy, SPECIALACTION);
				}
				break;
		default:
			break;
		}

		if (hCol == 4 || hCol == 8) {
			if (enemy->behaviour != Attacking &&
				enemy->behaviour != Break)
			{
				velocity.x = -velocity.x;
			}
		}

		if (velocity.x < 0)
		{
			if (flip.x < 0)
			{
				flip.x = -flip.x;
			}
		}
		if (velocity.x > 0)
		{
			if (flip.x > 0)
			{
				flip.x = -flip.x;
			}
		}

		TransformSetScale(enemyTransform, &flip);
		PhysicsSetVelocity(physics, &velocity);
	}
}

bool EnemyDetectionCheck(Enemy* enemy, GameObjectPtr obj)
{
	if (enemy && obj)
	{
		TransformPtr playerTransform = GameObjectGetTransform(obj);
		TransformPtr enemyTransform = GameObjectGetTransform(enemy->enemyObject);

		if (playerTransform && enemyTransform)
		{
			Vector2D objPos = *TransformGetTranslation(playerTransform);
			Vector2D enemyPos = *TransformGetTranslation(enemyTransform);

			Vector2D objScale = *TransformGetScale(playerTransform);
			Vector2D enemyScale = *TransformGetScale(enemyTransform);

			Vector2D scaleDiff;
			Vector2DSub(&scaleDiff, &objScale, &enemyScale);


			Vector2D distVec;
			Vector2DSub(&distVec, &objPos, &enemyPos);
			enemy->detectionCol.dist = Vector2DDistance(&objPos, &enemyPos);

			Vector2DSet(&distVec, distVec.x, distVec.y - scaleDiff.y / 2);



			//Vector2D visionTopVtx;
			//Vector2DMakeFromDegScalar(&visionTopVtx, enemy->detectionCol.detectionRange, enemy->detectionCol.angleOfSight);
			////Vector2DAdd(&visionTopVtx, &visionTopVtx, &enemyPos);

			//Vector2D visionBotVtx;
			//Vector2DMakeFromDegScalar(&visionBotVtx, enemy->detectionCol.detectionRange, enemy->detectionCol.angleOfSight);
			////Vector2DAdd(&visionBotVtx, &visionBotVtx, &enemyPos);

			//enemy->detectionCol.fieldOfView = 180.0f -Vector2DAngleBetweenDeg(&visionBotVtx, &visionTopVtx);

			enemy->detectionCol.objApproachAngle = fabsf(Vector2DToAngleDeg(&distVec));



			if (enemy->detectionCol.objApproachAngle >= 150)
			{
				enemy->detectionCol.objApproachAngle = enemy->detectionCol.objApproachAngle - 180.0f;
			}

			//AESysPrintf("%f\n", enemy->detectionCol.objApproachAngle);


			if (enemy->detectionCol.dist <= enemy->detectionCol.detectionRange &&
				fabsf(enemy->detectionCol.objApproachAngle) <= enemy->detectionCol.angleOfSight &&
				(objPos.y <= (enemyPos.y + 50) &&
					objPos.y >= (enemyPos.y - 50)))
			{
				return true;
			}
			else
			{
				return false;
			}
		}
	}
	return -1;
}

void EnemyDetectionStage(Enemy* enemy, Player* player, float dt)
{
	if (player->playerObject && enemy->enemyObject)
	{
		if (enemy->behaviour != Dying && player->currState != 7 && enemy->behaviour != SpecialBehaviour)
		{
			if (EnemyDetectionCheck(enemy, player->playerObject))
			{
				if (enemy->detectionCol.dist <= enemy->detectionCol.detectionRange && enemy->detectionCol.dist > enemy->detectionCol.chaseRange)
				{
					if (fabsf(enemy->detectionCol.objApproachAngle) <= enemy->detectionCol.angleOfSight)
					{
						if (EnemyIsRanged(enemy->type))
						{
							EnemyReactionToPlayerInAttackRange(enemy, player, dt);
						}
						else
						{
							if (enemy->alertStatus != Contact)
							{
								EnemyReactionToPlayerInDetectionRange(enemy, player, dt);
							}
							else
							{
								EnemyReactionToPlayerInChaseRange(enemy, player, dt);
							}
						}
					}
				}

				else if (enemy->detectionCol.dist <= enemy->detectionCol.chaseRange && enemy->detectionCol.dist > enemy->detectionCol.attackRange)
				{
					if (fabsf(enemy->detectionCol.objApproachAngle) <= enemy->detectionCol.angleOfSight)
					{
						EnemyReactionToPlayerInChaseRange(enemy, player, dt);
					}
				}

				else if (enemy->detectionCol.dist <= enemy->detectionCol.attackRange)
				{
					if (fabsf(enemy->detectionCol.objApproachAngle) <= enemy->detectionCol.angleOfSight)
					{
						if (EnemyIsRanged(enemy->type))
						{
							EnemyReactionToPlayerInDetectionRange(enemy, player, dt);
						}
						else
						{
							EnemyReactionToPlayerInAttackRange(enemy, player, dt);
						}
					}
				}
			}
			else
			{
				enemy->detectionCol.canChase = true;
				AlertStatus(enemy, player, Searching, dt);
				enemy->timer.enemyWaitTimer = 1.0f;
			}

			if (player->currState == 7)
			{
				if (enemy->behaviour != Break)
				{
					EnemyDetectionResolve(enemy, player, Break);
				}
			}

			if (enemy->timer.enemyAttackTimer < 0)
			{
				//EnemyDetectionResolve(enemy, player, Break);
				if (EnemyIsGrunt(enemy->type) || EnemyIsBrute(enemy->type))
				{
					EnemyReactionToPlayerInChaseRange(enemy, player, dt);
				}

				if (EnemyIsRanged)
					enemy->timer.enemyAttackTimer = 1.0f;
				else
					enemy->timer.enemyAttackTimer = 1.25f;
			}
		}
	}
}

void AlertStatus(Enemy* enemy, Player* player, EnemyAlertStatus newStatus, float dt)
{
	switch (newStatus)
	{
	case AreaSecure:
		if (enemy->alertStatus == AreaSecure)
		{
			EnemyDetectionResolve(enemy, player, Patrolling);
		}
		enemy->detectionCol.canMove[left] = true;
		enemy->detectionCol.canMove[right] = true;
		enemy->detectionCol.canChase = true;
		break;
	case Searching:
		if (enemy->alertStatus == Contact || enemy->alertStatus == Sighted)
		{
			EnemyDetectionResolve(enemy, player, Investigating);

			if (enemy->timer.searchTimer > 0)
			{
				//TextManagerUpdateText(&enemy->text, " ");
				enemy->timer.searchTimer -= dt;
			}


		}
		else
		{
			TextManagerUpdateText(&enemy->text, " ");
			enemy->alertStatus = AreaSecure;
			EnemyDetectionResolve(enemy, player, Patrolling);
			enemy->timer.enemyWaitTimer = 1.0f;
		}
		break;
	default:
		break;
	}
}

// Private Functions:
//------------------------------------------------------------------------------

void setEnemyState(Enemy* enemy, EnemyState newState)
{
	if (enemy->enemyObject)
	{
		float duration;
		SpritePtr sprite = GameObjectGetSprite(enemy->enemyObject);
		AnimationPtr animation = GameObjectGetAnimation(enemy->enemyObject);
		if (enemy->state != newState)
		{
			enemy->state = newState;


			switch (newState)
			{
			case INACTIVE:
				enemy->anim = InactiveAnim;

				if (EnemyIsBrute(enemy->type))
				{
					SpriteSetMesh(sprite, enemy->sprite.vertexList[_1x1]);
					SpriteSetSpriteSource(sprite, enemy->sprite.spriteSrc[INACTIVE]);
					AnimationPlay(animation, 1, 0.0f, false);
				}
				if (EnemyIsGoomba(enemy->type))
				{
					SpriteSetMesh(sprite, enemy->sprite.vertexList[_1x1]);
					SpriteSetSpriteSource(sprite, enemy->sprite.spriteSrc[INACTIVE]);
					AnimationPlay(animation, 1, 0.0f, false);
				}
				if (EnemyIsGrunt(enemy->type))
				{
					SpriteSetMesh(sprite, enemy->sprite.vertexList[_1x1]);
					SpriteSetSpriteSource(sprite, enemy->sprite.spriteSrc[INACTIVE]);
					AnimationPlay(animation, 1, 0.0f, false);
				}
				if (EnemyIsRanged(enemy->type))
				{
					SpriteSetMesh(sprite, enemy->sprite.vertexList[_1x1]);
					SpriteSetSpriteSource(sprite, enemy->sprite.spriteSrc[INACTIVE]);
					AnimationPlay(animation, 1, 0.0f, false);
				}
				break;
			case MOVING:
				enemy->anim = MovingAnim;

				if (EnemyIsBrute(enemy->type))
				{
					SpriteSetMesh(sprite, enemy->sprite.vertexList[_3x3]);
					SpriteSetSpriteSource(sprite, enemy->sprite.spriteSrc[MOVING]);
					AnimationPlay(animation, 7, 0.1f, true);
				}
				if (EnemyIsGoomba(enemy->type))
				{
					SpriteSetMesh(sprite, enemy->sprite.vertexList[_2x2]);
					SpriteSetSpriteSource(sprite, enemy->sprite.spriteSrc[MOVING]);
					AnimationPlay(animation, 4, 0.05f, true);
				}
				if (EnemyIsGrunt(enemy->type))
				{
					SpriteSetMesh(sprite, enemy->sprite.vertexList[_3x3]);
					SpriteSetSpriteSource(sprite, enemy->sprite.spriteSrc[MOVING]);
					AnimationPlay(animation, 8, 0.1f, true);
				}
				if (EnemyIsRanged(enemy->type))
				{
					SpriteSetMesh(sprite, enemy->sprite.vertexList[_3x2]);
					SpriteSetSpriteSource(sprite, enemy->sprite.spriteSrc[MOVING]);
					AnimationPlay(animation, 5, 0.1f, true);
				}
				break;
			case HOSTILE:
				enemy->anim = HostileAnim;
				if (EnemyIsBrute(enemy->type))
				{
					if (enemy->type == BRUTE)
					{
						SpriteSetMesh(sprite, enemy->sprite.vertexList[_3x2]);
						SpriteSetSpriteSource(sprite, enemy->sprite.spriteSrc[HOSTILE]);
						AnimationPlay(animation, 6, 0.05f, false);
					}
					else {
						SpriteSetMesh(sprite, enemy->sprite.vertexList[_3x3]);
						SpriteSetSpriteSource(sprite, enemy->sprite.spriteSrc[HOSTILE]);
						AnimationPlay(animation, 8, 0.05f, false);
					}
				}
				if (EnemyIsGoomba(enemy->type))
				{
					SpriteSetMesh(sprite, enemy->sprite.vertexList[_2x2]);
					SpriteSetSpriteSource(sprite, enemy->sprite.spriteSrc[MOVING]);
					AnimationPlay(animation, 4, 0.05f, true);
				}
				if (EnemyIsGrunt(enemy->type))
				{
					SpriteSetMesh(sprite, enemy->sprite.vertexList[_3x2]);
					SpriteSetSpriteSource(sprite, enemy->sprite.spriteSrc[HOSTILE]);
					AnimationPlay(animation, 5, 0.05f, false);
				}
				if (EnemyIsRanged(enemy->type))
				{
					SpriteSetMesh(sprite, enemy->sprite.vertexList[_3x3]);
					SpriteSetSpriteSource(sprite, enemy->sprite.spriteSrc[HOSTILE]);
					AnimationPlay(animation, 7, 0.05f, false);
				}
				break;

			case SLAIN:
				duration = GameObjectGetHitTimer(enemy->enemyObject) / 9;
				enemy->anim = HostileAnim;

				if (EnemyIsBrute(enemy->type))
				{
					duration = GameObjectGetHitTimer(enemy->enemyObject) / 12;
					SpriteSetMesh(sprite, enemy->sprite.vertexList[_4x3]);
					SpriteSetSpriteSource(sprite, enemy->sprite.spriteSrc[SLAIN]);
					AnimationPlay(animation, 12, duration, false);
				}
				if (EnemyIsGoomba(enemy->type))
				{
					duration = GameObjectGetHitTimer(enemy->enemyObject) / 9;
					SpriteSetMesh(sprite, enemy->sprite.vertexList[_3x3]);
					SpriteSetSpriteSource(sprite, enemy->sprite.spriteSrc[SLAIN]);
					AnimationPlay(animation, 9, duration, false);
				}
				if (EnemyIsGrunt(enemy->type))
				{
					duration = GameObjectGetHitTimer(enemy->enemyObject) / 9;
					SpriteSetMesh(sprite, enemy->sprite.vertexList[_3x3]);
					SpriteSetSpriteSource(sprite, enemy->sprite.spriteSrc[SLAIN]);
					AnimationPlay(animation, 9, duration, false);
				}
				if (EnemyIsRanged(enemy->type))
				{
					duration = GameObjectGetHitTimer(enemy->enemyObject) / 12;
					SpriteSetMesh(sprite, enemy->sprite.vertexList[_4x3]);
					SpriteSetSpriteSource(sprite, enemy->sprite.spriteSrc[SLAIN]);
					AnimationPlay(animation, 12, duration, false);
				}
				break;

			case SPECIALACTION:
				enemy->anim = SpecialAnim;

				if (EnemyIsBrute(enemy->type))
				{
					SpriteSetMesh(sprite, enemy->sprite.vertexList[_3x2]);
					SpriteSetSpriteSource(sprite, enemy->sprite.spriteSrc[SPECIALACTION]);
					AnimationPlay(animation, 5, 0.25f, true);
				}
				//if (EnemyIsGoomba(enemy->type))
				//{
				//	duration = GameObjectGetHitTimer(enemy->enemyObject) / 9;
				//	SpriteSetMesh(sprite, enemy->sprite.vertexList[_3x3]);
				//	SpriteSetSpriteSource(sprite, enemy->sprite.spriteSrc[SLAIN]);
				//	AnimationPlay(animation, 9, duration, false);
				//}
				if (EnemyIsGrunt(enemy->type))
				{
					SpriteSetMesh(sprite, enemy->sprite.vertexList[_2x2]);
					SpriteSetSpriteSource(sprite, enemy->sprite.spriteSrc[SPECIALACTION]);
					AnimationPlay(animation, 3, 0.1f, true);
				}
				//if (EnemyIsRanged(enemy->type))
				//{
				//	duration = GameObjectGetHitTimer(enemy->enemyObject) / 12;
				//	SpriteSetMesh(sprite, enemy->sprite.vertexList[_4x3]);
				//	SpriteSetSpriteSource(sprite, enemy->sprite.spriteSrc[SLAIN]);
				//	AnimationPlay(animation, 12, duration, false);
				//}
				break;
			default:
				break;
			}
		}
	}
}
void EnemyReactionToPlayerInDetectionRange(Enemy* enemy, Player* player, float dt)
{
	if (enemy->enemyObject && player->playerObject)
	{
		Vector2D objPos = *TransformGetTranslation(GameObjectGetTransform(player->playerObject));
		Vector2D enemyPos = *TransformGetTranslation(GameObjectGetTransform(enemy->enemyObject));

		TextManagerSetTranslation(&enemy->text, enemyPos.x, enemyPos.y + 75);


		enemy->alertStatus = Sighted;


			if (enemy->timer.enemyWaitTimer >= 0)
			{
				if (enemy->behaviour != Break)
				{
					if (enemyPos.x < objPos.x)
					{
						enemy->moveDir = right;
					}
					else
					{
						enemy->moveDir = left;
					}

					EnemyDetectionResolve(enemy, player, Break);
					TextManagerUpdateText(&enemy->text, "!");
					TextManagerSetTranslation(&enemy->text, enemyPos.x, enemyPos.y + 75);
				}

				enemy->timer.enemyWaitTimer -= dt;
			}

			if (enemy->timer.enemyWaitTimer < 0)
			{
				enemy->detectionCol.canChase = true;
				TextManagerUpdateText(&enemy->text, " ");
				EnemyReactionToPlayerInChaseRange(enemy, player, dt);
				enemy->alertStatus = Contact;
				enemy->timer.enemyWaitTimer = 0;

			}

		
		if (enemy->behaviour == Attacking)
		{
			if (enemy->timer.enemyAttackTimer < 0.5f)
			{
				if (enemy->behaviour != Break)
				{
					EnemyDetectionResolve(enemy, player, Break);
				}
			}
		}

		if (enemy->timer.enemyAttackTimer > 0)
		{
			enemy->timer.enemyAttackTimer -= dt;
		}

		enemy->detectionCol.lastKnowPos = objPos;
	}
}
void EnemyReactionToPlayerInChaseRange(Enemy* enemy, Player* player, float dt)
{


	if (enemy->enemyObject && player->playerObject)
	{
		if (enemy->detectionCol.canChase)
		{
			Vector2D objPos = *TransformGetTranslation(GameObjectGetTransform(player->playerObject));
			Vector2D enemyPos = *TransformGetTranslation(GameObjectGetTransform(enemy->enemyObject));

			if (EnemyIsRanged(enemy->type))
			{
				enemy->timer.enemyWaitTimer = 1.0f;
				if (enemyPos.x < objPos.x)
				{
					enemy->moveDir = left;
				}
				else
				{
					enemy->moveDir = right;
				}
			}
			else
			{
				if (enemyPos.x < objPos.x)
				{
					enemy->moveDir = right;
				}
				else
				{
					enemy->moveDir = left;
				}
			}

			if (enemy->behaviour != Attacking)
			{
				EnemyDetectionResolve(enemy, player, Rushing);
			}

			if (enemy->behaviour == Attacking)
			{
				if (enemy->timer.enemyAttackTimer < 0.5f)
				{
					if (enemy->behaviour != Break)
					{
						EnemyDetectionResolve(enemy, player, Break);
					}
				}
			}

			enemy->detectionCol.lastKnowPos = objPos;



			if (enemy->timer.enemyAttackTimer > 0)
			{
				enemy->timer.enemyAttackTimer -= dt;
			}
		}
		else
		{
			if (enemy->behaviour != Break)
			{
				EnemyDetectionResolve(enemy, player, Break);
			}
		}
	}
}
void EnemyReactionToPlayerInAttackRange(Enemy* enemy, Player* player, float dt)
{
	if (enemy->enemyObject && player->playerObject)
	{
		enemy->detectionCol.canChase = true;

		Vector2D objPos = *TransformGetTranslation(GameObjectGetTransform(player->playerObject));
		Vector2D enemyPos = *TransformGetTranslation(GameObjectGetTransform(enemy->enemyObject));

		//enemy->alertStatus = Sighted;
		enemy->detectionCol.lastKnowPos = objPos;

		if (enemyPos.x < objPos.x)
		{
			enemy->moveDir = right;
		}
		else
		{
			enemy->moveDir = left;
		}


		if (enemy->timer.enemyAttackTimer > 0)
		{
			enemy->timer.enemyAttackTimer -= dt;
		}

		if (enemy->timer.enemyAttackTimer < 1.0f && enemy->timer.enemyAttackTimer >= 0.5f)
		{
			if (enemy->behaviour != Attacking)
			{
				if (getPlayerState() != 8)
				{
					EnemyDetectionResolve(enemy, player, Attacking);
					if (EnemyIsRanged(enemy->type))
					{
						Vector2D velo = { 0,0 };
						if (enemyPos.x < objPos.x)
						{
							velo.x = 750;
							velo.y = 0;
						}
						else
						{
							velo.x = -750;
							velo.y = 0;
						}
						BulletManagerSpawn(&enemy->arrows, enemyPos, velo);
					}

					int particleMultiplier = 0;
					if (getElement() == EARTH && (getPlayerStance() == Charged || getPlayerStance() == WindUp || getPlayerStance() == Release))
					{
						if (EnemyIsGoomba(enemy->type))
						{
							GameObjectUpdateLives(player->playerObject, -1);
							particleMultiplier = 1;
						}
						if (EnemyIsGrunt(enemy->type))
						{
							GameObjectUpdateLives(player->playerObject, -3);
							particleMultiplier = 2;
						}
						if (EnemyIsBrute(enemy->type))
						{
							GameObjectUpdateLives(player->playerObject, -6);
							particleMultiplier = 3;
						}
					}
					else
					{
						if (EnemyIsGoomba(enemy->type))
						{
							GameObjectUpdateLives(player->playerObject, -3);
							particleMultiplier = 1;
						}
						if (EnemyIsGrunt(enemy->type))
						{
							GameObjectUpdateLives(player->playerObject, -7);
							particleMultiplier = 2;
						}
						if (EnemyIsBrute(enemy->type))
						{
							GameObjectUpdateLives(player->playerObject, -12);
							particleMultiplier = 3;
						}
					}
					EmitterPtr emitter = GameObjectGetParticleEmitter(enemy->enemyObject);
					for (int i = 0; i < 5 * particleMultiplier; ++i)
					{
						if (EnemyIsFireType(enemy->type) && enemy->moveDir == right)
							ParticleEmittterSpawn(emitter, ParticleEmitterSpawnAttackRight, ParticleEmitterUpdateGravity, 1.25f, 1);

						if (EnemyIsLightningType(enemy->type) && enemy->moveDir == right)
							ParticleEmittterSpawn(emitter, ParticleEmitterSpawnAttackRight, ParticleEmitterUpdateGravity, 1.25f, 1);

						if (EnemyIsEarthType(enemy->type) && enemy->moveDir == right)
							ParticleEmittterSpawn(emitter, ParticleEmitterSpawnAttackRight, ParticleEmitterUpdateGravity, 1.25f, 1);

						if (EnemyIsFireType(enemy->type) && enemy->moveDir == left)
							ParticleEmittterSpawn(emitter, ParticleEmitterSpawnAttackLeft, ParticleEmitterUpdateGravity, 1.25f, 1);

						if (EnemyIsLightningType(enemy->type) && enemy->moveDir == left)
							ParticleEmittterSpawn(emitter, ParticleEmitterSpawnAttackLeft, ParticleEmitterUpdateGravity, 1.25f, 1);

						if (EnemyIsEarthType(enemy->type) && enemy->moveDir == left)
							ParticleEmittterSpawn(emitter, ParticleEmitterSpawnAttackLeft, ParticleEmitterUpdateGravity, 1.25f, 1);
					}
				}
			}
		}
		if (enemy->timer.enemyAttackTimer < 0.5f)
		{
			EnemyDetectionResolve(enemy, player, Break);
		}



		if (enemy->timer.enemyAttackTimer < 0)
		{
			EnemyDetectionResolve(enemy, player, Break);
			if (EnemyIsGrunt(enemy->type) || EnemyIsBrute(enemy->type))
			{
				EnemyReactionToPlayerInChaseRange(enemy, player, dt);
			}

			if (EnemyIsRanged)
				enemy->timer.enemyAttackTimer = 1.0f;
			else
				enemy->timer.enemyAttackTimer = 1.25f;
		}

	}
}

void EnemyReactionTohittingWall(Enemy* enemy, Player* player, float dt)

{
	(dt);
	if (!enemy->detectionCol.canChase)
	{
		if (enemy->behaviour != Break)
		{
			EnemyDetectionResolve(enemy, player, Break);
		}
	}
}

void EnemySpecialActionController(Enemy* enemy, Player* player)
{


	if (GameObjectisHit(enemy->enemyObject))
	{ 
		if (EnemyIsGrunt(enemy->type))
		{
				enemy->detectionCol.collidingAbility = GameObjectGetElelementCollisionType(enemy->enemyObject);
				enemy->detectionCol.actionChance = RandomRange(0, 400);
				enemy->timer.specialActionTimer = 0.75f;

				switch (enemy->type)
				{
				case EGRUNT:
					if (enemy->detectionCol.collidingAbility == LCOLLISION)
					{

						if (enemy->detectionCol.actionChance <= 10)
						{
							if (enemy->behaviour != SpecialBehaviour)
							{
								GameObjectPushBack(player->playerObject, enemy->enemyObject, 4.0f);
								GameObjectSetHitTimer(player->playerObject, 1.0f);
								GameObjectUpdateLives(enemy->enemyObject, 1);
								GameObjectToggleInvincible(enemy->enemyObject, true);
								EnemyDetectionResolve(enemy, player, SpecialBehaviour);
								lightingKill();
							}
						}
					}
					if (enemy->detectionCol.collidingAbility == ECOLLISION)
					{
						if (enemy->detectionCol.actionChance >= 10 && enemy->detectionCol.actionChance <= 40)
						{
							if (enemy->behaviour != SpecialBehaviour)
							{
								GameObjectPushBack(player->playerObject, enemy->enemyObject, 4.0f);
								GameObjectSetHitTimer(player->playerObject, 1.0f);
								GameObjectUpdateLives(enemy->enemyObject, 100);
								GameObjectToggleInvincible(enemy->enemyObject, true);
								EnemyDetectionResolve(enemy, player, SpecialBehaviour);
								setEarthStrength(0);
							}
						}
					}
					break;
				case LGRUNT:
					if (enemy->detectionCol.collidingAbility == LCOLLISION)
					{
						if (enemy->detectionCol.actionChance >= 10 && enemy->detectionCol.actionChance <= 40)
						{
							if (enemy->behaviour != SpecialBehaviour)
							{
								GameObjectPushBack(player->playerObject, enemy->enemyObject, 4.0f);
								GameObjectSetHitTimer(player->playerObject, 1.0f);
								GameObjectUpdateLives(enemy->enemyObject, 1);
								GameObjectToggleInvincible(enemy->enemyObject, true);
								EnemyDetectionResolve(enemy, player, SpecialBehaviour);
								lightingKill();
							}
						}
					}
					if (enemy->detectionCol.collidingAbility == FCOLLISION)
					{
						if (enemy->detectionCol.actionChance <= 10)
						{
							if (enemy->behaviour != SpecialBehaviour)
							{
								GameObjectUpdateLives(enemy->enemyObject, 45);
								GameObjectToggleInvincible(enemy->enemyObject, true);
								EnemyDetectionResolve(enemy, player, SpecialBehaviour);
							}
						}
					}
					break;
				case FGRUNT:
					if (enemy->detectionCol.collidingAbility == FCOLLISION)
					{
						if (enemy->detectionCol.actionChance >= 10 && enemy->detectionCol.actionChance <= 40)
						{
							if (enemy->behaviour != SpecialBehaviour)
							{
								GameObjectUpdateLives(enemy->enemyObject, 45);
								GameObjectToggleInvincible(enemy->enemyObject, true);
								EnemyDetectionResolve(enemy, player, SpecialBehaviour);

							}
						}
					}
					if (enemy->detectionCol.collidingAbility == ECOLLISION)
					{
						if (enemy->detectionCol.actionChance <= 10)
						{
							if (enemy->behaviour != SpecialBehaviour)
							{
								GameObjectPushBack(player->playerObject, enemy->enemyObject, 4.0f);
								GameObjectSetHitTimer(player->playerObject, 1.0f);
								GameObjectUpdateLives(enemy->enemyObject, 100);
								GameObjectToggleInvincible(enemy->enemyObject, true);
								EnemyDetectionResolve(enemy, player, SpecialBehaviour);
								setEarthStrength(0);
							}
						}
					}
					break;
				default:
					break;
				}


				if (enemy->timer.specialActionTimer > 0)
				{
					enemy->timer.specialActionTimer -= GetDt();
				}

				if (enemy->timer.specialActionTimer < 0)
				{
					GameObjectToggleInvincible(enemy->enemyObject, false);
					enemy->timer.specialActionTimer = 0;
					GameObjectSetElelementCollisionType(enemy->enemyObject, NOCOLLISION);
					EnemyDetectionResolve(enemy, player, Break);
				}
		}
	}


	if (EnemyIsBrute(enemy->type))
	{

		enemy->detectionCol.collidingAbility = GameObjectGetElelementCollisionType(enemy->enemyObject);
		enemy->detectionCol.actionChance = RandomRange(0, 400);

		switch (enemy->type)
		{
		case EBRUTE:
			if (enemy->detectionCol.collidingAbility == LCOLLISION)
			{
				if (GameObjectGetLives(enemy->enemyObject) < (GameObjectGetMaxLives(enemy->enemyObject) / 2))
				{
					if (enemy->detectionCol.actionChance <= 10)
					{
						if (enemy->behaviour != SpecialBehaviour)
						{
							GameObjectPushBack(player->playerObject, enemy->enemyObject, 4.0f);
							GameObjectSetHitTimer(player->playerObject, 1.0f);
							GameObjectToggleInvincible(enemy->enemyObject, true);
							EnemyDetectionResolve(enemy, player, SpecialBehaviour);
							lightingKill();
						}
					} 
				}
			}
			if (enemy->detectionCol.collidingAbility == ECOLLISION)
			{
				if (GameObjectGetLives(enemy->enemyObject) < (GameObjectGetMaxLives(enemy->enemyObject) / 2))
				{
					if (enemy->detectionCol.actionChance >= 10 && enemy->detectionCol.actionChance <= 40)
					{
						if (enemy->behaviour != SpecialBehaviour)
						{
							GameObjectPushBack(player->playerObject, enemy->enemyObject, 4.0f);
							GameObjectSetHitTimer(player->playerObject, 1.0f);
							GameObjectToggleInvincible(enemy->enemyObject, true);
							EnemyDetectionResolve(enemy, player, SpecialBehaviour);
							setEarthStrength(0);
						}
					}
				}
			}
			if (enemy->detectionCol.collidingAbility == FCOLLISION)
			{
				GameObjectToggleInvincible(enemy->enemyObject, false);
			}
			break;
		case LBRUTE:
			if (enemy->detectionCol.collidingAbility == LCOLLISION)
			{
				if (GameObjectGetLives(enemy->enemyObject) < (GameObjectGetMaxLives(enemy->enemyObject) / 2))
				{
					if (enemy->detectionCol.actionChance >= 10 && enemy->detectionCol.actionChance <= 40)
					{
						if (enemy->behaviour != SpecialBehaviour)
						{
							GameObjectPushBack(player->playerObject, enemy->enemyObject, 4.0f);
							GameObjectSetHitTimer(player->playerObject, 1.0f);
							GameObjectToggleInvincible(enemy->enemyObject, true);
							EnemyDetectionResolve(enemy, player, SpecialBehaviour);
							lightingKill();
						}
					}
				}
			}
			if (enemy->detectionCol.collidingAbility == FCOLLISION)
			{

				if (GameObjectGetLives(enemy->enemyObject) < (GameObjectGetMaxLives(enemy->enemyObject) / 2))
				{
					if (enemy->detectionCol.actionChance <= 10)
					{
						if (enemy->behaviour != SpecialBehaviour)
						{
							GameObjectToggleInvincible(enemy->enemyObject, true);
							EnemyDetectionResolve(enemy, player, SpecialBehaviour);
						}
					}
				}
			}
			if (enemy->detectionCol.collidingAbility == ECOLLISION)
			{
				GameObjectToggleInvincible(enemy->enemyObject, false);
			}
			break;
		case FBRUTE:
			if (enemy->detectionCol.collidingAbility == FCOLLISION)
			{
				if (GameObjectGetLives(enemy->enemyObject) < (GameObjectGetMaxLives(enemy->enemyObject) / 2))
				{
					if (enemy->detectionCol.actionChance >= 10 && enemy->detectionCol.actionChance <= 40)
					{
						if (enemy->behaviour != SpecialBehaviour)
						{
							GameObjectToggleInvincible(enemy->enemyObject, true);
							EnemyDetectionResolve(enemy, player, SpecialBehaviour);
						}
					}
				}
			}
			if (enemy->detectionCol.collidingAbility == ECOLLISION)
			{
				if (GameObjectGetLives(enemy->enemyObject) < (GameObjectGetMaxLives(enemy->enemyObject) / 2))
				{
					if (enemy->detectionCol.actionChance <= 10)
					{
						if (enemy->behaviour != SpecialBehaviour)
						{
							GameObjectPushBack(player->playerObject, enemy->enemyObject, 4.0f);
							GameObjectSetHitTimer(player->playerObject, 1.0f);
							GameObjectToggleInvincible(enemy->enemyObject, true);
							EnemyDetectionResolve(enemy, player, SpecialBehaviour);
							setEarthStrength(0);
						}
					}
				}
			}
			if (enemy->detectionCol.collidingAbility == LCOLLISION)
			{
				GameObjectToggleInvincible(enemy->enemyObject, false);
			}
			break;
		}
		
		if (enemy->behaviour == SpecialBehaviour)
		{
			if (EnemyDetectionCheck(enemy, player->playerObject))
			{
				Vector2D objPos = *TransformGetTranslation(GameObjectGetTransform(player->playerObject));
				Vector2D enemyPos = *TransformGetTranslation(GameObjectGetTransform(enemy->enemyObject));

				//enemy->alertStatus = Sighted;
				enemy->detectionCol.lastKnowPos = objPos;

				if (enemyPos.x < objPos.x)
				{
					enemy->moveDir = right;
				}
				else
				{
					enemy->moveDir = left;
				}

				EnemyDetectionResolve(enemy, player, SpecialBehaviour);


				if (enemy->detectionCol.dist <= enemy->detectionCol.attackRange)
				{
					GameObjectToggleInvincible(enemy->enemyObject, false);
					GameObjectSetElelementCollisionType(enemy->enemyObject, NOCOLLISION);
					EnemyDetectionResolve(enemy, player, Break);
				}
			}
		}
	}

	//BulletManagerCheckCollisions(&player->bullet, enemy->enemyObject);
	//AbilitiesCollisionResolve(GetPlayerObj(), enemy->enemyObject);
	//AbilitiesCollisionResolve(GetLightningGameObject(), enemy->enemyObject);
}