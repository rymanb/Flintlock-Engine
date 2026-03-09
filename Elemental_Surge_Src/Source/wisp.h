//------------------------------------------------------------------------------
//
// Filename: wisp.h
// Authors : Cyrus Bozorgzad
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

#pragma once

//------------------------------------------------------------------------------
// Include Files:
//--------------------------
#include "Dialogue.h"
#include "TextManager.h"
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
	typedef struct Wisp
	{
		GameObjectPtr parent;

		GameObjectPtr wispObject;

		Vector2D scale;

		AEGfxTexture* Texture;

		AEGfxVertexList* mesh;

		SpriteSourcePtr SpriteSrc;

		textManager text;

		bool review;

		float tutorialTimer[DIALOGUECOUNT];
		float reviewTimer;

	}Wisp;
//------------------------------------------------------------------------------
// Public Variables:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------

	void WispLoad(Wisp* wisp);

	// Initialize the ...
	void WispInit(Wisp* wisp);

	// Update the ...
	// Params:
	//	 dt = Change in time (in seconds) since the last game loop.
	void WispUpdate(Wisp* wisp, LightingManagerPtr lightingManager, float dt);

	void WispDraw(Wisp* wisp, CameraPtr camera);
	

	// Shutdown the ...
	void WispShutdown(Wisp* wisp);

	void WispUnload(Wisp* wisp);

	void WispSetParent(Wisp* wisp, GameObjectPtr parent);

//------------------------------------------------------------------------------

#ifdef __cplusplus
}                       /* End of extern "C" { */
#endif

