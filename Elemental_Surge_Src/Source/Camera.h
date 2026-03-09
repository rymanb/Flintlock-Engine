//------------------------------------------------------------------------------
//
// Filename: Camera.h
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
//------------------------------------------------------------------------------

#ifdef __cplusplus
extern "C" {
	/* Assume C declarations for C++ */
#endif

//------------------------------------------------------------------------------
// Forward References:
//------------------------------------------------------------------------------
	typedef struct Camera* CameraPtr;
	typedef struct Transform* TransformPtr;
	typedef struct Map* MapPtr;
	typedef struct Player Player;
	typedef struct Sprite* SpritePtr;
	typedef enum AEGfxBlendMode AEGfxBlendMode;
	typedef struct Boss Boss;
//------------------------------------------------------------------------------
// Public Constants:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Structures:
//------------------------------------------------------------------------------
	typedef struct Camera
	{
		TransformPtr current;
		TransformPtr init;
		Vector2D boundaries;
		float speed;

		TransformPtr transform;

		Vector2D offset;
	}Camera;
//------------------------------------------------------------------------------
// Public Variables:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------
	void CameraCreate(CameraPtr camera, Vector2D location, Vector2D zoom, float rotation);
	void CameraInit(CameraPtr camera);
	void CameraInitFollow(CameraPtr camera, MapPtr map, float cameraSpeed);
	void CameraFree(CameraPtr camera);
	void CameraTransform(CameraPtr camera, TransformPtr input, TransformPtr output);
	void CameraIncrementRotation(CameraPtr camera, float rotation);
	void CameraIncrementZoom(CameraPtr camera, float x, float y);
	void CameraIncrementLocation(CameraPtr camera, float x, float y);
	void CameraSetLocation(CameraPtr camera, float x, float y);
	void CameraSetZoom(CameraPtr camera, float x, float y);
	void CameraSetRotation(CameraPtr camera, float rotation);
	void CameraFollowPlayer(CameraPtr camera, MapPtr map, Player* player);
	void CameraBossLevel(CameraPtr camera, MapPtr map, Player* player, Boss* boss);
	void CameraSpriteDraw(CameraPtr camera, SpritePtr sprite, TransformPtr transformIn);
	void CameraSpriteDrawAdvanced(CameraPtr camera, SpritePtr sprite, TransformPtr transformIn, float tintR, float tintG, float tintB, float tintA, AEGfxBlendMode blendmode);
	Vector2D CameraGetLocation(CameraPtr camera);

//------------------------------------------------------------------------------

#ifdef __cplusplus
}                       /* End of extern "C" { */
#endif

