//------------------------------------------------------------------------------
//
// Filename: System.h
// Authors : Cyrus Bozorgzad
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

#pragma once

//------------------------------------------------------------------------------
// Include Files:
//------------------------------------------------------------------------------

#include <Windows.h>

//------------------------------------------------------------------------------

#ifdef __cplusplus
extern "C" {
	/* Assume C declarations for C++ */
#endif

//------------------------------------------------------------------------------
// Public Consts:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Structures:
//------------------------------------------------------------------------------
	typedef struct Vector2D Vector2D;
	typedef struct Transform* TransformPtr;
//------------------------------------------------------------------------------
// Public Variables:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------

// Store the Windows settings passed in WinMain.
void SystemStoreWindowSettings(HINSTANCE instanceH, int show);

// Initialize the System (Windows, Event Handlers).
void SystemInit();

// Update the System (Windows, Event Handlers).
// Params:
//	 dt = Change in time (in seconds) since the last game loop.
void SystemUpdate(float dt);

// Complete the draw process for the current game loop.
void SystemDraw();

// Shutdown the System (Windows, Event Handlers).
void SystemShutdown();

Vector2D getWindowDimensions(void);

float getWindowScale(void);

void SystemToggleFullscreen();
bool SystemIsFullscreen();
void SystemSetWindowScale(float x, float y);
Vector2D SystemGetWindowScale();
TransformPtr SystemGetWindowScalingTransform();
/*----------------------------------------------------------------------------*/

#ifdef __cplusplus
}                       /* End of extern "C" { */
#endif

