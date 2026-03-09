//------------------------------------------------------------------------------
//
// Filename: LightingManager.h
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
	typedef struct LightingManager* LightingManagerPtr;
//------------------------------------------------------------------------------
// Public Constants:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Structures:
//------------------------------------------------------------------------------
	enum LOCATIONTYPES{ PLAYERLT, ENEMYLT, FIREBALLLT, ENEMYPROJLT};
//------------------------------------------------------------------------------
// Public Variables:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------

	Vector2D LightingManagerGetLocation(LightingManagerPtr lightingManager, int id);
	int LightingManagerGetCount(LightingManagerPtr lightingManager);
	void LightingManagerClearList(LightingManagerPtr lightingManager);
	int LightingManagerGetElement(LightingManagerPtr lightingManager, int id);
	float LightingManagerGetViewDistance(LightingManagerPtr lightingManager, int id);
	float LightingManagerGetLightingDistance(LightingManagerPtr lightingManager, int id);

	void LightingManagerAddEntry(LightingManagerPtr lightingManager, Vector2D location, int element,
		float viewDistance, float luminosity, float lightingDistance, float brightness, float brightnessSeverity,
		float brightnessFrequency, float breath, float breathRate);

	void LightingManagerFreeAll(LightingManagerPtr* lightingManager);
	LightingManagerPtr LightingManagerCreate(int max);
	void LightingManagerUpdate(LightingManagerPtr lt, float dt);
	float LightingManagerGetBrightnessValue(LightingManagerPtr lightingManager, int id);
	float LightingManagerGetBrightnessDefault(LightingManagerPtr lightingManager, int id);
	float LightingManagerGetLuminosity(LightingManagerPtr lightingManager, int id);

	void LightingManagerAddFireEntry(LightingManagerPtr lightingManager, Vector2D location, float viewDistance, float luminosity, float lightingDistance, float brightness);
	void LightingManagerAddLightningEntry(LightingManagerPtr lightingManager, Vector2D location, float viewDistance, float luminosity, float lightingDistance, float brightness);
	void LightingManagerAddEarthEntry(LightingManagerPtr lightingManager, Vector2D location, float viewDistance, float luminosity, float lightingDistance, float brightness);
	void LightingManagerAddSoulFireEntry(LightingManagerPtr lightingManager, Vector2D location, float viewDistance, float luminosity, float lightingDistance, float brightness);
	void LightingManagerAddWispEntry(LightingManagerPtr lightingManager, Vector2D location, float viewDistance, float luminosity, float lightingDistance, float brightness);
//------------------------------------------------------------------------------

#ifdef __cplusplus
}                       /* End of extern "C" { */
#endif

