//------------------------------------------------------------------------------
//
// Filename: Minimap.c
// Authors : Cyrus Bozorgzad
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "Minimap.h"
#include "AEEngine.h"
#include "MapManager.h"
#include "Map.h"
#include "Vector2D.h"
#include "Tile.h"
#include "TileSet.h"
#include "player.h"
#include "Sprite.h"
#include "Transform.h"
#include "Props.h"
#include "Mesh.h"
#include "Camera.h"
#include "System.h"
#include "SpriteSource.h"
#include "GameObject.h"
#include <math.h>

//#define MINIMAPCHECKPOINT 99
//#define MINIMAPLAYER 98
//#define MINIMAPBGTINT 97
//#define MINIMAPBGTINT 97
//------------------------------------------------------------------------------
// Private Constants:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Private Structures:
//------------------------------------------------------------------------------

enum MINIMAPIDS { BACKGROUNDINVIS, FOREGROUNDINVIS, CHECKPOINTINVIS, PLAYERINVIS, DOORINVIS,
									BACKGROUNDVISIBLE, FOREGROUNDVISIBLE, CHECKPOINTVISIBLE, PLAYERVISIBLE, DOORVISIBLE};

typedef struct Minimap 
{
	Vector2D mapDims;
	int* arr;
	Vector2D location;
	Vector2D scale;

	SpritePtr playerSprite;
	SpritePtr checkpointSprite;
	SpritePtr doorSprite;

	AEGfxTexture* texture;
	SpriteSourcePtr spriteSrc;
	SpritePtr drawSprite;

	TransformPtr drawTransform;
}Minimap;

//------------------------------------------------------------------------------
// Public Variables:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Private Variables:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Private Function Declarations:
//------------------------------------------------------------------------------
void readMapArr(MapManager* map, MinimapPtr minimap);
void drawSprite(MinimapPtr minimap, CameraPtr camera, SpritePtr sprite, Vector2D scale, Vector2D translation);
AEGfxTexture* createMinimapTexture(MapManager* map);
//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------

MinimapPtr MinimapCreate() 
{
	MinimapPtr minimap = calloc(1, sizeof(Minimap));
	if (minimap)
	{
		minimap->doorSprite = SpriteCreate();
		minimap->playerSprite = SpriteCreate();
		minimap->checkpointSprite = SpriteCreate();

		minimap->drawSprite = SpriteCreate();
		minimap->drawTransform = TransformCreate();
		return minimap;
	}
	else
		return NULL;
}

void MinimapLoad(MapManager* map, Vector2D location, Vector2D scale)
{
	if (map)
	{
		MinimapPtr minimap = map->minimap;
		minimap->mapDims = MapGetDimensionsTiles(map->map);
	

		minimap->location = location;
		minimap->scale = scale;

		minimap->arr = calloc((int)minimap->mapDims.x * (int)minimap->mapDims.y, sizeof(int));
		readMapArr(map, minimap);


		AEGfxVertexList* doorMesh = MeshCreateColoredQuad(.5f, .5f, 1, 1, "minimapDoor", 0xFF0000FF);
		AEGfxVertexList* playerMesh = MeshCreateColoredQuad(.5f, .5f, 1, 1, "minimapPlayer", 0xFFff2b29);
		AEGfxVertexList* checkpointMesh = MeshCreateColoredQuad(.5f, .5f, 1, 1, "minimapCheckpoint", 0xFF41eb00);

		SpriteSetMesh(minimap->doorSprite, doorMesh);
		SpriteSetMesh(minimap->playerSprite, playerMesh);
		SpriteSetMesh(minimap->checkpointSprite, checkpointMesh);


		SpriteSetMesh(minimap->drawSprite, MeshCreateQuad(.5f, .5f, 1, 1, "minimapMesh"));


		Vector2D minimapscale = { map->mapDimensions.x * minimap->scale.x, map->mapDimensions.y * minimap->scale.y };
		Vector2D windims = getWindowDimensions();
		while (minimapscale.x > (windims.x * .9f) || minimapscale.y > (windims.y * .9f))
		{
			minimap->scale.x *= .95f;
			minimap->scale.y *= .95f;
			Vector2DSet(&minimapscale, map->mapDimensions.x * minimap->scale.x, map->mapDimensions.y * minimap->scale.y);
		}
	}
}

