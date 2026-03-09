//------------------------------------------------------------------------------
//
// Filename: MapManager.c
// Authors : Cyrus Bozorgzad
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "MapManager.h"
#include "GameObject.h"
#include "Vector2D.h"
#include "Map.h"
#include "MapGenerator.h"
#include "Collision.h"
#include "Sprite.h"
#include "AEEngine.h"
#include "SpriteSource.h"
#include "Camera.h"
#include "TileSet.h"
#include "Transform.h"
#include "Physics.h"
#include "elements.h"
#include "Matrix2D.h"
#include "player.h"
#include "LightingManager.h"
#include "Random.h"
#include "Minimap.h"
#include "LevelOverseer.h"

#define lowerBoundsY (int)bounds.m[1][0]
#define lowerBoundsX (int)bounds.m[0][0]
#define upperBoundsY (int)bounds.m[1][1]
#define upperBoundsX (int)bounds.m[0][1]

//------------------------------------------------------------------------------
// Private Constants:
//------------------------------------------------------------------------------
const static float DARKEST = .1f;
const static float THRESHOLDS[4] = { 500, 250, 250, 100};
//------------------------------------------------------------------------------
// Private Structures:
//------------------------------------------------------------------------------

typedef struct Lighting {
	float colors[3];
	float offset;
}Lighting;

Lighting lighting[6];


//------------------------------------------------------------------------------
// Public Variables:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Private Variables:
//------------------------------------------------------------------------------
int objCount;
//------------------------------------------------------------------------------
// Private Function Declarations:
//------------------------------------------------------------------------------
void drawBackground(MapManager* map, GameObjectPtr player, CameraPtr camera);
bool tileInRange(MapManager* map, CameraPtr camera);
void calculateAccumulatedLight(MapManager* map, Vector2D tileLocation, float* alpha, float* tints);
//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------

// Initialize the ...

