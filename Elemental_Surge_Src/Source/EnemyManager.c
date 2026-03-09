//------------------------------------------------------------------------------
//
// Filename: EnemyManager.c
// Authors : Cyrus Bozorgzad
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "EnemyManager.h"
#include "GameObject.h"
#include "Vector2D.h"
#include "Enemy.h"
#include "EnemyManager.h"
#include "Collision.h"
#include "Sprite.h"
#include "AEEngine.h"
#include "SpriteSource.h"
#include "Map.h"
#include "Transform.h"
#include "TileSet.h"
#include "EnemyBehaviour.h"
#include "MapManager.h"
#include "BulletManager.h"
#include "Physics.h"
#include "player.h"
#include "LightningManager.h"
#include "Health.h"
#include "player.h"
#include "Camera.h"
#include "LightingManager.h"
#include "ParticleEmitter.h"
#include "Collision.h"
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
int callCount;
//------------------------------------------------------------------------------
// Private Function Declarations:
//------------------------------------------------------------------------------
void CheckEnemyPathing(GameObjectPtr MOB, MapManager* map);

//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------

// Initialize the ...


void EnemyManagerLoad(EnemyManager* enemyManager, MapPtr map) 
{
	if (enemyManager && map)
	{
		int enemyNum = MapGetEnemyNum(map);
		if (!enemyNum)
		{
			return;
		}
		enemyManager->enemyArr = calloc(enemyNum, sizeof(EnemyPtr));
		enemyManager->spawnLoc = calloc(enemyNum, sizeof(Vector2D));
		enemyManager->count = 0;
		Vector2D dimensions = MapGetDimensionsTiles(map);
		enemyManager->count = 0;
		for (int y = 0; y < dimensions.y; ++y)
		{
			for (int x = 0; x < dimensions.x; ++x)
			{
				if (enemyManager->count < enemyNum) 
				{
					int enemyType = MapGetEntityTypeAtXY(map, x, y);
					if (EnemyIsGoomba(enemyType) || EnemyIsGrunt(enemyType) || EnemyIsBrute(enemyType) || EnemyIsRanged(enemyType))
					{
						if (EnemyIsGrunt(enemyType))
						{
							*(enemyManager->enemyArr + enemyManager->count) = calloc(1, sizeof(Enemy));
							if (*(enemyManager->enemyArr + enemyManager->count))
							{
								enemyManager->currEnemy =*(enemyManager->enemyArr + enemyManager->count);
								enemyManager->currEnemy->type = enemyType;
								EnemyCreate(*(enemyManager->enemyArr + enemyManager->count), "Grunt");
								*(enemyManager->spawnLoc + enemyManager->count) = MapTranslateArrayToWorld(map, x, y);
							}
						}

						if (EnemyIsGoomba(enemyType))
						{
							*(enemyManager->enemyArr + enemyManager->count) = calloc(1, sizeof(Enemy));
							if (*(enemyManager->enemyArr + enemyManager->count))
							{
								enemyManager->currEnemy =*(enemyManager->enemyArr + enemyManager->count);
								enemyManager->currEnemy->type = enemyType;
								EnemyCreate(*(enemyManager->enemyArr + enemyManager->count), "Goomba");
								*(enemyManager->spawnLoc + enemyManager->count) = MapTranslateArrayToWorld(map, x, y);
							}
						}
						
						if (EnemyIsBrute(enemyType))
						{
							*(enemyManager->enemyArr + enemyManager->count) = calloc(1, sizeof(Enemy));
							if (*(enemyManager->enemyArr + enemyManager->count))
							{
								enemyManager->currEnemy =*(enemyManager->enemyArr + enemyManager->count);
								enemyManager->currEnemy->type = enemyType;
								EnemyCreate(*(enemyManager->enemyArr + enemyManager->count), "Brute");
								*(enemyManager->spawnLoc + enemyManager->count) = MapTranslateArrayToWorld(map, x, y);
							}
						}

						if (EnemyIsRanged(enemyType))
						{
							*(enemyManager->enemyArr + enemyManager->count) = calloc(1, sizeof(Enemy));
							if (*(enemyManager->enemyArr + enemyManager->count))
							{
								enemyManager->currEnemy =*(enemyManager->enemyArr + enemyManager->count);
								enemyManager->currEnemy->type = enemyType;
								EnemyCreate(*(enemyManager->enemyArr + enemyManager->count), "Ranged");
								BulletmanagerLoad(&enemyManager->currEnemy->arrows, BT_ARROWS);
								*(enemyManager->spawnLoc + enemyManager->count) = MapTranslateArrayToWorld(map, x, y);
							}
						}

						++enemyManager->count;
					}
					if (enemyManager->count >= enemyNum)
					{
						break;
					}
				}

				if (enemyManager->count >= enemyNum)
				{
					break;
				}
			}
		}
	}
}

