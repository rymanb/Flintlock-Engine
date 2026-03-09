//------------------------------------------------------------------------------
//
// Filename: Collision.c
// Authors : Cyrus Bozorgzad
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "AEEngine.h"
#include <stdio.h>
#include <stdlib.h>
#include "Collision.h"
#include "GameObject.h"
#include "Transform.h"
#include "Vector2D.h"
#include "Physics.h"
#include "player.h"
#include "Trace.h"
#include <math.h>
#include "Enemy.h"
#include "Health.h"
#include "Trace.h"
#include "TileSet.h"
#include "Health.h"
#include "MapManager.h"
#include "Boss.h"
#include "Mana.h"
#include "ParticleEmitter.h"
#include "PlayerMovement.h"
#include "PlayerAbilities.h"
#include "Random.h"
//------------------------------------------------------------------------------
// Private Constants:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Private Structures:
//------------------------------------------------------------------------------
typedef enum CollisionType
{
	collisionInvalid = -1,
	NoCollision = 0,

	
	Top = 1,
	Bottom = 2,
	VerticalOverlap = 3,


	Right = 4,
	Left = 8,
	HorizontalOverlap = 12,

}CollisionType;


typedef struct CollisionRecord
{
	Vector2D penetrationDepth;
	CollisionType verticalCollision;
	CollisionType horizontalCollision;
	Vector2D separationVec;
	Vector2D OffsetVec;
	bool isColliding;
	TileType tile;

}CollisionRecord;
//------------------------------------------------------------------------------
// Public Variables:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Private Variables:
//------------------------------------------------------------------------------


//------------------------------------------------------------------------------
// Private Function Declarations:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------


CollisionRecordPtr CollisionRecordCreate(void)
{
	CollisionRecordPtr collisionRecord = calloc(1, sizeof(CollisionRecord));

	if (collisionRecord)
	{
		return collisionRecord;
	}
	else
	{
		return NULL;
	}
}

void CollisionFree(CollisionRecordPtr* collisionRecord)
{
	if (collisionRecord)
	{
		free(*collisionRecord);
		*collisionRecord = NULL;
	}
}


void CollisionInit(GameObjectPtr gameObject)
{
	if (gameObject)
	{
		CollisionRecordPtr collisionRecord = GameObjectGetCollisionRecord(gameObject);
		collisionRecord->verticalCollision = NoCollision;
		collisionRecord->horizontalCollision = NoCollision;
		Vector2DZero(&collisionRecord->penetrationDepth);

		GameObjectSetCollisionRecord(gameObject, collisionRecord);
	}
}

void CollisionUpdate(GameObjectPtr g)
{
		CollisionInit(g);
}


bool CollisionCheck(GameObjectPtr GameObjectA, GameObjectPtr GameObjectB)
{
	if (GameObjectA && GameObjectB)
	{
		if (GameObjectGetCollidable(GameObjectA) == TRUE &&
			GameObjectGetCollidable(GameObjectB) == TRUE)
		{

			TransformPtr transform0 = GameObjectGetHitbox(GameObjectA);
			TransformPtr transform1;
			
			if (!strcmp(GameObjectGetName(GameObjectB), "TileFloor") ||
				!strcmp(GameObjectGetName(GameObjectB), "TilePlatform") ||
				!strcmp(GameObjectGetName(GameObjectB), "TileRightWall") ||
				!strcmp(GameObjectGetName(GameObjectB), "TileLeftWall") || 
				!strcmp(GameObjectGetName(GameObjectB), "TileSpikes") ||
				!strcmp(GameObjectGetName(GameObjectB), "TileCorner0") ||
				!strcmp(GameObjectGetName(GameObjectB), "TileCorner1") ||
				!strcmp(GameObjectGetName(GameObjectB), "TileCorner2") ||
				!strcmp(GameObjectGetName(GameObjectB), "TileCorner3") ||
				!strcmp(GameObjectGetName(GameObjectB), "TileInvisV") ||
				!strcmp(GameObjectGetName(GameObjectB), "TileInvisH"))
			{
				 transform1 = GameObjectGetTransform(GameObjectB);
			}
			else
			{
				transform1 = GameObjectGetHitbox(GameObjectB);
			}


			Vector2D scale0 = *TransformGetScale(transform0);
				Vector2D scale1 = *TransformGetScale(transform1);

			Vector2D translation0 = *TransformGetTranslation(transform0);
			Vector2D translation1 = *TransformGetTranslation(transform1);

			//Calculate the collider size equal to (scale1 + scale2)/2 (size of the box relative to the origin)
			Vector2D colliderSize;


			if (!strcmp(GameObjectGetName(GameObjectA), "Player") &&
				(!strcmp(GameObjectGetName(GameObjectB), "TilePlatform") &&
				  !GameObjectIsPlatformEdge(GameObjectB)) ||
				!strcmp(GameObjectGetName(GameObjectB), "TileFloor"))
			{
				Vector2DSet(&colliderSize, (scale0.x + scale1.x) / 2, (scale0.y + scale1.y) / 2);
			}
			else if (!strcmp(GameObjectGetName(GameObjectA), "Player") && 
					!strcmp(GameObjectGetName(GameObjectB), "TileSpikes"))
			{
				Vector2DSet(&colliderSize, (scale0.x / 2 + (scale1.x * .6f)) / 2, (scale0.y + (scale1.y * .6f)) / 2);
			}
			else if(!strcmp(GameObjectGetName(GameObjectA), "Arrows") &&
					!strcmp(GameObjectGetName(GameObjectB), "Player"))
			{
				Vector2DSet(&colliderSize, (scale0.x/4 + scale1.x/2) / 2, (scale0.y + scale1.y) / 2);
			}
			else
			{
				Vector2DSet(&colliderSize, (scale0.x/2 + scale1.x) / 2, (scale0.y + scale1.y) / 2);
			}


			// calculate offset between the two objects equal to tranlation0 - tranlation1.
			Vector2D OffsetVec;
			Vector2DSet(&OffsetVec, (translation0.x - translation1.x), (translation0.y - translation1.y));

			//calucalte absolute value of the offsets
			Vector2D absOffset;
			Vector2DAbsolute(&absOffset, OffsetVec.x, OffsetVec.y);

			//calculate a vector equal to the absolute offset minus the boxsize (negative means its inside)
			Vector2D separationVec;
			Vector2DSet(&separationVec, (absOffset.x - colliderSize.x), (absOffset.y - colliderSize.y));


			CollisionRecordPtr collisionRecord = GameObjectGetCollisionRecord(GameObjectA);

			SetSeparationVector(collisionRecord, separationVec);
			SetOffsetVector(collisionRecord, OffsetVec);

			GameObjectSetCollisionRecord(GameObjectA, collisionRecord);

			//if either value is positive, there is no intersection.
			if (separationVec.x > 0 || separationVec.y > 0)
			{
				return FALSE;
			}
			else
			{
				return TRUE;
			}			
		}

	}

	return FALSE;
}