void MapManagerLoad(MapManager* map, const char* filepath)
{

	map->map = MapCreate();
	MapRead(map->map, filepath);
	map->tileSize = MapGetTileSize(map->map);
	objCount = MapGetForegroundNum(map->map) + 1;
	map->gameObjArr = calloc(1, objCount * sizeof(GameObjectPtr));
	map->backgroundTransform = TransformCreate();

	lighting[FIREL].colors[0] = 1;
	lighting[FIREL].colors[1] = 0.760f;
	lighting[FIREL].colors[2] = 0.301f;
	lighting[FIREL].offset = .2f;

	lighting[LIGHTNINGL].colors[0] = 0.854f;
	lighting[LIGHTNINGL].colors[1] = 0.980f;
	lighting[LIGHTNINGL].colors[2] = 0.984f;
	lighting[LIGHTNINGL].offset = .2f;

	lighting[EARTHL].colors[0] = 0.839f;
	lighting[EARTHL].colors[1] = 0.741f;
	lighting[EARTHL].colors[2] = 0;
	lighting[EARTHL].offset = .2f;

	lighting[SOULFIREL].colors[0] = 0.505f;
	lighting[SOULFIREL].colors[1] = 0.403f;
	lighting[SOULFIREL].colors[2] = 0.878f;
	lighting[SOULFIREL].offset = .2f;

	lighting[WISPL].colors[0] = 0.621f;
	lighting[WISPL].colors[1] = 0.919f;
	lighting[WISPL].colors[2] = 1;

	map->backgroundSprite = SpriteCreate();
	map->groundSprite = SpriteCreate();

	map->brokenTSprite = SpriteCreate();
	map->brokenBSprite = SpriteCreate();
	map->brokenLSprite = SpriteCreate();
	map->brokenRSprite = SpriteCreate();
	map->brokenTLSprite = SpriteCreate();
	map->brokenTRSprite = SpriteCreate();
	map->brokenBLSprite = SpriteCreate();
	map->brokenBRSprite = SpriteCreate();

	map->WINDOWTSprite = SpriteCreate();
	map->WINDOWBSprite = SpriteCreate();
	map->WINDOWLSprite = SpriteCreate();
	map->WINDOWRSprite = SpriteCreate();
	map->WINDOWTLSprite = SpriteCreate();
	map->WINDOWTRSprite = SpriteCreate();
	map->WINDOWBLSprite = SpriteCreate();
	map->WINDOWBRSprite = SpriteCreate();
	map->WINDOWMSprite = SpriteCreate();

	SpriteSetMesh(map->backgroundSprite, MapGetMesh(map->map));
	SpriteSetMesh(map->groundSprite, MapGetMesh(map->map));

	SpriteSetMesh(map->brokenTSprite, MapGetMesh(map->map));
	SpriteSetMesh(map->brokenBSprite, MapGetMesh(map->map));
	SpriteSetMesh(map->brokenLSprite, MapGetMesh(map->map));
	SpriteSetMesh(map->brokenRSprite, MapGetMesh(map->map));
	SpriteSetMesh(map->brokenTLSprite, MapGetMesh(map->map));
	SpriteSetMesh(map->brokenTRSprite, MapGetMesh(map->map));
	SpriteSetMesh(map->brokenBLSprite, MapGetMesh(map->map));
	SpriteSetMesh(map->brokenBRSprite, MapGetMesh(map->map));

	SpriteSetMesh(map->WINDOWTSprite, MapGetMesh(map->map));
	SpriteSetMesh(map->WINDOWBSprite, MapGetMesh(map->map));
	SpriteSetMesh(map->WINDOWLSprite, MapGetMesh(map->map));
	SpriteSetMesh(map->WINDOWRSprite, MapGetMesh(map->map));
	SpriteSetMesh(map->WINDOWTLSprite, MapGetMesh(map->map));
	SpriteSetMesh(map->WINDOWTRSprite, MapGetMesh(map->map));
	SpriteSetMesh(map->WINDOWBLSprite, MapGetMesh(map->map));
	SpriteSetMesh(map->WINDOWBRSprite, MapGetMesh(map->map));
	SpriteSetMesh(map->WINDOWMSprite, MapGetMesh(map->map));


	TileSetPtr tileSet = MapGetTileSet(map->map);
	SpriteSetSpriteSource(map->backgroundSprite, TileSetGetTileSpriteSource(tileSet, BACKGROUND));
	SpriteSetSpriteSource(map->groundSprite, TileSetGetTileSpriteSource(tileSet, GROUND));

	SpriteSetSpriteSource(map->brokenTSprite, TileSetGetTileSpriteSource(tileSet, BROKENT));
	SpriteSetSpriteSource(map->brokenBSprite, TileSetGetTileSpriteSource(tileSet, BROKENB));
	SpriteSetSpriteSource(map->brokenLSprite, TileSetGetTileSpriteSource(tileSet, BROKENL));
	SpriteSetSpriteSource(map->brokenRSprite, TileSetGetTileSpriteSource(tileSet, BROKENR));
	SpriteSetSpriteSource(map->brokenTLSprite, TileSetGetTileSpriteSource(tileSet, BROKENTL));
	SpriteSetSpriteSource(map->brokenTRSprite, TileSetGetTileSpriteSource(tileSet, BROKENTR));
	SpriteSetSpriteSource(map->brokenBLSprite, TileSetGetTileSpriteSource(tileSet, BROKENBL));
	SpriteSetSpriteSource(map->brokenBRSprite, TileSetGetTileSpriteSource(tileSet, BROKENBR));

	SpriteSetSpriteSource(map->WINDOWTSprite, TileSetGetTileSpriteSource(tileSet, WINDOWT));
	SpriteSetSpriteSource(map->WINDOWBSprite, TileSetGetTileSpriteSource(tileSet, WINDOWB));
	SpriteSetSpriteSource(map->WINDOWLSprite, TileSetGetTileSpriteSource(tileSet, WINDOWL));
	SpriteSetSpriteSource(map->WINDOWRSprite, TileSetGetTileSpriteSource(tileSet, WINDOWR));
	SpriteSetSpriteSource(map->WINDOWTLSprite, TileSetGetTileSpriteSource(tileSet, WINDOWTL));
	SpriteSetSpriteSource(map->WINDOWTRSprite, TileSetGetTileSpriteSource(tileSet, WINDOWTR));
	SpriteSetSpriteSource(map->WINDOWBLSprite, TileSetGetTileSpriteSource(tileSet, WINDOWBL));
	SpriteSetSpriteSource(map->WINDOWBRSprite, TileSetGetTileSpriteSource(tileSet, WINDOWBR));
	SpriteSetSpriteSource(map->WINDOWMSprite, TileSetGetTileSpriteSource(tileSet, WINDOWM));


	map->minimap = MinimapCreate();
	(map->mapDimensions) = MapGetDimensionsTiles(map->map);

	Vector2D location = { 0,0 };
	Vector2D scale = { 3.5f,3.5f };
	location.x = 0;
	location.y = 0;
	MinimapLoad(map, location, scale);
}