void EnemyManagerInit(EnemyManager* enemyManager)
{
	if (enemyManager)
	{
		for (int i = 0; i < enemyManager->count; ++i)
		{
			enemyManager->currEnemy =*(enemyManager->enemyArr + i);
			if (EnemyIsGrunt(enemyManager->currEnemy->type))
			{
				EnemyInit(enemyManager->currEnemy, "Grunt");
				GameObjectSetMaxLives(enemyManager->currEnemy->enemyObject, 400);
				GameObjectSetLives(enemyManager->currEnemy->enemyObject);
				TransformSetTranslation(GameObjectGetTransform(enemyManager->currEnemy->enemyObject), (enemyManager->spawnLoc + i));
			}

			if (EnemyIsGoomba(enemyManager->currEnemy->type))
			{
				EnemyInit(enemyManager->currEnemy, "Goomba");
				GameObjectSetMaxLives(enemyManager->currEnemy->enemyObject, 100);
				GameObjectSetLives(enemyManager->currEnemy->enemyObject);
				TransformSetTranslation(GameObjectGetTransform(enemyManager->currEnemy->enemyObject), (enemyManager->spawnLoc + i));
			}

			if (EnemyIsBrute(enemyManager->currEnemy->type))
			{
				EnemyInit(enemyManager->currEnemy, "Brute");
				GameObjectSetMaxLives(enemyManager->currEnemy->enemyObject, 600);
				GameObjectSetLives(enemyManager->currEnemy->enemyObject);
				TransformSetTranslation(GameObjectGetTransform(enemyManager->currEnemy->enemyObject), (enemyManager->spawnLoc + i));
			}
			
			if (EnemyIsRanged(enemyManager->currEnemy->type))
			{
				EnemyInit(enemyManager->currEnemy, "Ranged");
				GameObjectSetMaxLives(enemyManager->currEnemy->enemyObject, 300);
				GameObjectSetLives(enemyManager->currEnemy->enemyObject);
				TransformSetTranslation(GameObjectGetTransform(enemyManager->currEnemy->enemyObject), (enemyManager->spawnLoc + i));
				BulletManagerInit(&enemyManager->currEnemy->arrows, enemyManager->currEnemy->arrows.bulletType);
				BulletManagerSetParent(&enemyManager->currEnemy->arrows, enemyManager->currEnemy->enemyObject);
			}
			char buffer[FILENAME_MAX] = "";
			if (EnemyIsFireType(enemyManager->currEnemy->type))
				strcpy_s(buffer, FILENAME_MAX, "PlayerFire");

			if (EnemyIsLightningType(enemyManager->currEnemy->type))
				strcpy_s(buffer, FILENAME_MAX, "PlayerLightning");

			if (EnemyIsEarthType(enemyManager->currEnemy->type))
				strcpy_s(buffer, FILENAME_MAX, "PlayerEarth");

			EmitterPtr emitter = GameObjectGetParticleEmitter(enemyManager->currEnemy->enemyObject);
			EmitterRead(emitter, NULL, buffer);
			GameObjectAddParticleEmitter(enemyManager->currEnemy->enemyObject, emitter);

		}
	}
}

void EnemyManagerDraw(EnemyManager* enemyManager, CameraPtr camera, MapManager* map)
{
	if (enemyManager)
	{
		for (int i = 0; i < enemyManager->count; ++i)
		{
			Vector2D cameraLoc = CameraGetLocation(camera);
			enemyManager->currEnemy =*(enemyManager->enemyArr + i);
			if (CollisionInDistance(enemyManager->currEnemy->enemyObject, NULL, &cameraLoc, DRAWDISTANCE))
			{
				TransformPtr transform = GameObjectGetTransform(enemyManager->currEnemy->enemyObject);
				Vector2D translation = *TransformGetTranslation(transform);
				float alpha;
				float tints[4];
				float* tintsPtr = tints;
				MapManagerCalculateAccumulatedLight(map, translation, &alpha, tintsPtr);
				//GameObjectDraw(enemyManager->currEnemy->enemyObject, camera);
				alpha = AEClamp(alpha, .25, 1.0f);
				GameObjectDrawAdvanced(enemyManager->currEnemy->enemyObject, camera, tints[0] + alpha, tints[1] + alpha, tints[2] + alpha , 1, AE_GFX_BM_BLEND);
				EnemyDrawHealth(enemyManager->currEnemy, camera);
				BulletManagerDraw(&enemyManager->currEnemy->arrows, camera);

				GameObjectDraw(enemyManager->currEnemy->text.object, camera);

			}
		}
	}
}

