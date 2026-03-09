//------------------------------------------------------------------------------
//
// Filename: Map.c
// Authors : Cyrus Bozorgzad
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------
#include "stdafx.h"
#include "AEEngine.h"
#include "Map.h"
#include "Vector2D.h"
#include "TileSet.h"
#include "Stream.h"
#include "Trace.h"
#include "GameObject.h"
#include "Transform.h"
#include "Sprite.h"
#include "Mesh.h"
#include "System.h"
#include "player.h"
#include "SpriteSource.h"
#include "GameStateTable.h"
#include "PropManager.h"
#include "Random.h"
#include "PropManager.h"
#include <time.h>
#include "Dialogue.h"
#include "DialogueManager.h"

//------------------------------------------------------------------------------
// Private Constants:
//------------------------------------------------------------------------------
static float const CHECKPOINTSIZE = 300;
enum entities { _GRUNT, _GOOMBA, PLAYER = 5, ENTITYINVALID = -1 };
enum background {};
//------------------------------------------------------------------------------
// Private Structures:
//------------------------------------------------------------------------------
typedef struct Map
{
	//Name of the map
	char name[64];
	//Tileset for tile textures
	TileSetPtr tileSet;

	Vector2D tileSize;

	AEGfxVertexList* tileMesh;

	SpritePtr backdrop;
	TransformPtr backdropTransform;

	Vector2D parallaxAnchor;

	//Dimensions of map in tiles (ie. 20 tiles by 30 tiles)
	Vector2D dimensions;
	
	Vector2D dimensionsPixels;

	Vector2D offset;
	
	Vector2D scale;

	Vector2D checkpoint;

	//Name of the file where map data is stored
	char filename[64];
	//Tile location data
	int* foreground;

	int* background;

	//Enemy spawn data
	int* entities;

	int* props;

	int* tileRandom;
	
	int* dialogue;

	DialogueManagerPtr dialogueManager;
	
	GameStates doorsLeadTo[4];

}Map;
//------------------------------------------------------------------------------
// Public Variables:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Private Variables:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Private Function Declarations:
//------------------------------------------------------------------------------
void MapReadArray(MapPtr map, int* arr, Stream stream);
int* MapGenerateArray(MapPtr map, const char* name, bool rand);
void MapReadRandomArray(MapPtr map, int* arr);
//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------

//Creates a map given a name, a tileset, a filename for the map data and the dimensions of the map
MapPtr MapCreate()
{
	MapPtr newMap = calloc(1, sizeof(Map));
	if (newMap)
	{
		Vector2DSet(&newMap->checkpoint, 0, 0);
		newMap->tileMesh = MeshCreateQuad(0.5f, 0.5f, 1.0f, 1.0f, "Mesh1x1");
		newMap->tileSet = TileSetCreate();
		newMap->backdrop = NULL;
		return newMap;
	}
	else
	{
		return NULL;
	}
}

//Frees a map
void MapFree(MapPtr* map)
{
	if (map)
	{
		TileSetFree(&(*map)->tileSet);
		AEGfxMeshFree((*map)->tileMesh);
		if ((*map)->backdrop)
		{
			SpriteSourcePtr spritesrc = SpritegetSpriteSource((*map)->backdrop);
			AEGfxTextureUnload(SpriteSourceGetTexture(spritesrc));
			SpriteSourceFree(&spritesrc);
			SpriteFree(&(*map)->backdrop);
		}

		free((*map)->foreground);
		free((*map)->entities);
		free((*map)->background);
		free((*map)->dialogue);
		free((*map)->props);
		free(*map);
		*map = NULL;
	}
}

AEGfxVertexList* MapGetMesh(MapPtr map)
{
	if (map)
	{
		return map->tileMesh;
	}

	return NULL;
}