void GetCollisionType (GameObjectPtr DynamicGameObject, GameObjectPtr StaticGameObject)
{
	if (DynamicGameObject && StaticGameObject)
	{


		//else if y < x then collision on top or bottom
		//	if offeset y > 0 then its up else its bottom.
		if (CollisionCheck(DynamicGameObject, StaticGameObject))
		{
			CollisionRecordPtr collisionRecord = GameObjectGetCollisionRecord(DynamicGameObject);


			Vector2D offsetDir;
			Vector2DSub(&offsetDir, PhysicsGetOldTranslation(GameObjectGetPhysics(DynamicGameObject)),
				TransformGetTranslation(GameObjectGetTransform(DynamicGameObject)));
			if (GameObjectisHit(DynamicGameObject))
			{
				if (strcmp(GameObjectGetName(DynamicGameObject), "Gabriel"))
  					GameObjectToggleHit(DynamicGameObject, false);
			}
			if(!strcmp(GameObjectGetName(StaticGameObject), "TileSpikes"))
			{
				collisionRecord->tile = SPIKES;
				GameObjectUpdateLives(DynamicGameObject, -100);
			}			
			else if(!strcmp(GameObjectGetName(StaticGameObject), "TileRightWall"))
			{
				if(!GameObjectIsPlatformEdge(StaticGameObject))
				{
					if (!strcmp(GameObjectGetName(DynamicGameObject), "Player"))
						collisionRecord->tile = RIGHTWALL;
				}
			}			
			else if(!strcmp(GameObjectGetName(StaticGameObject), "TileLeftWall"))
			{
				if (!GameObjectIsPlatformEdge(StaticGameObject))
				{
					if (!strcmp(GameObjectGetName(DynamicGameObject), "Player"))
						collisionRecord->tile = LEFTWALL;
				}
			}
			else if (!strcmp(GameObjectGetName(StaticGameObject), "TileCorner0"))
			{
				if (!GameObjectIsPlatformEdge(StaticGameObject))
				{
					if (!strcmp(GameObjectGetName(DynamicGameObject), "Player"))
						collisionRecord->tile = CORNER0;
				}
			}
			else if (!strcmp(GameObjectGetName(StaticGameObject), "TileCorner1"))
			{
				if (!GameObjectIsPlatformEdge(StaticGameObject))
				{
					if (!strcmp(GameObjectGetName(DynamicGameObject), "Player"))
						collisionRecord->tile = CORNER1;
				}
			}
			else if (!strcmp(GameObjectGetName(StaticGameObject), "TileCorner2"))
			{
				if (!GameObjectIsPlatformEdge(StaticGameObject))
				{
					if (!strcmp(GameObjectGetName(DynamicGameObject), "Player"))
						collisionRecord->tile = CORNER2;
				}
			}
			else if (!strcmp(GameObjectGetName(StaticGameObject), "TileCorner3"))
			{
				if (!GameObjectIsPlatformEdge(StaticGameObject))
				{
					if (!strcmp(GameObjectGetName(DynamicGameObject), "Player"))
						collisionRecord->tile = CORNER3;
				}
			}
			else if (!strcmp(GameObjectGetName(StaticGameObject), "TileFloor"))
			{
				collisionRecord->tile = FLOOR;
			}
			else
			{
				collisionRecord->tile = TILEINVALID;
			}

			if (fabsf(GetSeparationVector(collisionRecord).y) < fabsf(GetSeparationVector(collisionRecord).x))
			{
				if (GetOffsetVector(collisionRecord).y > 0)
				{
					if (offsetDir.y > 0)
					{
						if (!strcmp(GameObjectGetName(StaticGameObject), "TileFloor") ||
							!strcmp(GameObjectGetName(StaticGameObject), "TileSpikes") ||
							!strcmp(GameObjectGetName(StaticGameObject), "TilePlatform") ||
							!strcmp(GameObjectGetName(StaticGameObject), "TileCorner0") ||
								!strcmp(GameObjectGetName(StaticGameObject), "TileCorner1") ||
							(!strcmp(GameObjectGetName(StaticGameObject), "TileInvisV") && strcmp(GameObjectGetName(DynamicGameObject), "Player"))
							)
						{
							collisionRecord->verticalCollision = Top;
							collisionRecord->penetrationDepth.y = fabsf(GetSeparationVector(collisionRecord).y);
						}
					}
				}
				else
				{
					if (offsetDir.y < 0)
					{
						if (!strcmp(GameObjectGetName(StaticGameObject), "TilePlatform") ||
							!strcmp(GameObjectGetName(StaticGameObject), "TileFloor") ||
							!strcmp(GameObjectGetName(StaticGameObject), "TileSpikes") ||
							!strcmp(GameObjectGetName(StaticGameObject), "TileCorner2") ||
							!strcmp(GameObjectGetName(StaticGameObject), "TileCorner3") ||
							(!strcmp(GameObjectGetName(StaticGameObject), "TileInvisV") && strcmp(GameObjectGetName(DynamicGameObject), "Player"))
							)
						{
							collisionRecord->verticalCollision = Bottom;
							collisionRecord->penetrationDepth.y = fabsf(GetSeparationVector(collisionRecord).y);
						}
					}
				}
			}

			//else collision is on left or right
			//	if offset x is > 0 the right else left.

			else
			{
				if (GetOffsetVector(collisionRecord).x > 0)
				{
					if (offsetDir.x > 0)
					{
						if (!strcmp(GameObjectGetName(StaticGameObject), "TileRightWall") ||
							!strcmp(GameObjectGetName(StaticGameObject), "TileLeftWall") ||	
							!strcmp(GameObjectGetName(StaticGameObject), "TileSpikes") ||
							!strcmp(GameObjectGetName(StaticGameObject), "TileCorner1") ||
							!strcmp(GameObjectGetName(StaticGameObject), "TileCorner3") ||
							!strcmp(GameObjectGetName(StaticGameObject), "TileCorner0") ||
							!strcmp(GameObjectGetName(StaticGameObject), "TileCorner2") ||
							!strcmp(GameObjectGetName(StaticGameObject), "TileInvisH") ||
							(!strcmp(GameObjectGetName(StaticGameObject), "TilePlatform") &&
							  GameObjectIsPlatformEdge(StaticGameObject)))
						{
							collisionRecord->horizontalCollision = Right;
							collisionRecord->penetrationDepth.x = fabsf(GetSeparationVector(collisionRecord).x);
						}

						if (!strcmp(GameObjectGetName(StaticGameObject), "TileCorner3"))
						{
							printf("hello");
						}
					}
				}
				else
				{
					if (offsetDir.x < 0)
					{
						if (!strcmp(GameObjectGetName(StaticGameObject), "TileLeftWall") ||
							!strcmp(GameObjectGetName(StaticGameObject), "TileRightWall") ||
							!strcmp(GameObjectGetName(StaticGameObject), "TileSpikes") ||
							!strcmp(GameObjectGetName(StaticGameObject), "TileCorner0") ||
							!strcmp(GameObjectGetName(StaticGameObject), "TileCorner2") ||
							!strcmp(GameObjectGetName(StaticGameObject), "TileCorner1") ||
							!strcmp(GameObjectGetName(StaticGameObject), "TileCorner3") ||
							!strcmp(GameObjectGetName(StaticGameObject), "TileInvisH") ||
							(!strcmp(GameObjectGetName(StaticGameObject), "TilePlatform") &&
							  GameObjectIsPlatformEdge(StaticGameObject)))
						{
							collisionRecord->horizontalCollision = Left;
							collisionRecord->penetrationDepth.x = fabsf(GetSeparationVector(collisionRecord).x);
						}

					}
				}
			}

			GameObjectSetCollisionRecord(DynamicGameObject, collisionRecord);
		}
	}
}



