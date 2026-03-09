//------------------------------------------------------------------------------
//
// Filename: PropManager.c
// Authors : Cyrus Bozorgzad
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "AEEngine.h"
#include "PropManager.h"
#include "Vector2D.h"
#include "Transform.h"
#include "Map.h"
#include "Props.h"
#include "Collision.h"
#include "Camera.h"
#include "GameObject.h"
#include "SpriteSource.h"
#include "player.h"
#include "GameStateManager.h"
#include "Map.h"
#include "GameStateTable.h"
#include "MapManager.h"
#include "LightingManager.h"
#include "Mesh.h"
#include "SoundEffects.h"
#include "ParticleEmitter.h"
#include "Particles.h"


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

//------------------------------------------------------------------------------
// Private Function Declarations:
//------------------------------------------------------------------------------
void FacePlayer(GameObjectPtr obj);	
//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------

void PropsManagerLoad(PropManager* propManager, MapPtr map)
{
	if (propManager && map)
	{
		int propNum = MapGetPropsNum(map);
		propManager->PropArr = calloc(propNum, sizeof(PropPtr));
		propManager->spawnLoc = calloc(propNum, sizeof(Vector2D));
		propManager->spriteData = calloc(1, sizeof(PropSpriteData));
		propManager->count = 0;
		//-----------MESHES---------------------
		if (propManager->spriteData)
		{
			propManager->spriteData->vertexList[_1x1] = MeshCreateQuad(0.5f, 0.5f, 1.0f, 1.0f, "1x1Mesh");
			propManager->spriteData->vertexList[_3x3] = MeshCreateQuad(0.5f, 0.5f, 1.0f / 3, 1.0f / 3, "Mesh3x3");
			propManager->spriteData->vertexList[_3x2] = MeshCreateQuad(0.5f, 0.5f, 1.0f / 3, 1.0f / 2, "Mesh3x2");
			propManager->spriteData->vertexList[_4x3] = MeshCreateQuad(0.5f, 0.5f, 1.0f / 4, 1.0f / 3, "Mesh4x3");
			propManager->spriteData->vertexList[_2x1] = MeshCreateQuad(0.5f, 0.5f, 1.0f / 2, 1.0f, "2x1Mesh");
			propManager->spriteData->vertexList[_2x2] = MeshCreateQuad(0.5f, 0.5f, 1.0f / 2, 1.0f / 2, "2x2Mesh");
		}

		//----------LOAD PROPS------------------
		Vector2D dimensions = MapGetDimensionsTiles(map);
		PropPtr prop;
		for (int y = 0; y < dimensions.y; ++y)
		{
			for (int x = 0; x < dimensions.x; ++x)
			{
				if (propManager->count < propNum)
				{
					int propType = MapGetPropTypeAtXY(map, x, y);
					if (propType != PROPINVALID &&
						!*(propManager->PropArr + propManager->count))
					{
						*(propManager->PropArr + propManager->count) = calloc(1, sizeof(Prop));
						prop = *(propManager->PropArr + propManager->count);
						if (prop)
						{
							*(propManager->spawnLoc + propManager->count) = MapTranslateArrayToWorld(map, x, y);
							prop->type = propType;
							PropLoad(prop, propType, propManager->spriteData);
							++propManager->count;
						}
						if (propManager->count >= propNum)
						{
							break;
						}
					}
				}
			}
		}
	}
}


// Initialize the ...
void PropManagerInit(PropManager* propManager)
{
	if (propManager)
	{
		for (int i = 0; i < propManager->count; ++i)
		{
			PropPtr prop = *(propManager->PropArr + i);
			if (prop)
			{
				
				if (prop->state != PROPSTATEUSED)
				{
					if (prop->type == PROPLIGHTNINGRUNE)
						PropInit(propManager->spriteData, prop, "Rune");

					if (prop->type == PROPFIRERUNE)
						PropInit(propManager->spriteData, prop, "Rune");

					if (prop->type == PROPEARTHRUNE)
						PropInit(propManager->spriteData, prop, "Rune");
				}

				if(prop->type == PROPCHECKPOINT)
					PropInit(propManager->spriteData, prop, "Checkpoint");

				if (PropIsDoor(prop->type))
					PropInit(propManager->spriteData, prop, "Door");

				if (prop->type == PROPLANTERN)
					PropInit(propManager->spriteData, prop, "lightSource");

				if (prop->type == PROPCANDLE)
					PropInit(propManager->spriteData, prop, "lightSource");

				if (prop->type == PROPTORCH)
					PropInit(propManager->spriteData, prop, "lightSource");

				if (prop->type == PROPBOOKSHELF)
					PropInit(propManager->spriteData, prop, "bookshelf");
				if (prop->type == PROPBUST)
					PropInit(propManager->spriteData, prop, "bust");
				if (prop->type == PROPCAGE)
					PropInit(propManager->spriteData, prop, "cage");
				if (prop->type == PROPTABLE)
					PropInit(propManager->spriteData, prop, "table");
				if (prop->type == PROPVASEBIG)
					PropInit(propManager->spriteData, prop, "vase");
				if (prop->type == PROPVASESMALL)
					PropInit(propManager->spriteData, prop, "vase");
				if (prop->type == PROPRILEY)
					PropInit(propManager->spriteData, prop, "painting");
				if (prop->type == PROPNATE)
					PropInit(propManager->spriteData, prop, "painting");
				if (prop->type == PROPLOOSEY)
					PropInit(propManager->spriteData, prop, "painting");
				if (prop->type == PROPPORTER)
					PropInit(propManager->spriteData, prop, "painting");
				if (prop->type == PROPTHRONE)
					PropInit(propManager->spriteData, prop, "throne");
				if (prop->type == PROPBAGUETTE)
					PropInit(propManager->spriteData, prop, "baguette");

				if (prop->object)
				{
					TransformSetTranslation(GameObjectGetTransform(prop->object), (propManager->spawnLoc + i));
				}
			}
		}
	}
}