//Reads a map from the mapdata (.csv format)
void MapRead(MapPtr map, const char* filename)
{
	char pathName[FILENAME_MAX] = "";
	sprintf_s(pathName, _countof(pathName), "Data/mapData/%s/%sData.txt", filename, filename);
	strcpy_s(map->filename, 64, filename);

	if (map)
	{
		Stream stream = StreamOpen(pathName);
		TraceMessage("Opened %s for read", filename);
		if (stream)
		{
			//Set name
			strcpy_s(map->name, 64, StreamReadToken(stream));

			//Set dimensions (tiles) in map
			Vector2D dimensions; StreamReadVector2D(stream, &dimensions);
			Vector2DSet(&map->dimensions, dimensions.x, dimensions.y);

			char tileset[FILENAME_MAX]; strcpy_s(tileset, _countof(tileset), StreamReadToken(stream));
			sprintf_s(pathName, _countof(pathName), "Data/tilesetData/%sTilesetData.txt", tileset);
			//Read in tileset
			TileSetRead(map->tileSet, pathName);

			map->tileSize = TileSetGetTileDimensions(map->tileSet);
			Vector2DSet(&map->dimensionsPixels, dimensions.x * map->tileSize.x, dimensions.y * map->tileSize.y);

			char token[FILENAME_MAX] = "";
			strcpy_s(token, FILENAME_MAX, StreamReadToken(stream));
			if (!strcmp(token, "Backdrop"))
			{
				map->backdrop = SpriteCreate();
				strcpy_s(token, FILENAME_MAX, StreamReadToken(stream));
				sprintf_s(pathName, FILENAME_MAX, "Assets/backdrops/%s.png", token);
				AEGfxTexturePtr texture = AEGfxTextureLoad(pathName);
				SpriteSourcePtr spriteSrc = SpriteSourceCreate(1, 1, texture);
				SpriteSetSpriteSource(map->backdrop, spriteSrc);
				SpriteSetMesh(map->backdrop, map->tileMesh);

				map->backdropTransform = TransformCreate();
				Vector2D scale;
				StreamReadVector2D(stream, &scale);
				//Vector2D mapDim = MapGetDimensionsPixels(map);
				//Vector2DSet(&scale, (scale.x * (mapDim.x / scale.x)), (scale.y * (mapDim.y / scale.y)));
				Vector2DSet(&scale, scale.x * 3, scale.y * 3);

				TransformSetScale(map->backdropTransform, &scale);
			}

			//Read in doorsLeadTo
			strcpy_s(token, FILENAME_MAX, StreamReadToken(stream));
			if (!strcmp(token, "DoorsLeadTo"))
			{
				strcpy_s(token, FILENAME_MAX, StreamReadToken(stream));
				while (!strcmp(token, "DOOR"))
				{
					int doorNum = StreamReadInt(stream);
					int connectedTo = StreamReadInt(stream);

					map->doorsLeadTo[doorNum] = (GameStates)connectedTo;

					strcpy_s(token, FILENAME_MAX, StreamReadToken(stream));
				}
			}
			
			if (!strcmp(token, "Dialogue"))
			{
				map->dialogueManager = DialogueManagerCreate();
				if (map->dialogueManager)
				{
					strcpy_s(token, FILENAME_MAX, StreamReadToken(stream));
					sprintf_s(pathName, FILENAME_MAX, "Data/dialogueData/%s.txt", map->name);
					map->dialogue = MapGenerateArray(map, "Dialogue", false);
					DialogueManagerRead(map->dialogueManager, map, pathName);
					DialogueManagerSetArray(map->dialogueManager, map->dialogue);
					DialogueManagerSetLocations(map->dialogueManager, map, map->dimensions);
				}
			}



			Vector2D windowDimensions = getWindowDimensions();
			MapSetMapScaleAndOffset(map, windowDimensions.x, windowDimensions.y);

			//Close mapData file
			StreamClose(&stream);
			TraceMessage("Closed %s file.", pathName);
				
			map->background = MapGenerateArray(map, "Background", false);
			map->foreground = MapGenerateArray(map, "Foreground", false);
			map->entities = MapGenerateArray(map, "Entities", false);
			map->props = MapGenerateArray(map, "Props", false);
			map->tileRandom = MapGenerateArray(map, "tileRandom", true);

		}
	}
	else
	TraceMessage("Could not open %s!", filename);
}

//Returns the name of the map
const char* MapGetName(MapPtr map)
{
	if (map)
	{
		return map->name;
	}
	return NULL;
}

//Returns the ptr to the tileset that the map is using
TileSetPtr MapGetTileSet(MapPtr map)
{
	if (map)
	{
		return map->tileSet;
	}
	return NULL;
}

//Returns the dimensions of the map
Vector2D MapGetDimensionsTiles(MapPtr map)
{
	if (map)
	{
		return map->dimensions;
	}
	Vector2D zero; Vector2DZero(&zero);
	return zero;
}