void EnvironnementCollisionResolve(GameObjectPtr object)
{
	if (object)
	{
		PhysicsPtr physics = GameObjectGetPhysics(object);
		Vector2D velocity = *PhysicsGetVelocity(physics);
		TransformPtr transform = GameObjectGetTransform(object);
		Vector2D translation = *TransformGetTranslation(transform);
		CollisionRecordPtr collisionRecord = GameObjectGetCollisionRecord(object);
		switch (collisionRecord->horizontalCollision)
		{
		case Left:
			if (!strcmp(GameObjectGetName(object), "Player"))
			{
				if (collisionRecord->tile == SPIKES)
				{
					velocity.x = -velocity.x;
					translation.x = translation.x - collisionRecord->penetrationDepth.x - 1;
					collisionRecord->tile = 0;
					GameObjectUpdateLives(object, -100);
				}
				else
				{
					velocity.x = 0;
					translation.x = translation.x - collisionRecord->penetrationDepth.x - 1;
					//collisionRecord->horizontalCollision = HorizontalOverlap;
				}
			}
			else
			{
				if (collisionRecord->tile == SPIKES)
				{
					GameObjectSetDying(object, true);
				}
				translation.x = translation.x - collisionRecord->penetrationDepth.x - 1;
				//velocity.x = -velocity.x;
				//collisionRecord->horizontalCollision = HorizontalOverlap;
			}
			break;
		case Right:
			if (!strcmp(GameObjectGetName(object), "Player"))
			{
				if (collisionRecord->tile == SPIKES)
				{
					velocity.x = -velocity.x;
					translation.x = translation.x - collisionRecord->penetrationDepth.x - 1;
					collisionRecord->tile = 0;
					GameObjectUpdateLives(object, -100);
				}
				else
				{
					velocity.x = 0;
					translation.x = translation.x + collisionRecord->penetrationDepth.x - 1;
					//collisionRecord->horizontalCollision = HorizontalOverlap;
				}
			}
			else
			{
				if (collisionRecord->tile == SPIKES)
				{
					GameObjectSetDying(object, true);
				}
				translation.x = translation.x + collisionRecord->penetrationDepth.x - 1;
				//velocity.x = -velocity.x;
				//collisionRecord->horizontalCollision = HorizontalOverlap;
			}
			break;
		}
		switch (collisionRecord->verticalCollision)
		{
		case Top:
			if (!strcmp(GameObjectGetName(object), "Player"))
			{
				if (collisionRecord->tile == SPIKES)
				{
					velocity.y = 0;
					translation.y = translation.y + collisionRecord->penetrationDepth.y - 1;
					collisionRecord->tile = 0;
					GameObjectUpdateLives(object, -100);
					
				}
				else
				{
					velocity.y = -0.1f;
					translation.y = translation.y + collisionRecord->penetrationDepth.y - 1;
					setJumpPress(0);
				}
				SetVerticalState(2);
			}
			else
			{
				if (!strcmp(GameObjectGetName(object), "Gabriel"))
				{
					SetBossVerticalPosition(LAND);
				}
				if (collisionRecord->tile == SPIKES)
				{
					GameObjectSetDying(object, true);
				}
				velocity.y = -0.1f;
				translation.y = translation.y + collisionRecord->penetrationDepth.y - 1;
			}
			PhysicsSetAcceleration(physics, resetGravity());
			break;
		case Bottom:
			if (!strcmp(GameObjectGetName(object), "Player"))
			{
				if (collisionRecord->tile == SPIKES)
				{
					velocity.y = 0;
					translation.y = translation.y - collisionRecord->penetrationDepth.y - 1;
					collisionRecord->tile = 0;
					GameObjectUpdateLives(object, - 100);
				}
				else
				{
					if (collisionRecord->tile == SPIKES)
					{
						GameObjectSetDying(object, true);
					}
				}
			}
			velocity.y *= -.3f;
			translation.y = translation.y - collisionRecord->penetrationDepth.y;
			break;
		case NoCollision:
			if (!strcmp(GameObjectGetName(object), "Player"))
			{
				if (velocity.y > 0)
				{
					SetVerticalState(0);
				}
				if (velocity.y < 0)
				{
					SetVerticalState(1);
				}
				if (getPlayerState() == 6)
				{
					PhysicsSetAcceleration(physics, getClimbingGravity());
					TraceMessage("climbing\n");
				}
				PhysicsSetAccelerationY(physics, getGravity()->y);
			}
			else if (!strcmp(GameObjectGetName(object), "Enemy"))
			{
				PhysicsSetAccelerationY(physics, getGravity()->y);
				TraceMessage("gravity\n");
			}
			else if (!strcmp(GameObjectGetName(object), "Gabriel"))
			{

				if (getBossState() == FALLING || getBossState() == RESTING)
				{
					PhysicsSetAccelerationY(physics, getGravity()->y);
				}
				else
				{
					SetBossVerticalPosition(FLY);
				}
			}
			break;
		}


		//velocity.y = AEClamp(velocity.y, -3000.0f, 3000.0f);

		PhysicsSetVelocity(physics, &velocity);
		TransformSetTranslation(transform, &translation);
	}
}