void MapManagerInit(MapManager* map)
{
	//UNCOMMENT ONE OF THE MAP
	//mapDimensions = MapGeneratorCreateGameObjects(gameObjArr, "./Data/mapData/castle/castleMap.txt", &mapScale, &mapOffset);
	int thingstotrack = 2;
	thingstotrack += MapGetEnemyNum(map->map);
	thingstotrack += MapGetPropsNum(map->map);
	map->lightingManager = LightingManagerCreate(thingstotrack);
	MapGeneratorCreateGameObjects(map->map, map->gameObjArr, objCount);
}


void MapManagerDrawForeground(MapManager* map, GameObjectPtr player, CameraPtr camera)
{
	if (map)
	{
		if (MapHasForegroundLayer(map->map))
		{
			TransformPtr playerTransform = GameObjectGetTransform(player);
			Vector2D playerLoc = *TransformGetTranslation(playerTransform);
			for (int i = 0; i < objCount; i++)
			{

				map->tile = *(map->gameObjArr + i);
				if (map->tile)
				{
				TransformPtr tileTransform = GameObjectGetTransform(map->tile);
				Vector2D location = *TransformGetTranslation(tileTransform);
				float dist = Vector2DSquareDistance(&playerLoc, &location);
					if (dist < (getDrawDistance() * getDrawDistance()))
					{
						float alpha;
						float tints[4];
						float* tintsP = tints;
						calculateAccumulatedLight(map, location, &alpha, tintsP);
						alpha = AEClamp(alpha, DARKEST, 1.0f);
						GameObjectDrawAdvanced(map->tile, camera, tints[0] + alpha, tints[1] + alpha, tints[2] + alpha, 1.0f, AE_GFX_BM_BLEND);
			/*			GameObjectDraw(map->tile, camera);*/
					}
				}
			}
		}
	}
return;
}

void MapManagerDrawBackground(MapManager* map, GameObjectPtr player, CameraPtr camera)
{
	if (map)
	{
		if (MapHasBackgroundLayer(map->map))
		{
			drawBackground(map, player, camera);
		}
	}
}


void MapManagerDrawBackdrop(MapManager* map, CameraPtr camera)
{
	if (map)
	{
		SpritePtr backdrop = MapGetBackdropSprite(map->map);
		if (backdrop)
		{
			TransformPtr transform = MapGetBackdropTransform(map->map);
			Vector2D cameraLoc = CameraGetLocation(camera);
			Vector2D anchor = MapGetParallaxAnchor(map->map);
			Vector2DSub(&anchor, &cameraLoc, &anchor);
			Vector2D scale = *TransformGetScale(transform);
			Vector2DSet(&cameraLoc, cameraLoc.x - (anchor.x * .05f), (cameraLoc.y * 1.1f) + (scale.y / 2.35f) - (anchor.y * .3f));

			//Vector2D mapdim = MapGetDimensionsPixels(map->map);
			//Vector2DSet(&parallax, parallax.x * .35f, (+((parallax.y / mapdim.y) * 1000)) + (mapdim.y/ 7.0f));
			////Vector2DScale(&parallax, &parallax, .3f);
			TransformSetTranslation(transform, &cameraLoc);
			CameraSpriteDraw(camera, backdrop, transform);
		}
	}
}


void MapCollisionCheck(GameObjectPtr MOB, MapManager* map)
{
	if (map && MOB)
	{
		if (MapHasForegroundLayer(map->map))
		{
			for (int i = 0; i < objCount; i++)
			{
				map->tile = *(map->gameObjArr + i);

				if (map->tile)
				{

					if (CollisionInRange(MOB, map->tile))
					{
						if ((!strcmp(GameObjectGetName(MOB), "Fireball") ||
							!strcmp(GameObjectGetName(MOB), "Arrows")) && strcmp(GameObjectGetName(map->tile), "TileInvisH") && strcmp(GameObjectGetName(map->tile), "TileInvisV"))
						{
							if (CollisionCheck(MOB, map->tile) && !GameObjectisDying(MOB))
							{
								GameObjectSetDying(MOB, true);
							}
						}
						GetCollisionType(MOB, map->tile);
					}
				}
			}
		}
	}
}


Vector2D MapDimensions(MapManager* map)
{
	return (map->mapDimensions);
}