//Returns the dimensions of the map
Vector2D MapGetDimensionsPixels(MapPtr map)
{
	if (map)
	{
		return map->dimensionsPixels;
	}
	Vector2D zero; Vector2DZero(&zero);
	return zero;
}

//Returns the filename of the map data file
const char* MapGetFileName(MapPtr map)
{
	if (map)
	{
		return map->filename;
	}
	return NULL;
}


//Returns the tile type at a given x and y location in the foreground array (FLOOR=0, RIGHTWALL=1, LEFTWALL=2, PLATFORM=3, BACKGROUND=4)
int MapGetForegroundTileTypeAtXY(MapPtr map, int x, int y)
{
	if (map && map->foreground)
	{
		if ((x < map->dimensions.x && x >= 0) && (y < map->dimensions.y && y >= 0))
		{
			return *(map->foreground + ((int)map->dimensions.x * y) + x);
		}
	}
	return -1;
}

//Returns the tile type at a given x and y location in the background array
int MapGetBackgroundTileTypeAtXY(MapPtr map, int x, int y)
{
	if (map && map->background)
	{
		if ((x < map->dimensions.x && x >= 0) && (y < map->dimensions.y && y >= 0))
		{
			return *(map->background + ((int)map->dimensions.x * y) + x);
		}
	}
	return -1;
}


//Returns the entity type at a given x and y location in the entity array (ENEMY=0, _GOOMBA=1, PLAYER=2)
int MapGetEntityTypeAtXY(MapPtr map, int x, int y)
{
	if (map && map->entities)
	{
		if ((x < map->dimensions.x && x >= 0) && (y < map->dimensions.y && y >= 0))
		{
			return *(map->entities + ((int)map->dimensions.x * y) + x);
		}
	}
	return 0;
}

//Returns the prop type at a given x and y location in the prop array
int MapGetPropTypeAtXY(MapPtr map, int x, int y)
{
	if (map && map->props)
	{
		if ((x < map->dimensions.x && x >= 0) && (y < map->dimensions.y && y >= 0))
		{
			return *(map->props + ((int)map->dimensions.x * y) + x);
		}
	}
	return 0;
}

//Returns the tile type at a given x and y location in the background array
int MapGetRandAtXY(MapPtr map, int x, int y)
{
	if (map && map->tileRandom)
	{
		if ((x < map->dimensions.x && x >= 0) && (y < map->dimensions.y && y >= 0))
		{
			return *(map->tileRandom + ((int)map->dimensions.x * y) + x);
		}
	}
	return 0;
}



int MapGetEnemyNum(MapPtr map)
{
	if (map && map->entities)
	{
		int count = 0;
		for (int y = 0; y < (int)map->dimensions.y; y++)
		{
			for (int x = 0; x < (int)map->dimensions.x; x++)
			{
				int value = *(map->entities + ((int)map->dimensions.x * y) + x);
				if  (value != ENTITYINVALID && value != PLAYER)
				{
					count++;
				}
			}
		}
		return count;
	}
	return 0;
}

int MapGetForegroundNum(MapPtr map)
{
	if (map && map->foreground)
	{
		int count = 0;
		for (int y = 0; y < (int)map->dimensions.y; y++)
		{
			for (int x = 0; x < (int)map->dimensions.x; x++)
			{
				int value = *(map->foreground + ((int)map->dimensions.x * y) + x);
				if (value != TILEINVALID)
				{
					count++;
				}
			}
		}
		return count;
	}
	return 0;
}

int MapGetDialogueNum(MapPtr map)
{
	if (map && map->dialogue)
	{
		int count = 0;
		for (int y = 0; y < (int)map->dimensions.y; y++)
		{
			for (int x = 0; x < (int)map->dimensions.x; x++)
			{
				int value = *(map->dialogue + ((int)map->dimensions.x * y) + x);
				if (value != TILEINVALID)
				{
					count++;
				}
			}
		}
		return count;
	}
	return 0;
}



int MapGetPropsNum(MapPtr map)
{
	if (map && map->props)
	{
		int count = 0;
		for (int y = 0; y < (int)map->dimensions.y; y++)
		{
			for (int x = 0; x < (int)map->dimensions.x; x++)
			{
				int value = *(map->props + ((int)map->dimensions.x * y) + x);
				if (value != TILEINVALID)
				{
					count++;
				}
			}
		}
		return count;
	}
	return 0;
}