void AbilitiesCollisionResolve(GameObjectPtr GameObjectA, GameObjectPtr GameObjectB)
{
	if (GameObjectA && GameObjectB)
	{
		if (GameObjectGetAlive(GameObjectA) && GameObjectGetAlive(GameObjectB))
		{
			bool isColliding = CollisionCheck(GameObjectA, GameObjectB);
			bool isInvincible = GameObjectisInvincible(GameObjectB);
			if (isColliding)
			{
				AttackingStance stance = getPlayerStance();
				State state = getPlayerState();
				int element = getElement();
				bool earthAttack = (state == 5 && (stance != 1 && stance != 2) && element == 3);
				if ((!strcmp(GameObjectGetName(GameObjectA), "Fireball") ||
					(!strcmp(GameObjectGetName(GameObjectA), "Player") && earthAttack) ||
					!strcmp(GameObjectGetName(GameObjectA), "Lightning")) &&
					!strcmp(GameObjectGetName(GameObjectB), "Enemy"))
				{

					if ((!strcmp(GameObjectGetName(GameObjectA), "Fireball")))
					{
						GameObjectSetElelementCollisionType(GameObjectB, FCOLLISION);
					}		
					else if ((!strcmp(GameObjectGetName(GameObjectA), "Lightning")))
					{
						GameObjectSetElelementCollisionType(GameObjectB, LCOLLISION);  
					}
					else if ((!strcmp(GameObjectGetName(GameObjectA), "Player")))
					{
						GameObjectSetElelementCollisionType(GameObjectB, ECOLLISION);
					}
	

					int enemyType = GameObjectGetType(GameObjectB);
					float pushback = 1;
					float pushbackMultiplier = 1;
					int particleCount = 0;
					float hittimer = 1.0f;

				
						if (!strcmp(GameObjectGetName(GameObjectA), "Fireball") &&
							!strcmp(GameObjectGetName(GameObjectB), "Enemy"))
						{
							if (GameObjectGetAlive(GameObjectA))
							{
								if (!isInvincible)
								{
									if (EnemyIsEarthType(enemyType))
									{
										//GameObjectUpdateLives(GameObjectB, 125);
										GameObjectUpdateLives(GameObjectB, -125);
										pushbackMultiplier = 2.0f;
										particleCount = 40;
									}
									else if (EnemyIsDefaultType(enemyType))
									{
										GameObjectUpdateLives(GameObjectB, -75);
										pushbackMultiplier = 1.5f;

										particleCount = 10;
									}
									else
									{
										GameObjectUpdateLives(GameObjectB, -45);
										pushbackMultiplier = 1.0f;

										particleCount = 0;
									}
									for (int i = 0; i < particleCount; i++)
									{
										ParticleEmittterSpawn(GameObjectGetParticleEmitter(GameObjectA), ParticleEmitterSpawnExplode, ParticleEmitterUpdateGravity, 1.25f, 1);
									}
								}
							}
							GameObjectSetDying(GameObjectA, TRUE);
						}

						else if (!strcmp(GameObjectGetName(GameObjectA), "Lightning") &&
							!strcmp(GameObjectGetName(GameObjectB), "Enemy"))
						{
							if (GameObjectGetAlive(GameObjectA))
							{
								if (!isInvincible)
								{
									if (EnemyIsFireType(GameObjectGetType(GameObjectB)))
									{
										GameObjectUpdateLives(GameObjectB, -4);
										pushbackMultiplier = .1f;
										particleCount = 10;
									}
									else if (EnemyIsDefaultType(GameObjectGetType(GameObjectB)))
									{
										GameObjectUpdateLives(GameObjectB, -3);
										pushbackMultiplier = .1f;
										particleCount = 2;
									}
									else
									{
										GameObjectUpdateLives(GameObjectB, -1);
										pushbackMultiplier = .1f;
										particleCount = 0;
									}
								}
							}
							for (int i = 0; i < particleCount; i++)
							{
								ParticleEmittterSpawn(GameObjectGetParticleEmitter(GameObjectA), ParticleEmitterSpawnExplode, ParticleEmitterUpdateLerp, .3f, .7f);
							}
						}

						else if (!strcmp(GameObjectGetName(GameObjectA), "Player") &&
							!strcmp(GameObjectGetName(GameObjectB), "Enemy"))
						{
							if (!GameObjectisHit(GameObjectB))
							{
								if (!isInvincible)
								{
									int added = getEarthStrength();
									hittimer = 2.0f;
									if (EnemyIsLightningType(GameObjectGetType(GameObjectB)))
									{
										GameObjectUpdateLives(GameObjectB, -(25 + (added * 4)));
										pushbackMultiplier = AEClamp(((float)added / 10), 1.5f, 10.0f);
										particleCount = 40;
									}
									else if (EnemyIsDefaultType(GameObjectGetType(GameObjectB)))
									{
										GameObjectUpdateLives(GameObjectB, -(25 + (added * 3)));
										pushbackMultiplier = AEClamp(((float)added / 15), 1.5f, 10.0f);
										particleCount = 10;
									}
									else
									{
										GameObjectUpdateLives(GameObjectB, -(25 + (added * 2)));
										pushbackMultiplier = AEClamp(((float)added / 20), 1.5f, 10.0f);
										particleCount = 0;
									}
									setEarthStrength(0);
									for (int i = 0; i < particleCount; i++)
									{
										ParticleEmittterSpawn(GameObjectGetParticleEmitter(PlayerGetParticle(EARTH)), ParticleEmitterSpawnExplode, ParticleEmitterUpdateGravity, 1.25f, 1);
									}
								}
							}
						}

						if (!GameObjectisHit(GameObjectB))
						{
							if (pushbackMultiplier)
							{
								if (EnemyIsGoomba(enemyType))
									pushback = 2.5f * pushbackMultiplier;
								if (EnemyIsRanged(enemyType))
									pushback = 2.0f * pushbackMultiplier;
								if (EnemyIsGrunt(enemyType))
									pushback = 1.5f * pushbackMultiplier;
								if (EnemyIsBrute(enemyType))
									pushback = 1.0f * pushbackMultiplier;
							}
							if (!isInvincible)
							{
								GameObjectPushBack(GameObjectB, GameObjectA, pushback);
								GameObjectSetHitTimer(GameObjectB, hittimer);
							}
						}
				}

				if (!strcmp(GameObjectGetName(GameObjectA), "Arrows") &&
					!strcmp(GameObjectGetName(GameObjectB), "Player"))
				{
					if (getPlayerState() != 8)
					{
						if (getElement() != EARTH)
						{
							GameObjectPushBack(GameObjectB, GameObjectA, 4.0f);
							GameObjectSetHitTimer(GameObjectB, 1.0f);
						}
						GameObjectUpdateLives(GameObjectB, -7);
						GameObjectSetDying(GameObjectA, TRUE);
					}
				}
				if (!strcmp(GameObjectGetName(GameObjectA), "HellFire") &&
					!strcmp(GameObjectGetName(GameObjectB), "Player"))
				{
					if (getPlayerState() != 8)
					{
						GameObjectPushBack(GameObjectB, GameObjectA, 4.0f);
						GameObjectSetHitTimer(GameObjectB, 1.0f);
						GameObjectUpdateLives(GameObjectB, -5);
						GameObjectSetDying(GameObjectA, TRUE);
					}
				}
				if (!strcmp(GameObjectGetName(GameObjectA), "EarthSpikes") &&
					!strcmp(GameObjectGetName(GameObjectB), "Player"))
				{
					if (getPlayerState() != 8)
					{
						GameObjectPushBack(GameObjectB, GameObjectA, 4.0f);
						GameObjectSetHitTimer(GameObjectB, 1.0f);
						GameObjectUpdateLives(GameObjectB, -5);
						//GameObjectSetDying(GameObjectA, TRUE);
					}
				}
				if (!strcmp(GameObjectGetName(GameObjectA), "LightningTraps") &&
					!strcmp(GameObjectGetName(GameObjectB), "Player"))
				{
					if (getPlayerState() != 8)
					{
						GameObjectPushBack(GameObjectB, GameObjectA, 4.0f);
						GameObjectSetHitTimer(GameObjectB, 1.0f);
						
						int rand = RandomRange(0, 5);
						if(rand == 0)
							GameObjectUpdateLives(GameObjectB, -1);
						//GameObjectSetDying(GameObjectA, TRUE);
					}
				}
				if (!strcmp(GameObjectGetName(GameObjectA), "VoidBlast") &&
					!strcmp(GameObjectGetName(GameObjectB), "Player"))
				{
					if (getPlayerState() != 8)
					{
						GameObjectPushBack(GameObjectB, GameObjectA, 4.0f);
						GameObjectSetHitTimer(GameObjectB, 1.0f);
						GameObjectUpdateLives(GameObjectB, -7);
						//GameObjectSetDying(GameObjectA, TRUE);
					}
				}
				if (!strcmp(GameObjectGetName(GameObjectA), "Arrows") &&
					!strcmp(GameObjectGetName(GameObjectB), "Fireball"))
				{
					GameObjectSetDying(GameObjectA, TRUE);
					GameObjectSetDying(GameObjectB, TRUE);
				}
				if (!strcmp(GameObjectGetName(GameObjectA), "LightningTraps") &&
					!strcmp(GameObjectGetName(GameObjectB), "Fireball"))
				{
					GameObjectSetDying(GameObjectA, TRUE);
					GameObjectSetDying(GameObjectB, TRUE);
				}
			}
		}
	}
}