void EnemyManagerUpdate(EnemyManager* enemyManager, Player* player, float dt)
{
	++callCount;
	if (enemyManager)
	{
		TransformPtr transform = GameObjectGetTransform(player->playerObject);
		Vector2D playerTranslation = *TransformGetTranslation(transform);
		for (int i = 0; i < enemyManager->count; ++i)
		{

			enemyManager->currEnemy =*(enemyManager->enemyArr + i);
			if (CollisionInDistance(enemyManager->currEnemy->enemyObject, NULL, &playerTranslation, UPDATEDISTANCE))
			{
				if (GameObjectGetLives(enemyManager->currEnemy->enemyObject))
				{
					if (GameObjectGetLives(enemyManager->currEnemy->enemyObject) <= 0)
					{
						if (GameObjectGetHitTimer(enemyManager->currEnemy->enemyObject) <= 0)
						{
							GameObjectSetDying(enemyManager->currEnemy->enemyObject, true);
						}

						EnemyDetectionResolve(enemyManager->currEnemy, player, Dying);
					}
					if (EnemyIsFireType(enemyManager->currEnemy->type))
						ParticleEmittterSpawn(GameObjectGetParticleEmitter(enemyManager->currEnemy->enemyObject), ParticleEmitterSpawnFloatRandom, ParticleEmitterUpdateReverseGravity, .65f, .075f);;

					if (EnemyIsLightningType(enemyManager->currEnemy->type))
						ParticleEmittterSpawn(GameObjectGetParticleEmitter(enemyManager->currEnemy->enemyObject), ParticleEmitterSpawnExplode, ParticleEmitterUpdateLerp, .25f, .4f);

					if (EnemyIsEarthType(enemyManager->currEnemy->type))
						ParticleEmittterSpawn(GameObjectGetParticleEmitter(enemyManager->currEnemy->enemyObject), ParticleEmitterSpawnFloatRandom, ParticleEmitterUpdateGravity, .65f, .075f);

				}
				BulletManagerUpdate(&enemyManager->currEnemy->arrows, dt);
				EnemyDetectionStage(enemyManager->currEnemy, player, dt);
				GameObjectUpdate(enemyManager->currEnemy->enemyObject, dt);
				GameObjectUpdate(enemyManager->currEnemy->text.object, dt);
				CollisionUpdate(enemyManager->currEnemy->enemyObject);
			}
		}
	}
}

void EnemyManagerResolveCollisions(EnemyManager* enemyManager, Player* player, MapManager* map, CameraPtr camera)
{
	UNREFERENCED_PARAMETER(camera);
	if (enemyManager && map)
	{
		for (int i = 0; i < enemyManager->count; ++i)
		{
			enemyManager->currEnemy =*(enemyManager->enemyArr + i);
			Vector2D cameraLoc = CameraGetLocation(camera);
			if (CollisionInDistance(enemyManager->currEnemy->enemyObject, NULL, &cameraLoc, UPDATEDISTANCE))
			{
				MapCollisionCheck(enemyManager->currEnemy->enemyObject, map);

				if (callCount % 10 == 0)
				{
					if (enemyManager->currEnemy->behaviour == Patrolling)
					{
						CheckEnemyPathing(enemyManager->currEnemy->enemyObject, map);
					}
				}
				
				EnvironnementCollisionResolve(enemyManager->currEnemy->enemyObject);

				if (enemyManager->currEnemy->behaviour != Dying)
				{
					BulletManagerCheckMapCollisions(&enemyManager->currEnemy->arrows, map);
					BulletManagerCheckCollisions(&enemyManager->currEnemy->arrows, GetBulletGameObject(&player->bullet));
					BulletManagerCheckCollisions(&enemyManager->currEnemy->arrows, player->playerObject);


					BulletManagerCheckCollisions(&player->bullet, enemyManager->currEnemy->enemyObject);
					AbilitiesCollisionResolve(GetPlayerObj(), enemyManager->currEnemy->enemyObject);
					AbilitiesCollisionResolve(GetLightningGameObject(), enemyManager->currEnemy->enemyObject);


 					EnemySpecialActionController(enemyManager->currEnemy, player);

					TransformPtr transform = GameObjectGetTransform(enemyManager->currEnemy->enemyObject);
					Vector2D translation = *TransformGetTranslation(transform);

					switch (EnemyGetElementTypeForMapManager(enemyManager->currEnemy->type))
					{
					case FIREL: 
						LightingManagerAddEntry(map->lightingManager, translation, EnemyGetElementTypeForMapManager(enemyManager->currEnemy->type), 200, .4f, 100, .15f, .2f, 15.0f, 20, 8.0f);
						break;
					case LIGHTNINGL: 
						LightingManagerAddEntry(map->lightingManager, translation, EnemyGetElementTypeForMapManager(enemyManager->currEnemy->type), 200, .4f, 100, .15f, .5f, 40.0f, 40, 30.0f);
						break;
					case EARTHL:
						LightingManagerAddEntry(map->lightingManager, translation, EnemyGetElementTypeForMapManager(enemyManager->currEnemy->type), 200, .4f, 100, .15f, .2f, 5.0f, 60, 2.0f);
						break;
					}
				}
			}
		}
	}
}