// Shutdown the ...
void MapManagerShutdown(MapManager* map)
{
	if (map)
	{
		GameObjectFree(map->gameObjArr);
		/*GameObjectFree(&map->tile);*/

	}
}


void MapManagerUnload(MapManager* map)
{
	if (map)
	{
		if (MapHasForegroundLayer(map->map))
		{
			if (map->gameObjArr)
			{
				for (int y = 0; y < map->mapDimensions.y; y++)
				{
					for (int x = 0; x < map->mapDimensions.x; x++)
					{
						int i = 0;
						while ((i < objCount - 1) && (*(map->gameObjArr + i)))
						{
							i++;
						}

						//If slot is within bounds and is open
						if ((i < objCount - 1) && !(*(map->gameObjArr + i)))
						{
							AEGfxTextureUnload((SpriteSourceGetTexture(SpritegetSpriteSource(GameObjectGetSprite(*(map->gameObjArr + i))))));
						}
					}
				}
			}
		}

		if (map->backgroundTransform)
		{
			TransformFree(&map->backgroundTransform);
		}
		if (map->backgroundSprite)
		{
			SpriteFree(&map->backgroundSprite);
		}
		if (map->groundSprite)
		{
			SpriteFree(&map->groundSprite);
		}
		if (map->map)
		{
			MapFree(&map->map);
		}
		if(map->lightingManager)
			LightingManagerFreeAll(&map->lightingManager);
		
		if (map->minimap)
			MinimapUnload(map);
	}
}

Matrix2D MapManagerObjectGetDrawDistanceBoundsAdvanced(Vector2D translation, MapPtr map, Vector2D tileSize, float drawdistance)
{
	Matrix2D bounds;
	Matrix2DIdentity(&bounds);
	if (map)
	{
		Vector2D mapDims = MapGetDimensionsTiles(map);
		mapDims.x -= mapDims.x / 2;
		mapDims.y -= mapDims.y / 2;

		bounds.m[0][0] = AEClamp((translation.x - drawdistance) / tileSize.x, -mapDims.x, mapDims.x);
		bounds.m[0][1] = AEClamp((translation.x + drawdistance) / tileSize.x, -mapDims.x, mapDims.x);
		bounds.m[1][0] = AEClamp((translation.y - drawdistance) / tileSize.y, -mapDims.y, mapDims.y);
		bounds.m[1][1] = AEClamp((translation.y + drawdistance) / tileSize.y, -mapDims.y, mapDims.y);
	}
	return bounds;
}

Matrix2D MapManagerObjectGetDrawDistanceBounds(Vector2D translation, MapPtr map, Vector2D tileSize)
{
	return MapManagerObjectGetDrawDistanceBoundsAdvanced(translation, map, tileSize, getDrawDistance());
}


void MapManagerLightingManagerClearList(MapManager* map)
{
	if (map)
	{
		LightingManagerClearList(map->lightingManager);
	}
}

float getDrawDistance(void)
{
	if (LevelOverseerGetLevel() == Level_Boss)
	{
		return 3000;
	}
	else
	{
		return DRAWDISTANCE;
	}
}

//------------------------------------------------------------------------------
// Private Functions:
//------------------------------------------------------------------------------