void AbilitiesBossCollisionResolve(GameObjectPtr GameObjectA, GameObjectPtr GameObjectB)
{
	if (GameObjectA && GameObjectB)
	{
		if (GameObjectGetAlive(GameObjectA) && GameObjectGetAlive(GameObjectB))
		{
			bool isColliding = CollisionCheck(GameObjectA, GameObjectB);
			if (isColliding)
			{
				if (!strcmp(GameObjectGetName(GameObjectA), "Fireball") &&
					!strcmp(GameObjectGetName(GameObjectB), "Gabriel"))
				{
					if (!GameObjectisHit(GameObjectB))
					{
						if (GameObjectGetAlive(GameObjectA) && !GameObjectisDying(GameObjectA))
						{
							GameObjectUpdateLives(GameObjectB, -30);

							GameObjectSetDying(GameObjectA, TRUE);
							GameObjectSetHitTimer(GameObjectB, .25f);
						}
					}
				}

				if (!strcmp(GameObjectGetName(GameObjectA), "Lightning") &&
					!strcmp(GameObjectGetName(GameObjectB), "Gabriel"))
				{
					if (!GameObjectisHit(GameObjectB))
					{
						if (GameObjectGetAlive(GameObjectA))
						{
							if (GameObjectGetAlive(GameObjectA) && !GameObjectisDying(GameObjectA))
							{
								GameObjectUpdateLives(GameObjectB, -2);
								GameObjectSetHitTimer(GameObjectB, .01f);
							}
						}
					}
				}

				if (!strcmp(GameObjectGetName(GameObjectA), "Player") &&
					!strcmp(GameObjectGetName(GameObjectB), "Gabriel"))
				{
					if (!GameObjectisHit(GameObjectB))
					{
						AttackingStance stance = getPlayerStance();
						State state = getPlayerState();
						int element = getElement();
						bool earthAttack = (state == 5 && (stance != 1 && stance != 2) && element == 3);
						if (earthAttack)
						{
							int added = getEarthStrength();
							GameObjectUpdateLives(GameObjectB, -(25 + (added * 6)));
						}
						GameObjectSetHitTimer(GameObjectB, 1.0f);
					}
				}
			}
		}
	}
}

