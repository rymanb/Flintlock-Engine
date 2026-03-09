//------------------------------------------------------------------------------
//
// Filename: TextManager.h
// Authors : Ruby Knickerbocker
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

typedef struct GameObject* GameObjectPtr;
typedef struct Camera* CameraPtr;
typedef struct text* textPtr;
typedef struct AEGfxVertexList AEGfxVertexList;
typedef struct AEGfxTexture AEGfxTexture;
typedef struct AEGfxTexture* AEGfxTexturePtr;
typedef struct SpriteSource* SpriteSourcePtr;


//------------------------------------------------------------------------------
// Public Constants:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Structures:
//------------------------------------------------------------------------------

enum
{
	BLACK,
	WHITE,
};
typedef struct textManager {

	GameObjectPtr object;

	AEGfxVertexList* vertex;

	AEGfxTexture* texture;

	SpriteSourcePtr source;

	char content[256];

} textManager;
//------------------------------------------------------------------------------
// Public Variables:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------


void TextManagerLoad(textManager* text, int color);
// Initialize the ...
void TextManagerInit(textManager* text, const char*);

// Update the ...
// Params:
//	 dt = Change in time (in seconds) since the last game loop.
void TextManagerUpdate(textManager* text, float dt);

void TextManagerDraw(textManager* text, CameraPtr cam);

void TextManagerDrawWithoutScaling(textManager* text);

void TextManagerSetTranslation(textManager* text, float x, float y);

void TextManagerSetTranslationToParent(textManager* text, GameObjectPtr parent);

void TextManagerSetTranslationToParentAdvanced(textManager* text, GameObjectPtr parent, float yOffset);


void TextManagerSetParent(textManager* text, GameObjectPtr obj);
void TextManagerSetTranslationToLerpParent(textManager* text, GameObjectPtr parent, Vector2D offset, float lerpFactor);

void TextManagerUpdateText(textManager* text, const char* newText);

// Shutdown the ...
void TextManagerShutdown(textManager* text);

void TextManagerUnload(textManager* text);
//------------------------------------------------------------------------------

#ifdef __cplusplus
}                       /* End of extern "C" { */
#endif