void drawBackground(MapManager* map, GameObjectPtr player, CameraPtr camera)
{
	(player);
	Vector2D scale = TileSetGetTileDimensions(MapGetTileSet(map->map));
	TransformSetScale(map->backgroundTransform, &scale);
	Vector2D cameraLoc = CameraGetLocation(camera);
	Vector2D cameraTiles = MapTranslateWorldToArray(map->map, cameraLoc.x, cameraLoc.y);
	int drawdistx = (int)(getDrawDistance() / map->tileSize.x);
	int drawdisty = (int)(getDrawDistance() * .55f / map->tileSize.y);
	for (int y = (int)cameraTiles.y - drawdisty; y < (int)cameraTiles.y + drawdisty; y++)
	{
		for (int x = (int)cameraTiles.x - drawdistx; x < (int)cameraTiles.x + drawdistx; x++)
		{
			Vector2D location = MapTranslateArrayToWorld(map->map, x, y);
			int tileType = MapGetBackgroundTileTypeAtXY(map->map, x, y);
			TransformSetTranslation(map->backgroundTransform, &location);
			//set scale to row scale
			float alpha;
			float tints[4];
			float* tintsP = tints;
			calculateAccumulatedLight(map, location, &alpha, tintsP);
			alpha = AEClamp(alpha, DARKEST, 1.0f);
			for (int i = 0; i < 4; i++)
			{
				tints[i] = AEClamp(tints[i], 0, 5.0f);
			}

			switch (tileType)
			{
			case BACKGROUND:
				CameraSpriteDrawAdvanced(camera, map->backgroundSprite, map->backgroundTransform, tints[0] + alpha, tints[1] + alpha, tints[2] + alpha, 1.0f, AE_GFX_BM_BLEND);
				break;
			case GROUND:
				CameraSpriteDrawAdvanced(camera, map->groundSprite, map->backgroundTransform, 1, 1, 1, 1.0f, AE_GFX_BM_BLEND);
				break;

			case BROKENT:
				CameraSpriteDrawAdvanced(camera, map->brokenTSprite, map->backgroundTransform, tints[0] + alpha, tints[1] + alpha, tints[2] + alpha, 1.0f, AE_GFX_BM_BLEND);
				break;
			case BROKENB:
				CameraSpriteDrawAdvanced(camera, map->brokenBSprite, map->backgroundTransform, tints[0] + alpha, tints[1] + alpha, tints[2] + alpha, 1.0f, AE_GFX_BM_BLEND);
				break;
			case BROKENL:
				CameraSpriteDrawAdvanced(camera, map->brokenLSprite, map->backgroundTransform, tints[0] + alpha, tints[1] + alpha, tints[2] + alpha, 1.0f, AE_GFX_BM_BLEND);
				break;
			case BROKENR:
				CameraSpriteDrawAdvanced(camera, map->brokenRSprite, map->backgroundTransform, tints[0] + alpha, tints[1] + alpha, tints[2] + alpha, 1.0f, AE_GFX_BM_BLEND);
				break;
			case BROKENTL:
				CameraSpriteDrawAdvanced(camera, map->brokenTLSprite, map->backgroundTransform, tints[0] + alpha, tints[1] + alpha, tints[2] + alpha, 1.0f, AE_GFX_BM_BLEND);
				break;
			case BROKENTR:
				CameraSpriteDrawAdvanced(camera, map->brokenTRSprite, map->backgroundTransform, tints[0] + alpha, tints[1] + alpha, tints[2] + alpha, 1.0f, AE_GFX_BM_BLEND);
				break;
			case BROKENBL:
				CameraSpriteDrawAdvanced(camera, map->brokenBLSprite, map->backgroundTransform, tints[0] + alpha, tints[1] + alpha, tints[2] + alpha, 1.0f, AE_GFX_BM_BLEND);
				break;
			case BROKENBR:
				CameraSpriteDrawAdvanced(camera, map->brokenBRSprite, map->backgroundTransform, tints[0] + alpha, tints[1] + alpha, tints[2] + alpha, 1.0f, AE_GFX_BM_BLEND);
				break;

			case WINDOWT:
				CameraSpriteDrawAdvanced(camera, map->WINDOWTSprite, map->backgroundTransform, tints[0] + alpha, tints[1] + alpha, tints[2] + alpha, 1.0f, AE_GFX_BM_BLEND);
				break;
			case WINDOWB:
				CameraSpriteDrawAdvanced(camera, map->WINDOWBSprite, map->backgroundTransform, tints[0] + alpha, tints[1] + alpha, tints[2] + alpha, 1.0f, AE_GFX_BM_BLEND);
				break;
			case WINDOWL:
				CameraSpriteDrawAdvanced(camera, map->WINDOWLSprite, map->backgroundTransform, tints[0] + alpha, tints[1] + alpha, tints[2] + alpha, 1.0f, AE_GFX_BM_BLEND);
				break;
			case WINDOWR:
				CameraSpriteDrawAdvanced(camera, map->WINDOWRSprite, map->backgroundTransform, tints[0] + alpha, tints[1] + alpha, tints[2] + alpha, 1.0f, AE_GFX_BM_BLEND);
				break;
			case WINDOWTL:
				CameraSpriteDrawAdvanced(camera, map->WINDOWTLSprite, map->backgroundTransform, tints[0] + alpha, tints[1] + alpha, tints[2] + alpha, 1.0f, AE_GFX_BM_BLEND);
				break;
			case WINDOWTR:
				CameraSpriteDrawAdvanced(camera, map->WINDOWTRSprite, map->backgroundTransform, tints[0] + alpha, tints[1] + alpha, tints[2] + alpha, 1.0f, AE_GFX_BM_BLEND);
				break;
			case WINDOWBL:
				CameraSpriteDrawAdvanced(camera, map->WINDOWBLSprite, map->backgroundTransform, tints[0] + alpha, tints[1] + alpha, tints[2] + alpha, 1.0f, AE_GFX_BM_BLEND);
				break;
			case WINDOWBR:
				CameraSpriteDrawAdvanced(camera, map->WINDOWBRSprite, map->backgroundTransform, tints[0] + alpha, tints[1] + alpha, tints[2] + alpha, 1.0f, AE_GFX_BM_BLEND);
				break;
			case WINDOWM:
				CameraSpriteDrawAdvanced(camera, map->WINDOWMSprite, map->backgroundTransform, tints[0] + alpha, tints[1] + alpha, tints[2] + alpha, 1.0f, AE_GFX_BM_BLEND);
				break;
			}
		}
	}
}