void AbilitiesBossCollisionResolveMana(GameObjectPtr GameObjectA, GameObjectPtr GameObjectB)
{
	if (GameObjectA && GameObjectB)
	{
		if (GameObjectGetAlive(GameObjectA) && GameObjectGetAlive(GameObjectB))
		{
			bool isColliding = CollisionCheck(GameObjectA, GameObjectB);
			if (isColliding)
			{
				if (!strcmp(GameObjectGetName(GameObjectA), "Fireball") &&
					!strcmp(GameObjectGetName(GameObjectB), "Gabriel"))
				{
					if (!GameObjectisHit(GameObjectB))
					{
						if (GameObjectGetAlive(GameObjectA) && !GameObjectisDying(GameObjectA))
						{
							//decreaseManaByAmountGeneral(GameObjectGetMana(GameObjectB), 25);
							GameObjectUpdateMana(GameObjectB, -30);
							GameObjectSetDying(GameObjectA, TRUE);
							GameObjectSetHitTimer(GameObjectB, .25f);
						}
					}
				}

				if (!strcmp(GameObjectGetName(GameObjectA), "Lightning") &&
					!strcmp(GameObjectGetName(GameObjectB), "Gabriel"))
				{
					if (GameObjectGetAlive(GameObjectA))
					{
						if (GameObjectGetAlive(GameObjectA) && !GameObjectisDying(GameObjectA))
						{
							if (!GameObjectisHit(GameObjectB))
							{
								//decreaseManaByAmountGeneral(GameObjectGetMana(GameObjectB), 2);
								GameObjectUpdateMana(GameObjectB, -2);
								GameObjectSetDying(GameObjectA, TRUE);
								GameObjectSetHitTimer(GameObjectB, .01f);

							}
						}
					}
				}

				if (!strcmp(GameObjectGetName(GameObjectA), "Player") &&
					!strcmp(GameObjectGetName(GameObjectB), "Gabriel"))
				{
					AttackingStance stance = getPlayerStance();
					State state = getPlayerState();
					int element = getElement();
					bool earthAttack = (state == 5 && (stance != 1 && stance != 2) && element == 3);

					if (earthAttack)
					{
						int added = getEarthStrength();
						if (!GameObjectisHit(GameObjectB))
						{
							GameObjectSetHitTimer(GameObjectB, 1.0f);
							//decreaseManaByAmountGeneral(GameObjectGetMana(GameObjectB), 25 + (added * 9));
							GameObjectUpdateMana(GameObjectB, -(25 + (added * 2)));
							GameObjectSetHitTimer(GameObjectB, 1.0f);

						}
					}
				}
			}
		}
	}
}

