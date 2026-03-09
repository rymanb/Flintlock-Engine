//------------------------------------------------------------------------------
//
// Filename: Health.h
// Authors : Ruby Knickerbocker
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

	typedef int Health;
	typedef struct Camera* CameraPtr;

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
void HealthLoad();

// Update the ...
// Params:
//	 dt = Change in time (in seconds) since the last game loop.
void HealthUpdate(float dt);

// Shutdown the ...
void HealthShutdown();

void setLives(Health* LivesP, int num);
void drawHearts(Health livesP, Health maxLivesP, CameraPtr cam);
void decreaseLives(Health livesP);
void decreaseLivesByAmount(Health livesP, int amount);
void increaseLives(Health livesP, Health maxLivesP);
void HealthInit();
void HealthUnload();

//------------------------------------------------------------------------------

#ifdef __cplusplus
}                       /* End of extern "C" { */
#endif

