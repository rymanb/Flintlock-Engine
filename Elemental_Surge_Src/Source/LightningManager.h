//------------------------------------------------------------------------------
//
// Filename: LightningManager.h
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
	typedef struct GameObject* GameObjectPtr;
	typedef struct SpriteSource* SpriteSourcePtr;
	typedef struct Vector2D Vector2D;
	typedef struct AEGfxVertexList AEGfxVertexList;
	typedef struct SpriteSource* SpriteSourcePtr;
	typedef struct Camera* CameraPtr;
	typedef struct MapManager MapManager;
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

// Initialize the ...
void LightningCreate();
void LightningInit();
void LightningSpawn();
void LightningDraw(MapManager* map, CameraPtr camera);
void LightningUpdate(MapManager* map, float dt);
void lightingKill();
GameObjectPtr GetLightningGameObject();

// Shutdown the ...
void LightningShutdown();
void LightningUnload();


//------------------------------------------------------------------------------

#ifdef __cplusplus
}                       /* End of extern "C" { */
#endif

