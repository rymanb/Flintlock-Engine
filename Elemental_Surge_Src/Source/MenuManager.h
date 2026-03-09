//------------------------------------------------------------------------------
//
// Filename: MenuManager.h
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
	typedef struct AEGfxTexture AEGfxTexture;
	typedef struct AEGfxTexture* AEGfxTexturePtr;
//------------------------------------------------------------------------------

typedef  enum menuState { DEFAULTPANE, PAUSEPANE, OPTIONPANE, CONTROLSPANE, PLAYPANE, MENUPANE,QUITPANE, DEATHPANE, CREDITSPANE, PANE }Menu;

Menu menu;


//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------


void MenuManagerLoad();

// Initialize the ...
void MenuManagerInit();

// Update the ...
// Params:
//	 dt = Change in time (in seconds) since the last game loop.
void MenuManagerUpdate(float dt);

// Shutdown the ...
void MenuManagerShutdown();

void MenuManagerUnload();

void PauseMenu(float dt);

void DeathMenu(float dt);

void victoryMenu(float dt);
//------------------------------------------------------------------------------

#ifdef __cplusplus
}                       /* End of extern "C" { */
#endif

