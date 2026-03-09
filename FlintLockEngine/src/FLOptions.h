//------------------------------------------------------------------------------
//
// File Name:	FLOptions.h
// Author(s):	Ryman Barnett 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#include "Core.h"
#include "Module.h"


// Stub Class
class FL_API FLOptions : public Module
{
public:
	void Init();
	void Update();
	void Shutdown();

	static std::string_view Name() { return "FLOptions"; }

	bool compileLibOnStartup = true;
	float saveTime = 60;
	bool autoSave = false;
	bool grid = true;
	bool screenShake = true;

	// game settings for volume (just change these variables, and they will be sent to wwise in the FLOptions update)
	float volumeAmbience = 100;
	float volumeSFX = 100;
	float volumeMusic = 100;

	float lastVolumeAmbience = -1;
	float lastVolumeSFX = -1;
	float lastVolumeMusic = -1;
	bool settingsInitted = false;
};