bool CollisionCheckRectRect(TransformPtr obj1, TransformPtr obj2)
{
	Vector2D scale1 = *TransformGetScale(obj1);
	Vector2DScale(&scale1, &scale1, .5f);
	Vector2D scale2 = *TransformGetScale(obj2);
	Vector2DScale(&scale2, &scale2, .1f);

	Vector2D translation1 = *TransformGetTranslation(obj1);
	Vector2D translation2 = *TransformGetTranslation(obj2);

	Vector2D offset = { 20, 20 };
	Vector2DAdd(&translation1, &offset, &translation1);

	//Vector2D offset2 = { 0, -100 };
	//Vector2DAdd(&translation2, &offset, &translation2);

	if (translation1.x - scale1.x < translation2.x + scale2.x &&
		translation1.x + scale1.x > translation2.x - scale2.x &&
		translation1.y - scale1.y < translation2.y + scale2.y &&
		translation1.y + scale1.y > translation2.y - scale2.y)
	{
		return true;
	}
	else
		return false;
}

bool CollisionCheckPointRect(TransformPtr obj1, float x, float y)
{
	Vector2D translation1 = *TransformGetTranslation(obj1);
	Vector2D scale1 = *TransformGetScale(obj1);

	if (x > translation1.x - (scale1.x * 0.5f) &&
		x < translation1.x + ( scale1.x * 0.5f) &&
		y > translation1.y - (scale1.y * 0.5f) &&
		y < translation1.y + (scale1.y * 0.5f))
	{
		return true;
	}
	else
		return false;
}

bool CollisionCheckPointRectAdvanced(GameObjectPtr obj1, Vector2D* point)
{
	if (obj1)
	{
		TransformPtr transform;
		if (GameObjectGetHitbox(obj1))
		{
			 transform = GameObjectGetHitbox(obj1);
		}
		else
		{
			transform = GameObjectGetTransform(obj1);
		}

		if (transform)
		{
			Vector2D translation1 = *TransformGetTranslation(transform);
			Vector2D scale1 = *TransformGetScale(transform);

			if (*(&point->x) > translation1.x - (scale1.x * 0.5f) &&
				*(&point->x) < translation1.x + (scale1.x * 0.5f) &&
				*(&point->y) > translation1.y - (scale1.y * 0.5f) &&
				*(&point->y) < translation1.y + (scale1.y * 0.5f))
			{
				return true;
			}
			else
				return false;
		}
	}

	return false;
}


bool ParticleCollisionCheck(GameObjectPtr obj, Vector2D position, Vector2D scale)
{
	if (obj)
	{
		TransformPtr transform0 = GameObjectGetHitbox(obj);

		Vector2D scale0 = *TransformGetScale(transform0);


		Vector2D translation0 = *TransformGetTranslation(transform0);


		//Calculate the collider size equal to (scale1 + scale2)/2 (size of the box relative to the origin)
		Vector2D colliderSize;
		Vector2DSet(&colliderSize, (scale0.x + scale.x) / 2, (scale0.y + scale.y) / 2);

		// calculate offset between the two objects equal to tranlation0 - tranlation1.
		Vector2D OffsetVec;
		Vector2DSet(&OffsetVec, (translation0.x - position.x), (translation0.y - position.y));

		//calucalte absolute value of the offsets
		Vector2D absOffset;
		Vector2DAbsolute(&absOffset, OffsetVec.x, OffsetVec.y);

		//calculate a vector equal to the absolute offset minus the boxsize (negative means its inside)
		Vector2D separationVec;
		Vector2DSet(&separationVec, (absOffset.x - colliderSize.x), (absOffset.y - colliderSize.y));


		/*CollisionRecordPtr collisionRecord = GameObjectGetCollisionRecord(GameObjectA);

		SetSeparationVector(collisionRecord, separationVec);
		SetOffsetVector(collisionRecord, OffsetVec);

		GameObjectSetCollisionRecord(GameObjectA, collisionRecord);*/

		//if either value is positive, there is no intersection.
		if (separationVec.x > 0 || separationVec.y > 0)
		{
			return FALSE;
		}
		else
		{
			return TRUE;
		}
	}

	return -1;
}