//Returns the name of a tile type at a given x and y locatioon in the tileArray (FLOOR=0, RIGHTWALL=1, LEFTWALL=2, PLATFORM=3, BACKGROUND=4)
const char* MapGetForegroundTileNameAtXY(MapPtr map, int x, int y)
{
	if (map && map->foreground)
	{
		if ((x < map->dimensions.x && x >= 0) && (y < map->dimensions.y && y >= 0))
		{
			int value = *(map->foreground + ((int)map->dimensions.x * y) + x);
			switch (value)
			{
			case FLOOR:
				return "TileFloor";
			case RIGHTWALL:
				return "TileRightWall";
			case LEFTWALL:
				return "TileLeftWall";
			case PLATFORM:
				return "TilePlatform";
			case BACKGROUND:
				return "TileBackground";
			case SPIKES:
				return "TileSpikes";
			case CORNER0:
				return "TileCorner0";
			case CORNER1:
				return "TileCorner1";
			case CORNER2:
				return "TileCorner2";
			case CORNER3:
				return "TileCorner3";
			case INVISV:
				return "TileInvisV";
			case INVISH:
				return "TileInvisH";
			}
		}
	}
	return 0;
}

void MapSetMapScaleAndOffset(MapPtr map, float winWidth, float winHeight)
{
	Vector2D tileDimensions = TileSetGetTileDimensions(map->tileSet);
	Vector2D dimensions; Vector2DSet(&dimensions, map->dimensions.x * tileDimensions.x, map->dimensions.y * tileDimensions.y);
	
	map->scale.x = winWidth /  dimensions.x;
	map->scale.y = winHeight / dimensions.y;

	map->offset.x = -(winWidth / 2.0f) + ((tileDimensions.x * map->scale.x) / 2.0f);
	map->offset.y = (winHeight / 2.0f) - ((tileDimensions.y * map->scale.y) / 2.0f);
}

Vector2D* MapGetScale(MapPtr map)
{
	return &map->scale;
}

Vector2D* MapGetOffset(MapPtr map)
{
	return &map->offset;
}

Vector2D MapGetParallaxAnchor(MapPtr map)
{
	return map->parallaxAnchor;
}

Vector2D MapTranslateArrayToWorld(MapPtr map, int x, int y)
{
	Vector2D translation; 
	Vector2DSet(&translation, ((x * map->tileSize.x) - (map->dimensionsPixels.x / 2.0f)) + (map->tileSize.x / 2.0f), (-(y * map->tileSize.y) + (map->dimensionsPixels.y / 2.0f)) - (map->tileSize.y / 2.0f));

	return translation;
}

Vector2D MapTranslateWorldToArray(MapPtr map, float x, float y)
{
	Vector2D translation;
	y *= -1;
	Vector2DSet(&translation, (x / map->tileSize.x) + (map->dimensions.x / 2.0f),
		(y / map->tileSize.y) + (map->dimensions.y / 2.0f));
	return translation;
}

void MapSetPlayerSpawn(MapPtr map, Player* player)
{
	if (map && player)
	{
		Vector2D playerPos;
		TransformPtr transform = GameObjectGetTransform(player->playerObject);

		Vector2D wispPos;
		TransformPtr wispTranform = GameObjectGetTransform(player->wisp.wispObject);

		if (MapCheckpointReached(map))
		{
			playerPos = map->checkpoint;
			wispPos = map->checkpoint;
		}
		else
		{
			for (int y = 0; y < map->dimensions.y; y++)
			{
				for (int x = 0; x < map->dimensions.x; x++)
				{
					if (MapGetEntityTypeAtXY(map, x, y) == PLAYER)
					{
						playerPos = MapTranslateArrayToWorld(map, x, y);
						wispPos = MapTranslateArrayToWorld(map, x, y);
						map->parallaxAnchor = playerPos;

					}
				}
			}
		}
		TransformSetTranslation(transform, &playerPos);
		TransformSetTranslation(wispTranform, &wispPos);
	}
}

bool MapHasForegroundLayer(MapPtr map)
{
	if (map)
	{
		if (map->foreground)
		{
			return true;
		}
	}
	return false;
}

bool MapHasBackgroundLayer(MapPtr map)
{
	if (map)
	{
		if (map->background)
		{
			return true;
		}
	}
	return false;
}