void PropsManagerDraw(PropManager* propManager, MapManager* map, CameraPtr camera)
{
	if (propManager)
	{
		for (int i = 0; i < propManager->count; ++i)
		{
			Vector2D cameraLoc = CameraGetLocation(camera);
			PropPtr prop = *(propManager->PropArr + i);
			if (prop)
			{
				if (!PropIsRune(prop->type) && !PropIsLightSource(prop->type)
					&& CollisionInDistance(prop->object, NULL, &cameraLoc, DRAWDISTANCE))
				{
						TransformPtr transform = GameObjectGetTransform(prop->object);
						Vector2D translation = *TransformGetTranslation(transform);
						float alpha;
						float tints[4];
						float* tintsPtr = tints;
						MapManagerCalculateAccumulatedLight(map, translation, &alpha, tintsPtr);
						alpha = AEClamp(alpha, .2f, 1.0f);
						GameObjectDrawAdvanced(prop->object, camera, tints[0] + alpha, tints[1] + alpha, tints[2] + alpha, 1, AE_GFX_BM_BLEND);
				}
				else
				{
					GameObjectDraw(prop->object, camera);
				}
			}
		}
	}
}

void PropManagerUpdate(MapManager* map, PropManager* propManager, float dt)
{
	if (propManager)
	{
		TransformPtr transform = GameObjectGetTransform(GetPlayerObj());
		Vector2D playerTranslation = *TransformGetTranslation(transform);
		for (int i = 0; i < propManager->count; ++i)
		{
			PropPtr prop = *(propManager->PropArr + i);
			if (prop)
			{
				if (GameObjectGetAlive(prop->object))
				{
					if (CollisionInDistance(prop->object, NULL, &playerTranslation, DRAWDISTANCE))
					{
						TransformPtr propTransform = GameObjectGetTransform(prop->object);
						Vector2D translation = *TransformGetTranslation(propTransform);
						if (PropIsRune(prop->type))
						{
							if (prop->state == PROPSTATEIDLE)
							{
								if (prop->type == PROPFIRERUNE)
									LightingManagerAddEntry(map->lightingManager, translation, FIREL, 250, .4f, 250, .8f, .2f, 15.0f, 20, 8.0f);

								if (prop->type == PROPLIGHTNINGRUNE)
									LightingManagerAddEntry(map->lightingManager, translation, LIGHTNINGL, 250, .4f, 250, .7f, .5f, 40.0f, 40, 30.0f);

								if (prop->type == PROPEARTHRUNE)
									LightingManagerAddEntry(map->lightingManager, translation, EARTHL, 250, .4f, 250, .15f, .8f, 5.0f, 60, 2.0f);
							}
						}
						if (prop->type == PROPTORCH)
						{
							LightingManagerAddFireEntry(map->lightingManager, translation, 350, .4f, 300, .5f);
							ParticleEmittterSpawn(GameObjectGetParticleEmitter(prop->object), ParticleEmitterSpawnFloat, ParticleEmitterUpdateReverseGravity, .5f, .05f);
						}


						if (prop->type == PROPCANDLE)
						{
							LightingManagerAddFireEntry(map->lightingManager, translation, 200, .4f, 175, .3f);
						}

						if (prop->type == PROPTHRONE)
						{
							ParticleEmittterSpawn(GameObjectGetParticleEmitter(prop->object), ParticleEmitterSpawnFloatRandom, ParticleEmitterUpdateReverseGravity, .55f, .15f);
						}
					}
					PropUpdate(propManager->spriteData, prop, map, dt);
					GameObjectUpdate(prop->object, dt);
				}
			}
		}
	}
}

