//------------------------------------------------------------------------------
//
// Filename: Cursor.h
// Authors : Anthon Reid
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

#pragma once

//------------------------------------------------------------------------------
// Include Files:
//------------------------------------------------------------------------------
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
	typedef enum CollisionType CollisionType;
	typedef enum Direction Direction;
	typedef enum State State;
	typedef enum VerticalDisplacement VerticalDisplacement;
	typedef enum HorizontalDisplacement HorizontalDisplacement;
	typedef enum AttackingStance AttackingStance;
	typedef enum AnimationType AnimationType;
	typedef struct AEGfxVertexList AEGfxVertexList;
	typedef struct AEGfxTexture AEGfxTexture;
	typedef struct AEGfxTexture* AEGfxTexturePtr;
	typedef struct Camera* CameraPtr;
	typedef struct Wisp Wisp;
	typedef struct LightingManager* LightingManagerPtr;
//------------------------------------------------------------------------------
// Public Constants:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Structures:
//------------------------------------------------------------------------------
	typedef struct Cursor
	{
		AEGfxTexture* texture[ELEMENTS];
		SpriteSourcePtr CursorSrc[ELEMENTS];
		GameObjectPtr Cursor;
		AEGfxVertexList* mesh;
		Elements Element;
	}Cursor;
//------------------------------------------------------------------------------
// Public Variables:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------

void CursorLoad(Cursor* cursor);

// Initialize the ...
void CursorInit(Cursor* cursor);

// Update the ...
// Params:
//	 dt = Change in time (in seconds) since the last game loop.
void CursorUpdate(Cursor* cursor, float dt);

void CursorDraw(Cursor* cursor, CameraPtr camera);

// Shutdown the ...
void CursorShutdown(Cursor* cursor);


void CursorUnload(Cursor* cursor);
//------------------------------------------------------------------------------

#ifdef __cplusplus
}                       /* End of extern "C" { */
#endif

