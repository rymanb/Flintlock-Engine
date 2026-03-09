//------------------------------------------------------------------------------
//
// Filename: PropManager.h
// Authors : Cyrus Bozorgzad
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

#pragma once

//------------------------------------------------------------------------------
// Include Files:
//------------------------------------------------------------------------------
#include "Enemy.h"
//------------------------------------------------------------------------------

#ifdef __cplusplus
extern "C" {
	/* Assume C declarations for C++ */
#endif

//------------------------------------------------------------------------------
// Forward References:
//------------------------------------------------------------------------------
	typedef struct AEGfxVertexList AEGfxVertexList;
	typedef struct AEGfxTexture AEGfxTexture;
	typedef struct AEGfxTexture* AEGfxTexturePtr;
	typedef struct Camera* CameraPtr;

	typedef struct GameObject* GameObjectPtr;
	typedef struct SpriteSource* SpriteSourcePtr;
	typedef struct Vector2D Vector2D;
	typedef struct Prop* PropPtr;
	typedef struct PropManager PropManager;
	typedef struct Map* MapPtr;
	typedef struct MapManager MapManager;

//------------------------------------------------------------------------------
// Public Constants:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Structures:
//------------------------------------------------------------------------------

	typedef enum propsList { PROPINVALID = -1, PROPDOOR, PROPDOOR1, PROPDOOR2, PROPDOOR3, PROPCHECKPOINT, PROPEARTHRUNE, PROPFIRERUNE, PROPLIGHTNINGRUNE,
		PROPLANTERN, PROPTORCH, PROPCANDLE, PROPBOOKSHELF, PROPBUST, PROPCAGE, PROPTABLE, PROPVASEBIG, PROPVASESMALL, PROPRILEY, PROPNATE, PROPLOOSEY, PROPPORTER,
		PROPTHRONE, PROPBAGUETTE, PROPS } propsList;
	enum propsState { PROPSTATEINVALID = -1, PROPSTATEUNUSED, PROPSTATEUSED, PROPSTATEIDLE, PROPSSTATE };

	typedef struct PropSpriteData
	{
		AEGfxVertexList* vertexList[MESH];
		AEGfxTexture* texture[PROPS][PROPSSTATE];
		SpriteSourcePtr spriteSrc[PROPS][PROPSSTATE];
	}PropSpriteData;

	typedef struct PropManager
	{
		PropSpriteData* spriteData;
		Vector2D* spawnLoc;
		PropPtr* PropArr;
		int count;
	
	}PropManager;
//------------------------------------------------------------------------------
// Public Variables:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------

	void PropsManagerLoad(PropManager* propManager, MapPtr map);
	void PropManagerInit(PropManager* propManager);
	void PropsManagerDraw(PropManager* propManager, MapManager* map, CameraPtr camera);
	void PropManagerUpdate(MapManager* map, PropManager* propManager, float dt);
	void PropManagerShutdown(PropManager* propManager);
	void PropManagerUnload(PropManager* propManager);
	void PropManagerCollision(PropManager* propManager, MapPtr map);
//------------------------------------------------------------------------------

#ifdef __cplusplus
}                       /* End of extern "C" { */
#endif