CollisionType* getHorizontalCollision(const CollisionRecordPtr collisionRecord)
{
	if (collisionRecord)
	{
		return &collisionRecord->horizontalCollision;
	}

	return NULL;
}

CollisionType* getVerticalCollision(const CollisionRecordPtr collisionRecord)
{
	if (collisionRecord)
	{
		return &collisionRecord->verticalCollision;
	}

	return NULL;
}


Vector2D GetSeparationVector(const CollisionRecordPtr collisionRecord)
{
	if (collisionRecord)
	{
		return collisionRecord->separationVec;
	}
	Vector2D vec;
	Vector2DZero(&vec);
	return vec;
}

void SetSeparationVector(CollisionRecordPtr collisionRecord, Vector2D separationVector)
{
	if (collisionRecord)
	{
		collisionRecord->separationVec = separationVector;
	}
}

void SetOffsetVector( CollisionRecordPtr collisionRecord, Vector2D offsetVecor)
{
	if (collisionRecord)
	{
		collisionRecord->OffsetVec = offsetVecor;
	}
}

Vector2D GetOffsetVector(const CollisionRecordPtr collisionRecord)
{
	if (collisionRecord)
	{
		return collisionRecord->OffsetVec;
	}

	Vector2D vec;
	Vector2DZero(&vec);
	return vec;
}


TileType GetCollidingTile(CollisionRecordPtr collisionRecord)
{
	if (collisionRecord)
	{
		return  collisionRecord->tile;
	}

	return -1;
}


bool CollisionInRange(GameObjectPtr gameObjectA, GameObjectPtr gameObjectB)
{
	if (gameObjectA && gameObjectB)
	{
		TransformPtr transformA = GameObjectGetTransform(gameObjectA);
		Vector2D translationA = *TransformGetTranslation(transformA);
		Vector2D scaleA = *TransformGetScale(transformA);
		TransformPtr transformB = GameObjectGetTransform(gameObjectB);
		Vector2D translationB = *TransformGetTranslation(transformB);
		Vector2D scaleB = *TransformGetScale(transformB);

		float squareDist = Vector2DSquareDistance(&translationA, &translationB);

		if (squareDist < (scaleA.x * scaleA.x) + (scaleB.x * scaleB.x) ||
			squareDist < (scaleA.y * scaleA.y) + (scaleB.y * scaleB.y))
		{
			return true;
		}
	}
	return false;
}


//GameobjectA is object in question, transform or gameobjectb are references
bool CollisionInDistance(GameObjectPtr gameObjectA, GameObjectPtr gameObjectB, Vector2D* translation, float distance)
{
	if (gameObjectA && gameObjectB)
	{
		TransformPtr transformA = GameObjectGetTransform(gameObjectA);
		Vector2D translationA = *TransformGetTranslation(transformA);
		TransformPtr transformB = GameObjectGetTransform(gameObjectB);
		Vector2D translationB = *TransformGetTranslation(transformB);

		float squareDist = Vector2DSquareDistance(&translationA, &translationB);

		if (squareDist < (distance * distance))
		{
			return true;
		}
	}
	else if (translation && gameObjectA)
	{
		TransformPtr transformA = GameObjectGetTransform(gameObjectA);
		Vector2D translationA = *TransformGetTranslation(transformA);
		Vector2D translationB = *translation;

		float squareDist = Vector2DSquareDistance(&translationA, &translationB);

		if (squareDist < (distance * distance))
		{
			return true;
		}
	}
	return false;
}

bool IsPointInBox(GameObjectPtr GameObjectA, GameObjectPtr GameObjectB)
{
	if (GameObjectA && GameObjectB)
	{
		if (GameObjectGetCollidable(GameObjectA) == TRUE &&
			GameObjectGetCollidable(GameObjectB) == TRUE)
		{
			TransformPtr transform0 = GameObjectGetHitbox(GameObjectA);


			Vector2D scale0 = *TransformGetScale(transform0);
	

			Vector2D translation0 = *TransformGetTranslation(transform0);


			Vector2D bottomLeftEdge;
			Vector2DSet(&bottomLeftEdge, (translation0.x - scale0.x / 2), (translation0.y - scale0.y / 2));

			Vector2D bottomRightEdge;
			Vector2DSet(&bottomRightEdge, (translation0.x + scale0.x / 2), (translation0.y - scale0.y / 2));

			if (CollisionCheckPointRectAdvanced(GameObjectB, &bottomRightEdge))
			{
				return true;
			}
			else if (CollisionCheckPointRectAdvanced(GameObjectB, &bottomLeftEdge))
			{
				return true;
			}
			else
			{
				return false;
			}
		}
	}

	return false;
}

//------------------------------------------------------------------------------
// Private Functions:
//------------------------------------------------------------------------------