void MinimapUnload(MapManager* map)
{
	if (map && map->minimap)
	{
		MinimapPtr minimap = map->minimap;
		AEGfxMeshFree(SpriteGetMesh(minimap->doorSprite));
		AEGfxMeshFree(SpriteGetMesh(minimap->playerSprite));
		AEGfxMeshFree(SpriteGetMesh(minimap->checkpointSprite));

		SpriteFree(&minimap->doorSprite);
		SpriteFree(&minimap->playerSprite);
		SpriteFree(&minimap->checkpointSprite);
		SpriteFree(&minimap->drawSprite);


		SpriteSourceFree(&minimap->spriteSrc);
		TransformFree(&minimap->drawTransform);

		free(minimap->arr);
		free(map->minimap);
		map->minimap = NULL;
	}
}

void MinimapDraw(MapManager* map, Player* player, CameraPtr camera)
{
	MinimapPtr minimap = map->minimap;
	if (map && player && camera && map->minimap)
	{
		AEGfxTextureUnload(SpriteSourceGetTexture(minimap->spriteSrc));
		SpriteSourceFree(&minimap->spriteSrc);

		minimap->texture = createMinimapTexture(map);
		minimap->spriteSrc = SpriteSourceCreate(1, 1, minimap->texture);
		SpriteSetSpriteSource(minimap->drawSprite, minimap->spriteSrc);
		//--------------DRAW MINIMAP------------------------

		Vector2D cameraLocation = CameraGetLocation(camera);
		Vector2D scale = { map->mapDimensions.x * minimap->scale.x, map->mapDimensions.y * minimap->scale.y };

		Vector2D translation = cameraLocation;

		drawSprite(minimap, camera, minimap->drawSprite, scale, translation);

		//--------------DRAW PLAYER------------------------
		Vector2DAdd(&translation, &cameraLocation, &minimap->location);
		translation.x -= scale.x * .5f;
		translation.y += scale.y * .5f;

		Vector2D playerTranslation = *TransformGetTranslation(GameObjectGetTransform(player->playerObject));
		Vector2D playerPos = MapTranslateWorldToArray(map->map, playerTranslation.x, playerTranslation.y);
		int playerX = (int)playerPos.x;
		int playerY = (int)playerPos.y;

		translation.x += playerX * minimap->scale.x;
		translation.y -= playerY * minimap->scale.y;

		//Set scale
		scale = minimap->scale;
		Vector2DScale(&scale, &scale, 2.25f);
		drawSprite(minimap, camera, minimap->playerSprite, scale, translation);

		for (int y = 0; y < minimap->mapDims.y; y += 1)
		{
			for (int x = 0; x < minimap->mapDims.x; x += 1)
			{
				int value = *(map->minimap->arr + ((int)map->minimap->mapDims.x * y) + x);
				if (value == CHECKPOINTVISIBLE || value == DOORVISIBLE)
				{
					Vector2DAdd(&translation, &cameraLocation, &minimap->location);
					Vector2DSet(&scale, map->mapDimensions.x * minimap->scale.x, map->mapDimensions.y * minimap->scale.y);
					translation.x -= scale.x * .5f;
					translation.y += scale.y * .5f;
					translation.x += x * minimap->scale.x;
					translation.y -= y * minimap->scale.y;


					if (value == CHECKPOINTVISIBLE)
					{
						scale = minimap->scale;
						Vector2DScale(&scale, &scale, 1.75f);
						drawSprite(minimap, camera, minimap->checkpointSprite, scale, translation);
					}

					if (value == DOORVISIBLE)
					{
						scale = minimap->scale;
						Vector2DScale(&scale, &scale, 2.0f);
						scale.y *= 1.5f;
						drawSprite(minimap, camera, minimap->doorSprite, scale, translation);
					}
				}
			}
		}
	}
}

