//------------------------------------------------------------------------------
//
// Filename: Camera.c
// Authors : Cyrus Bozorgzad
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "Camera.h"
#include "Map.h"
#include "System.h"
#include "Transform.h"
#include "GameObject.h"
#include "Player.h"
#include "Map.h"
#include "Collision.h"
#include "Sprite.h"
#include "AEEngine.h"
#include "LevelOverseer.h"
#include "Boss.h"
#include "Physics.h"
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

//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------

void CameraCreate(CameraPtr camera, Vector2D location, Vector2D zoom, float rotation)
{
	if (camera)
	{
		camera->current = TransformCreate();
		camera->init = TransformCreate();
		camera->transform = TransformCreate();
		if (camera->init)
		{
			TransformSetTranslation(camera->init, &location);
			TransformSetScale(camera->init, &zoom);
			TransformSetRotation(camera->init, rotation);
		}
	}
}

void CameraInit(CameraPtr camera)
{
	if (camera)
	{
		TransformSetTranslation(camera->current, TransformGetTranslation(camera->init));
		TransformSetScale(camera->current, TransformGetScale(camera->init));
		TransformSetRotation(camera->current, TransformGetRotation(camera->init));
	}
}

void CameraInitFollow(CameraPtr camera, MapPtr map, float cameraSpeed)
{
	if (camera)
	{
		if (!strcmp(MapGetName(map), "Intro2"))
		{
			camera->offset.y = -220;
		}
		else if(!strcmp(MapGetName(map), "BossLevel"))
		{

		}
		else 
		{
			camera->offset.y = 0;
		}
		TransformSetTranslation(camera->current, TransformGetTranslation(camera->init));
		TransformSetScale(camera->current, TransformGetScale(camera->init));
		TransformSetRotation(camera->current, TransformGetRotation(camera->init));

		/*Vector2D dimensions = MapGetDimensionsPixels(map);*/
		UNREFERENCED_PARAMETER(map);
		Vector2DSet(&camera->boundaries, 100, 50);

		camera->speed = cameraSpeed;
	}
}

void CameraFree(CameraPtr camera)
{
	if (camera)
	{
		if ((camera)->current)
		{
			TransformFree(&(camera)->current);
		}
		if ((camera)->init)
		{
			TransformFree(&(camera)->init);
		}
		if ((camera)->transform)
		{
			TransformFree(&(camera)->transform);
		}
	}
}

void CameraTransform(CameraPtr camera, TransformPtr input, TransformPtr output)
{
	if (camera && input && output)
	{
		Vector2D translationIn = *TransformGetTranslation(input);
		Vector2D translationOut = *TransformGetTranslation(camera->current);
		Vector2DNeg(&translationOut, &translationOut);
		Vector2DAdd(&translationOut, &translationIn, &translationOut);

		Vector2DAdd(&translationOut, &translationOut, &camera->offset);

		Vector2D scaleIn = *TransformGetScale(input);
		Vector2D scaleOut = *TransformGetScale(camera->current);
		Vector2DAdd(&scaleOut, &scaleIn, &scaleOut);

		float rotationIn = TransformGetRotation(input);
		float rotationOut = TransformGetRotation(camera->current);
		rotationOut += rotationIn;

		TransformSetTranslation(output, &translationOut);
		TransformSetScale(output, &scaleOut);
		TransformSetRotation(output, rotationOut);
	}
}


void CameraSetLocation(CameraPtr camera, float x, float y)
{
	if (camera)
	{
		Vector2D newTranslation;
		Vector2DSet(&newTranslation, x, y);
		TransformSetTranslation(camera->current, &newTranslation);
	}
}

Vector2D CameraGetLocation(CameraPtr camera)
{
	if (camera)
	{
		return *TransformGetTranslation(camera->current);
	}
	Vector2D zero = { 0,0 };
	return zero;
}

void CameraSetZoom(CameraPtr camera, float x, float y)
{
	if (camera)
	{
		Vector2D newScale;
		Vector2DSet(&newScale, x, y);
		TransformSetScale(camera->current, &newScale);
	}
}

void CameraSetRotation(CameraPtr camera, float rotation)
{
	if (camera)
	{
		TransformSetRotation(camera->current, rotation);
	}
}

void CameraIncrementLocation(CameraPtr camera, float x, float y)
{
	if (camera)
	{
		Vector2D newTranslation;
		Vector2DSet(&newTranslation, x, y);
		Vector2DAdd(&newTranslation, TransformGetTranslation(camera->current), &newTranslation);
		TransformSetTranslation(camera->current, &newTranslation);
	}
}

