//------------------------------------------------------------------------------
//
// Filename: Map.h
// Authors : Cyrus Bozorgzad
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

#pragma once

//------------------------------------------------------------------------------
// Include Files:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------

#ifdef __cplusplus
extern "C" {
	/* Assume C declarations for C++ */
#endif

//------------------------------------------------------------------------------
// Forward References:
//------------------------------------------------------------------------------
typedef struct Map* MapPtr;
typedef struct TileSet* TileSetPtr;
typedef struct Vector2D Vector2D;
typedef struct GameObject* GameObjectPtr;
typedef struct AEGfxVertexList AEGfxVertexList;
typedef struct Player Player;
typedef struct Sprite* SpritePtr;
typedef struct Transform* TransformPtr;
typedef enum GameStates GameStates;
typedef struct DialogueManager* DialogueManagerPtr;
//------------------------------------------------------------------------------
// Public Constants:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Structures:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Variables:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------

MapPtr MapCreate();
void MapFree(MapPtr* map);
void MapRead(MapPtr map, const char* filename);
const char* MapGetName(MapPtr map);
TileSetPtr MapGetTileSet(MapPtr map);
Vector2D MapGetDimensionsTiles(MapPtr map);
Vector2D MapGetDimensionsPixels(MapPtr map);
const char* MapGetFileName(MapPtr map);
int MapGetForegroundTileTypeAtXY(MapPtr map, int x, int y);
int MapGetEntityTypeAtXY(MapPtr map, int x, int y);
int MapGetEnemyNum(MapPtr map);
int MapGetPropsNum(MapPtr map);
int MapGetDialogueNum(MapPtr map);
void MapSetMapScaleAndOffset(MapPtr map, float winWidth, float winHeight);
Vector2D* MapGetOffset(MapPtr map);
Vector2D* MapGetScale(MapPtr map);
AEGfxVertexList* MapGetMesh(MapPtr map);

const char* MapGetForegroundTileNameAtXY(MapPtr map, int x, int y);
int MapGetForegroundNum(MapPtr map);
int MapGetPropTypeAtXY(MapPtr map, int x, int y);
int MapGetBackgroundTileTypeAtXY(MapPtr map, int x, int y);
int MapGetRandAtXY(MapPtr map, int x, int y);
Vector2D MapTranslateArrayToWorld(MapPtr map, int x, int y);
void MapSetPlayerSpawn(MapPtr map, Player* player);


DialogueManagerPtr MapGetDialogueManager(MapPtr map);

bool MapHasForegroundLayer(MapPtr map);
bool MapHasBackgroundLayer(MapPtr map);
bool MapHasEntityLayer(MapPtr map);
bool MapHasPropLayer(MapPtr map);

void MapUpdateCheckPoint(Player* player, MapPtr map);
bool MapCheckpointReached(MapPtr map);
TransformPtr MapGetBackdropTransform(MapPtr map);
SpritePtr MapGetBackdropSprite(MapPtr map);
Vector2D MapGetParallaxAnchor(MapPtr map);
GameStates* MapGetDoorsLeadTo(MapPtr map);
Vector2D MapGetTileSize(MapPtr map);
Vector2D MapTranslateWorldToArray(MapPtr map, float x, float y);
void MapUpdateDialogueManager(MapPtr map, GameObjectPtr anchor);

void MapSetCheckpoint(MapPtr map, Vector2D checkpoint);
//------------------------------------------------------------------------------

#ifdef __cplusplus
}                       /* End of extern "C" { */
#endif