bool tileInRange(MapManager * map, CameraPtr camera)
{
	if (map->tile)
	{
		Vector2D cameraLoc = CameraGetLocation(camera);
		Vector2D tileLoc = *TransformGetTranslation(GameObjectGetTransform(map->tile));
		if (Vector2DSquareDistance(&cameraLoc, &tileLoc) < (getDrawDistance() * getDrawDistance()))
		{
			return true;
		}
	}
	return false;
}

void MapManagerCalculateAccumulatedLight(MapManager* map, Vector2D tileLocation, float* alpha, float* tints)
{
	calculateAccumulatedLight(map, tileLocation, alpha, tints);
}

void calculateAccumulatedLight(MapManager* map, Vector2D tileLocation, float* alpha, float* tints)
{
	//The number of objects that are being tracked at the moment
	int num = LightingManagerGetCount(map->lightingManager);;
	float dist;
	*alpha = 0;
	for (int i = 0; i < 4; ++i)
	{
		*(tints + i) = 0;
	}
	float tintAlpha = 0;
	float lightMax[3] = { 0,0,0 };
	int count = 0;
	for (int i = 0; i < num; ++i)
	{
		//Get an objects location
		Vector2D location = LightingManagerGetLocation(map->lightingManager, i);
		int element = LightingManagerGetElement(map->lightingManager, i);
		float viewDistance = LightingManagerGetViewDistance(map->lightingManager, i);
		float lightingDistance = LightingManagerGetLightingDistance(map->lightingManager, i);
		float luminosity = LightingManagerGetLuminosity(map->lightingManager, i);
		dist = Vector2DSquareDistance(&tileLocation, &location);

		viewDistance = viewDistance * viewDistance;
		if (dist < viewDistance)
		{
			*alpha += (((viewDistance - dist)) / (viewDistance)) * luminosity;
		}

		if (element != POWERLESSL)
		{
			lightingDistance = lightingDistance * lightingDistance;
			if (dist < lightingDistance)
			{
				tintAlpha += ((((lightingDistance - dist)) / (lightingDistance)));
				if (tintAlpha != 0)
				{
					float brightnessDefault = LightingManagerGetBrightnessDefault(map->lightingManager, i);
					float brightnessValue = LightingManagerGetBrightnessValue(map->lightingManager, i);
					
					float lightR = lighting[element].colors[0] * brightnessDefault * brightnessValue * tintAlpha;
					float lightG = lighting[element].colors[1] * brightnessDefault * brightnessValue * tintAlpha;
					float lightB = lighting[element].colors[2] * brightnessDefault * brightnessValue * tintAlpha;
					*(tints) += lightR;
					*(tints + 1) += lightG;
					*(tints + 2) += lightB;

					if (lightR > lightMax[0])
					{
						lightMax[0] = lightR;
					}

					if (lightG > lightMax[1])
					{
						lightMax[1] = lightG;
					}

					if (lightB > lightMax[2])
					{
						lightMax[2] = lightB;
					}
					++count;
				}
				else
				{
					*(tints) = 0;
					*(tints + 1) = 0;
					*(tints + 2) = 0;
				}
			}
		}
	}
	if (tintAlpha != 0)
	{
		*(tints) = AEClamp(*(tints), 0, lightMax[0]);
		*(tints + 1) = AEClamp(*(tints + 1), 0, lightMax[1]);
		*(tints + 2) = AEClamp(*(tints + 2), 0, lightMax[2]);
	}
}