void CameraIncrementZoom(CameraPtr camera, float x, float y)
{
	if (camera)
	{
		Vector2D newScale;
		Vector2DSet(&newScale, x, y);
		Vector2DAdd(&newScale, TransformGetScale(camera->current), &newScale);
		TransformSetScale(camera->current, &newScale);
	}
}

void CameraIncrementRotation(CameraPtr camera, float rotation)
{
	if (camera)
	{
		TransformSetRotation(camera->current, TransformGetRotation(camera->current) + rotation);
	}
}

void CameraSetTransform(CameraPtr camera, TransformPtr transform)
{
	if (camera && transform)
	{
		TransformSetTranslation(camera->current, TransformGetTranslation(transform));
		TransformSetScale(camera->current, TransformGetScale(transform));
		TransformSetRotation(camera->current, TransformGetRotation(transform));
	}	
}

void CameraFollowPlayer(CameraPtr camera, MapPtr map, Player* player)
{
	if (camera && camera->current && map && player)
	{
		TransformPtr cameraBoundaries = camera->transform;
		Vector2D translation = *TransformGetTranslation(camera->current);

		Vector2D scale; 
		Vector2DSet(&scale, camera->boundaries.x, camera->boundaries.y);
		TransformSetTranslation(cameraBoundaries, &translation);
		TransformSetScale(cameraBoundaries, &scale);

		
		TransformPtr playerTransform = GameObjectGetTransform(player->playerObject);
		Vector2D playerTranslation = *TransformGetTranslation(playerTransform);

		float speed = (AEClamp(Vector2DDistance(&translation, &playerTranslation), 0, 800) / 800) * .8f;
		Vector2DLerp(&translation, &translation, &playerTranslation, speed);
		TransformSetTranslation(camera->current, &translation);

		translation = *TransformGetTranslation(camera->current);
		PhysicsPtr physics = GameObjectGetPhysics(player->playerObject);
		Vector2D playerVelocity = *PhysicsGetVelocity(physics);
		Vector2DScale(&playerVelocity, &playerVelocity, .3f);
		playerVelocity.y *= .5f;

		Vector2DAdd(&playerVelocity, &playerVelocity, &translation);
		Vector2DLerp(&translation, &translation, &playerVelocity, .04f);
		TransformSetTranslation(camera->current, &translation);
	}
}

void CameraBossLevel(CameraPtr camera, MapPtr map, Player* player, Boss* boss)
{
	if (camera && camera->current && map && player)
	{
		TransformPtr playerTransform = GameObjectGetTransform(player->playerObject);
		Vector2D playerTranslation = *TransformGetTranslation(playerTransform);

		TransformPtr bossTransform = GameObjectGetTransform(boss->Object);
		Vector2D bossTranslation = *TransformGetTranslation(bossTransform);

		Vector2D cameraTranslation = CameraGetLocation(camera);

		Vector2D lerpTo = { (.5f) * (playerTranslation.x + bossTranslation.x) , (.5f) * (playerTranslation.y + bossTranslation.y) };

		Vector2DLerp(&cameraTranslation, &cameraTranslation, &lerpTo, .95f);
		TransformSetTranslation(camera->current, &cameraTranslation);

		float winScale = getWindowScale();
		Vector2D winDims = getWindowDimensions();
		Vector2DScale(&winDims, &winDims, winScale);
		winDims.x *= winDims.x;
		winDims.y *= winDims.y;

		//float cameraToBossDist = Vector2DSquareDistance(&cameraTranslation, &bossTranslation);
		//float cameraToPlayerDist = Vector2DSquareDistance(&cameraTranslation, &playerTranslation);

		float squaredDist = Vector2DDistance(&bossTranslation, &playerTranslation);


		winScale /= (squaredDist * .002f) * .65f;
		winScale = AEClamp(winScale, .8f, 1.2f);
		SystemSetWindowScale(winScale, winScale);
	}
}


void CameraSpriteDrawAdvanced(CameraPtr camera, SpritePtr sprite, TransformPtr transformIn, float tintR, float tintG, float tintB, float tintA, AEGfxBlendMode blendmode)
{
	if (camera && sprite && transformIn)
	{
		CameraTransform(camera, transformIn, camera->transform);
		SpriteDrawAdvanced(sprite, camera->transform, tintR, tintG, tintB, tintA, blendmode);
	}
}

void CameraSpriteDraw(CameraPtr camera, SpritePtr sprite, TransformPtr transformIn)
{
	CameraSpriteDrawAdvanced(camera, sprite, transformIn, 1.0f, 1.0f, 1.0f, 1.0f, AE_GFX_BM_BLEND);
}



//------------------------------------------------------------------------------
// Private Functions:
//------------------------------------------------------------------------------