// Shutdown the ...

void PropManagerShutdown(PropManager* propManager)
{
	if (propManager)
	{
		for (int i = 0; i < propManager->count; ++i)
		{
			PropPtr prop = *(propManager->PropArr + i);
			if (prop)
			{
				if ((prop)->object)
				{
					GameObjectFree(&(prop)->object);
				}
			}
		}
	}
}


void PropManagerUnload(PropManager* propManager)
{
	if (propManager)
	{
		AEGfxMeshFree(propManager->spriteData->vertexList[_1x1]);
		AEGfxMeshFree(propManager->spriteData->vertexList[_3x3]);
		AEGfxMeshFree(propManager->spriteData->vertexList[_4x3]);
		AEGfxMeshFree(propManager->spriteData->vertexList[_2x1]);
		
		for (int i = 0; i < PROPS; i++)
		{
			for (int j = 0; j < PROPSSTATE; j++)
			{
				if (propManager->spriteData->texture[i][j])
				{
					AEGfxTextureUnload(propManager->spriteData->texture[i][j]);
				}
				if (propManager->spriteData->spriteSrc[i][j])
				{
					SpriteSourceFree(&propManager->spriteData->spriteSrc[i][j]);
				}
			}
		}

		if (propManager->PropArr)
		{
			free(propManager->PropArr);
		}

		if (propManager->spawnLoc)
		{
			free(propManager->spawnLoc);
		}
	}
}

void PropManagerCollision(PropManager* propManager, MapPtr map)
{
	if (propManager)
	{
		for (int x = 0; x < propManager->count; ++x)
		{
			PropPtr prop = *(propManager->PropArr + x);
			GameObjectPtr player = GetPlayerObj();
			Player* playerPtr = getPlayerPtr();
			if (prop)
			{
				if (CollisionCheck(player, prop->object))
				{
					GameStates* doorsLeadTo = MapGetDoorsLeadTo(map);
					switch (prop->type)
					{
					case PROPFIRERUNE:
						FacePlayer(prop->object);
						if (FireElement != UNLOCKED)
						{
							setElement(FIRE);
							SoundEffectsPlayGloablSFX(FIRERUNESFX);
							FireElement = UNLOCKING;
							playerPtr->Runes.pickupTimer = 2.0f;
							playerPtr->recentUnlocked = FIRE;
						}
						if (prop->state != PROPSTATEUSED)
						{
							setPropState(propManager->spriteData, prop, PROPSTATEUSED);
						}
						break;
					case PROPEARTHRUNE:
						FacePlayer(prop->object);
						if (EarthElement != UNLOCKED)
						{
							setElement(EARTH);
							SoundEffectsPlayGloablSFX(EARTHRUNESFX);
							EarthElement = UNLOCKING;
							playerPtr->Runes.pickupTimer = 2.0f;
							playerPtr->recentUnlocked = EARTH;
						}
						if (prop->state != PROPSTATEUSED)
						{
							setPropState(propManager->spriteData, prop, PROPSTATEUSED);
						}
						break;
					case PROPLIGHTNINGRUNE:
						FacePlayer(prop->object);
						if (LightningElement != UNLOCKED)
						{
							setElement(LIGHTNING);
							SoundEffectsPlayGloablSFX(LIGHTNINGRUNESFX);
							LightningElement = UNLOCKING;
							playerPtr->Runes.pickupTimer = 2.0f;
							playerPtr->recentUnlocked = LIGHTNING;
						}
						if (prop->state != PROPSTATEUSED)
						{
							setPropState(propManager->spriteData, prop, PROPSTATEUSED);
						}
						break;
					case PROPDOOR:
						GameStateManagerSetNextState(*doorsLeadTo);
						break;
					case PROPDOOR1:
						GameStateManagerSetNextState(*doorsLeadTo + 1);
						break;
					case PROPDOOR2:
						GameStateManagerSetNextState(*doorsLeadTo + 2);
						break;
					case PROPDOOR3:
						GameStateManagerSetNextState(*doorsLeadTo + 3);
						break;
					}
				}
			}
		}
	}
}
//------------------------------------------------------------------------------
// Private Functions:
//------------------------------------------------------------------------------

void FacePlayer(GameObjectPtr obj)
{
	TransformPtr transform = GameObjectGetTransform(obj);
	Vector2D flip = *TransformGetScale(transform);
	Vector2D propPos = *TransformGetTranslation(transform);
	Vector2D playerPos = *GetPlayerPos();

	if (propPos.x < playerPos.x)
	{
		flip.x = fabsf(flip.x);
	}
	else if (propPos.x > playerPos.x)
	{
		flip.x = -fabsf(flip.x);
	}
	TransformSetScale(transform, &flip);
}