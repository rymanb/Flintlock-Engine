//------------------------------------------------------------------------------
//
// Filename: MapManager.h
// Authors : Cyrus Bozorgzad
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

#pragma once

//------------------------------------------------------------------------------
// Include Files:
//------------------------------------------------------------------------------
#include "Vector2D.h"
#include "Matrix2D.h"
//------------------------------------------------------------------------------

#ifdef __cplusplus
extern "C" {
	/* Assume C declarations for C++ */
#endif

//------------------------------------------------------------------------------
// Forward References:
//------------------------------------------------------------------------------
	typedef struct GameObject GameObject, * GameObjectPtr;
	typedef struct Map* MapPtr;
	typedef struct Vector2D Vector2D;
	typedef struct Camera* CameraPtr;
	typedef struct Sprite* SpritePtr;
	typedef struct Transform* TransformPtr;
	typedef enum AEGfxBlendMode AEGfxBlendMode;
	typedef struct LightingManager* LightingManagerPtr;
	typedef struct Minimap* MinimapPtr;
//------------------------------------------------------------------------------
// Public Constants:
//------------------------------------------------------------------------------
	static const float DRAWDISTANCE = 850;
	static const float UPDATEDISTANCE = 1300;
	
//------------------------------------------------------------------------------
// Public Structures:
//------------------------------------------------------------------------------
	typedef struct MapManager
	{
		Vector2D mapDimensions;
		Vector2D tileSize;
		MapPtr map;
		GameObjectPtr tile;
		GameObjectPtr* gameObjArr;

		Matrix2D playerBounds;
		
		SpritePtr backgroundSprite;
		SpritePtr groundSprite;

		SpritePtr brokenTSprite;
		SpritePtr brokenBSprite;
		SpritePtr brokenLSprite;
		SpritePtr brokenRSprite;
		SpritePtr brokenTLSprite;
		SpritePtr brokenTRSprite;
		SpritePtr brokenBLSprite;
		SpritePtr brokenBRSprite;

		SpritePtr WINDOWTSprite;
		SpritePtr WINDOWBSprite;
		SpritePtr WINDOWLSprite;
		SpritePtr WINDOWRSprite;
		SpritePtr WINDOWTLSprite;
		SpritePtr WINDOWTRSprite;
		SpritePtr WINDOWBLSprite;
		SpritePtr WINDOWBRSprite;
		SpritePtr WINDOWMSprite;

		TransformPtr backgroundTransform;

		LightingManagerPtr lightingManager;

		MinimapPtr minimap;

	}MapManager;
	enum lightingTypes { POWERLESSL = 0, FIREL = 1, LIGHTNINGL = 2, EARTHL = 3, SOULFIREL = 4, WISPL };
//------------------------------------------------------------------------------
// Public Variables:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------

	void MapManagerLoad(MapManager* map, const char* filepath);

	void MapManagerInit(MapManager* map);

	// Update the ...
	// Params:
	//	 dt = Change in time (in seconds) since the last game loop.
	void MapManagerUnload(MapManager* map);
	void MapManagerDrawForeground(MapManager* map, GameObjectPtr player, CameraPtr camera);
	void MapManagerDrawBackground(MapManager* map, GameObjectPtr player, CameraPtr camera);
	void MapManagerDrawBackdrop(MapManager* map, CameraPtr camera);

	//GameObjectPtr MapManagerGetTile(MapManager* map);

	void MapCollisionCheck(GameObjectPtr MOB, MapManager* map);

	Vector2D MapDimensions(MapManager* map);

	// Shutdown the ...
	void MapManagerShutdown(MapManager* map);

	Matrix2D MapManagerObjectGetDrawDistanceBounds(Vector2D translation, MapPtr map, Vector2D tileSize);
	Matrix2D MapManagerObjectGetDrawDistanceBoundsAdvanced(Vector2D translation, MapPtr map, Vector2D tileSize, float drawdistance);
	void MapManagerLightingManagerClearList(MapManager* map);
	void MapManagerCalculateAccumulatedLight(MapManager* map, Vector2D tileLocation, float* alpha, float* tints);


	float getDrawDistance(void);
//------------------------------------------------------------------------------

#ifdef __cplusplus
}                       /* End of extern "C" { */
#endif