void MinimapUpdate(MapManager* map, Player* player)
{
	MinimapPtr minimap = map->minimap;
	if (map && player && minimap)
	{
		//--------------UPDATE TINTS FOR TILES------------------------
		Vector2D playerTranslation = *TransformGetTranslation(GameObjectGetTransform(player->playerObject));
		Vector2D playerPos = MapTranslateWorldToArray(map->map, playerTranslation.x, playerTranslation.y);
		int playerX = (int)playerPos.x;
		int playerY = (int)playerPos.y;
		for (int y = 0; y < minimap->mapDims.y; y += 1)
		{
			for (int x = 0; x < minimap->mapDims.x; x += 1)
			{
				int value = *(minimap->arr + ((int)minimap->mapDims.x * y) + x);
				if (value != TILEINVALID)
				{
					if (abs(x - playerX) < 5 && abs(y - playerY) < 5)
					{
						if (value == BACKGROUNDINVIS)
						{
							*(minimap->arr + ((int)minimap->mapDims.x * y) + x) = BACKGROUNDVISIBLE;
						}
						if (value == FOREGROUNDINVIS)
						{
							*(minimap->arr + ((int)minimap->mapDims.x * y) + x) = FOREGROUNDVISIBLE;
						}
						if (value == CHECKPOINTINVIS)
						{
							*(minimap->arr + ((int)minimap->mapDims.x * y) + x) = CHECKPOINTVISIBLE;
						}
						if (value == DOORINVIS)
						{
							*(minimap->arr + ((int)minimap->mapDims.x * y) + x) = DOORVISIBLE;
						}
					}
				}
			}
		}
	}
}
//------------------------------------------------------------------------------
// Private Functions:
//------------------------------------------------------------------------------

void readMapArr(MapManager* map, MinimapPtr minimap)
{
	if (map)
	{
		for (int y = 0; y < minimap->mapDims.y; ++y)
		{
			for (int x = 0; x < minimap->mapDims.x; ++x)
			{
				int foreground = MapGetForegroundTileTypeAtXY(map->map, x, y);
				int background = MapGetBackgroundTileTypeAtXY(map->map, x, y);
				int prop = MapGetPropTypeAtXY(map->map, x, y);

				*(minimap->arr + ((int)minimap->mapDims.x * y) + x) = TILEINVALID;

				if (background != TILEINVALID)
					*(minimap->arr + ((int)minimap->mapDims.x * y) + x) = BACKGROUNDINVIS;

				if (foreground != TILEINVALID)
					*(minimap->arr + ((int)minimap->mapDims.x * y) + x) = FOREGROUNDINVIS;

				if (prop == PROPCHECKPOINT)
					*(minimap->arr + ((int)minimap->mapDims.x * y) + x) = CHECKPOINTINVIS;
				
				if (PropIsDoor(prop))
					*(minimap->arr + ((int)minimap->mapDims.x * y) + x) = DOORINVIS;

			}
		}
	}
}

void drawSprite(MinimapPtr minimap, CameraPtr camera, SpritePtr sprite, Vector2D scale, Vector2D translation)
{
	SpriteSetAlpha(sprite, .75f);
	TransformSetTranslation(minimap->drawTransform, &translation);
	TransformSetScale(minimap->drawTransform, &scale);
	TransformPtr windowTransform = SystemGetWindowScalingTransform();
	CameraTransform(camera, minimap->drawTransform, windowTransform);
	SpriteDraw(sprite, windowTransform);
}

AEGfxTexture* createMinimapTexture(MapManager* map)
{
	int xDim = (int)map->minimap->mapDims.x;
	int yDim = (int)map->minimap->mapDims.y;
	int count = (xDim) * (yDim) * 4;
	u8* pColors = calloc(count, sizeof(u8));

	if (pColors)
	{
		for (int y = 0; y < yDim; ++y)
		{
			for (int x = 0; x < xDim; ++x)
			{

				int value = *(map->minimap->arr + ((int)map->minimap->mapDims.x * y) + x);
				u8 color[4] = { 0,0,0,0 };

				if (value == BACKGROUNDVISIBLE)
				{
					color[0] = 0x55;
					color[1] = 0x55;
					color[2] = 0x55;
					color[3] = 0x88;
				}
				else if (value == FOREGROUNDVISIBLE)
				{
					color[0] = 0x99;
					color[1] = 0x99;
					color[2] = 0x99;
					color[3] = 0x88;
				}
				else if (value == CHECKPOINTVISIBLE)
				{
					color[0] = 0x33;
					color[1] = 0xCC;
					color[2] = 0x33;
					color[3] = 0xAA;
				}
				else
				{
					color[0] = 0xFF;
					color[1] = 0xFF;
					color[2] = 0xFF;
					color[3] = 0x00;
				}

				for (int i = 0; i < 4; ++i)
				{
					*((pColors + (xDim * y * 4) + (x * 4)) + i) = color[i];
				}
			}
		}
		AEGfxTexture* minimapTexture = AEGfxTextureLoadFromMemory(pColors, xDim, yDim);
		free(pColors);
		return minimapTexture;
	}
	return NULL;
}