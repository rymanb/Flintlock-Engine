//------------------------------------------------------------------------------
//
// Filename: GameStateSplashscreen.h
// Authors : Alireza Mozaffari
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

// Load the resources associated with the Splashscreen game state.
void GameStateSplashscreenLoad();

// Initialize the memory associated with the Splashscreen game state.
void GameStateSplashscreenInit();

// Update the Splashscreen game state.
// Params:
//	 dt = Change in time (in seconds) since the last game loop.
void GameStateSplashscreenUpdate(float dt);

// Shutdown any memory associated with the Splashscreen game state.
void GameStateSplashscreenShutdown();

// Unload the resources associated with the Splashscreen game state.
void GameStateSplashscreenUnload();

/*----------------------------------------------------------------------------*/

#ifdef __cplusplus
}                       /* End of extern "C" { */
#endif