bool MapHasEntityLayer(MapPtr map)
{
	if (map)
	{
		if (map->entities)
		{
			return true;
		}
	}
	return false;
}

bool MapHasPropLayer(MapPtr map)
{
	if (map)
	{
		if (map->props)
		{
			return true;
		}
	}
	return false;
}

SpritePtr MapGetBackdropSprite(MapPtr map)
{
	if (map)
	{
		return map->backdrop;
	}
	return NULL;
}

TransformPtr MapGetBackdropTransform(MapPtr map)
{
	if (map)
	{
		return map->backdropTransform;
	}
	return NULL;
}


DialogueManagerPtr MapGetDialogueManager(MapPtr map)
{
	if (map)
	{
		return map->dialogueManager;
	}

	return NULL;
}

void MapUpdateCheckPoint(Player* player, MapPtr map)
{
	(map);
	(player);
	//if (map && player)
	//{
	//	Vector2D playerPos = *TransformGetTranslation(GameObjectGetTransform(player->playerObject));
	//	Vector2D playerScale = *TransformGetScale(GameObjectGetTransform(player->playerObject));
	//	for (int y = 0; y < map->dimensions.y; y++)
	//	{
	//		for (int x = 0; x < map->dimensions.x; x++)
	//		{
	//			if (MapGetPropTypeAtXY(map, x, y) == PROPCHECKPOINT)
	//			{
	//				Vector2D checkpointloc = MapTranslateArrayToWorld(map, x, y);
	//				float distance = Vector2DSquareDistance(&playerPos, &checkpointloc);
	//				if (distance < ((playerScale.y * playerScale.y) + (CHECKPOINTSIZE * CHECKPOINTSIZE)))
	//				{
	//					map->checkpoint = checkpointloc;
	//				}
	//			}
	//		}
	//	}
	//}
}

void MapSetCheckpoint(MapPtr map, Vector2D checkpoint)
{
	if (map)
	{
		map->checkpoint = checkpoint;
	}
}

void MapUpdateDialogueManager(MapPtr map, GameObjectPtr anchor)
{
	if (map->dialogueManager)
	{
		DialogueManagerUpdate(map->dialogueManager, anchor);
	}
}

bool MapCheckpointReached(MapPtr map)
{
	if (map)
	{
		if (map->checkpoint.x != 0 || map->checkpoint.y != 0)
		{
			return true;
		}
	}
	return false;
}

GameStates* MapGetDoorsLeadTo(MapPtr map)
{
	if (map && map->doorsLeadTo)
	{
		return map->doorsLeadTo;
	}
	return NULL;
}

Vector2D MapGetTileSize(MapPtr map)
{
	Vector2D empty = { 0,0 };
	if (map)
	{
		return map->tileSize;
	}
	return empty;
}

//------------------------------------------------------------------------------
// Private Functions:
//------------------------------------------------------------------------------

void MapReadArray(MapPtr map, int* arr, Stream stream)
{
	//Open csv file
	if (stream)
	{
		if (arr)
		{
			StreamReadIntArray(stream, arr, (int)map->dimensions.x, (int)map->dimensions.y);
		}
	}
}

void MapReadRandomArray(MapPtr map, int* arr)
{

	if (arr)
	{
		int y, x;
		for (y = 0; y < (int)map->dimensions.y; y++)
		{
			for (x = 0; x < (int)map->dimensions.x; x++)
			{
				*(arr + ((int)map->dimensions.x * y) + x) = rand();
			}
		}
	}
	else
		TraceMessage("array in %s was not initialized correctly.", map->name);
}

int* MapGenerateArray(MapPtr map, const char* name, bool rand)
{
	int* arr = NULL;
	char pathName[FILENAME_MAX] = "";
	sprintf_s(pathName, _countof(pathName), "Data/mapData/%s/%s_%s.csv", map->filename, map->filename, name);

	Stream stream = StreamOpen(pathName);
	if(stream)
	{
		//Allocate space for enemyArray
		arr = calloc(1, (int)(map->dimensions.x * map->dimensions.y) * sizeof(int));
		if (arr)
		{
			if (rand)
			{
				MapReadRandomArray(map, arr);
			}
			else
			{
				MapReadArray(map, arr, stream);
			}
			return arr;
		}
	}
	return NULL;
}