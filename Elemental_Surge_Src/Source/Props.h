//------------------------------------------------------------------------------
//
// Filename: Props.h
// Authors : Cyrus Bozorgzad
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

#pragma once

//------------------------------------------------------------------------------
// Include Files:
//------------------------------------------------------------------------------
#include "PropManager.h"
#include "Enemy.h"
#include "elements.h"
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
	typedef struct AEGfxTexture AEGfxTexture;
	typedef struct AEGfxTexture* AEGfxTexturePtr;
	typedef struct Camera* CameraPtr;
	typedef enum RuneState RuneState;
	typedef struct MapManager MapManager;
//------------------------------------------------------------------------------
// Public Constants:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Structures:
//------------------------------------------------------------------------------

	typedef struct Prop
	{
		GameObjectPtr object;
		propsList type;
		int state;
		float useTimer;
		bool inanimate;
	}Prop;
	//------------
//------------------------------------------------------------------------------
// Public Variables:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------
	void PropLoad(Prop* prop, int type, PropSpriteData* spriteData);
	void PropUpdate(PropSpriteData* spriteData, Prop* prop, MapManager* map, float dt);
	void PropInit(PropSpriteData* spriteData, Prop* prop, const char* name);

void setPropState(PropSpriteData* spriteData, Prop* prop, int newstate);

bool PropIsDoor(int type);
bool PropIsRune(int type);
bool PropIsLightSource(int type);

//------------------------------------------------------------------------------

#ifdef __cplusplus
}                       /* End of extern "C" { */
#endif