void EnemyManagerDeleteDeadEnemies(EnemyManager* enemyManager)
{
	if (enemyManager)
	{
		for (int i = 0; i < enemyManager->count; ++i)
		{
		    enemyManager->currEnemy =*(enemyManager->enemyArr + i);
			EnemyCheckIfAlive(enemyManager->currEnemy);
		}
	}
}

// Shutdown the ...
void EnemyManagerShutdown(EnemyManager* enemyManager)
{
	if (enemyManager)
	{
		for (int i = 0; i < enemyManager->count; ++i)
		{
			enemyManager->currEnemy =*(enemyManager->enemyArr + i);
			if (enemyManager->currEnemy)
			{
				GameObjectFree(&enemyManager->currEnemy->enemyObject);
				BulletManagerShutdown(&enemyManager->currEnemy->arrows);
				TextManagerShutdown(&enemyManager->currEnemy->text);
				EnemyHealthShutdown(enemyManager->currEnemy);
			}
		}
		//enemyManager->count = 0;
	}
}




void EnemyManagerUnload(EnemyManager* enemyManager)
{
	if (enemyManager)
	{
		for (int i = 0; i < enemyManager->count; ++i)
		{
			enemyManager->currEnemy =*(enemyManager->enemyArr + i);
			if (enemyManager->currEnemy)
			{
				for (int j = 0; j < STATE; j++)
				{
					SpriteSourceFree(&enemyManager->currEnemy->sprite.spriteSrc[j]);
					AEGfxTextureUnload(enemyManager->currEnemy->sprite.texture[j]);
				}
				for (int k = 0; k < MESH; k++)
				{
					AEGfxMeshFree(enemyManager->currEnemy->sprite.vertexList[k]);
				}

				BulletManagerUnload(&enemyManager->currEnemy->arrows);

				TextManagerUnload(&enemyManager->currEnemy->text);

				EnemyHealthUnload(enemyManager->currEnemy);
			}

			free(enemyManager->currEnemy);
			enemyManager->currEnemy = NULL;
		}

		
	
		if (enemyManager->enemyArr)
		{
			free(enemyManager->enemyArr);
		}

		if (enemyManager->spawnLoc)
		{
			free(enemyManager->spawnLoc);
		}
	}
}



//------------------------------------------------------------------------------
// Private Functions:
//------------------------------------------------------------------------------

void CheckEnemyPathing(GameObjectPtr MOB, MapManager* map)
{
	if (map && MOB)
	{
		int objCount = MapGetForegroundNum(map->map) + 1;
		if (MapHasForegroundLayer(map->map))
		{
			for (int i = 0; i < objCount; i++)
			{
				map->tile = *(map->gameObjArr + i);
				//GameObjectPtr nextTile = *(map->gameObjArr + i + 1);
				CollisionRecordPtr collisionRecord = GameObjectGetCollisionRecord(MOB);
				CollisionType horizontal = *getHorizontalCollision(collisionRecord);
				CollisionType vertical = *getVerticalCollision(collisionRecord);


				if (map->tile)
				{
					if (map->tile && MOB)
					{
						if (CollisionCheck(MOB, map->tile))
						{
							if ((GameObjectIsPlatformEdge(map->tile)))
							{
								PhysicsPtr p = GameObjectGetPhysics(MOB);
								Vector2D velocity = *PhysicsGetVelocity(p);

								velocity.x = -velocity.x;

								PhysicsSetVelocity(p, &velocity);

							}
							else if (!strcmp(GameObjectGetName(map->tile), "TileRightWall") ||
								!strcmp(GameObjectGetName(map->tile), "TileLeftWall"))
							{
								if (horizontal || vertical)
								{
									PhysicsPtr p = GameObjectGetPhysics(MOB);
									Vector2D velocity = *PhysicsGetVelocity(p);

									velocity.x = -velocity.x;

									PhysicsSetVelocity(p, &velocity);
								}
							}
						}
					}
				}
			}
		}
	}
}