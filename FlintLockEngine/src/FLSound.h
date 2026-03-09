#pragma once
//------------------------------------------------------------------------------
//
// File Name:	FLSound.h
// Author(s):	Riley Durbin 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#include "stdafx.h"

#include "Core.h"

#include "FLSystem.h"

#include "Module.h"

//#include <../AK/SoundEngine/Common/AkSoundEngine.h>                     // Sound engine, type blocking

#include <Wwise/AK/samples/Win32/AkFilePackageLowLevelIOBlocking.h>                   // Sample low-level I/O implementation


enum class TestSwitches
{
	Normal = 0,
	Spooky = 1,
	Bright = 2
};


class FL_API FLSound : public Module
{
public:
	FLSound();

	void Init();
	void Update();
	void Shutdown();
		
	// Event functions
	void PlayTestTrack();
	void StopTestTrack();
	void TurnUpTestTrack();
	void TurnDownTestTrack();
	void PlayTestTrack_W_Switches();
	void TestSwitch(TestSwitches name);

	void SuspendAudio();

	// Post an audio event to wwise
	// Defaults to the universal emitter if no game object specified
	static void PostEvent(std::string eventName, AkGameObjectID GOID = mUniversalGOID);


	// Updates the wwise rtpc with the given name
	// Defaults to the universal emitter if no game object specified
	static void UpdateRTPC(std::string_view variableName, AkRtpcValue value, AkGameObjectID GOID = mUniversalGOID);

	// Getters and setters
	static std::string_view Name() { return "Sound"; }


	static const AkGameObjectID UniversalGOID() { return mUniversalGOID; }
	static const AkGameObjectID UniversalListener() { return mListenerGOID; }

	static const std::string_view UniversalEmitterName() { return mUniversalEmitterName; }
	static const std::string_view UniversalListenerName() { return mUniversalListenerName; }

	AkGameObjectID AddGO(const char* name); // Returns ID of new Game Object
	void RemoveGO(AkGameObjectID removeID); // Unregisters Game object and recycles ID

private:
	// We're using the default Low-Level I/O implementation that's part
	// of the SDK's sample code, with the file package extension
	CAkFilePackageLowLevelIOBlocking mG_lowLevelIO;

	// banks
	AkBankID mInit_bankID;
	AkBankID mMaster_bankID;

	// game objects
	static const AkGameObjectID mUniversalGOID = 1;
	// need at least 1 go that is a listener
	static const AkGameObjectID mListenerGOID = 0;

	// Name used for assigning universal emmiter object to an audio component
	static const std::string mUniversalEmitterName;

	// Name used for assigning universal listener object to an audio component
	static const std::string mUniversalListenerName;

	std::vector<AkGameObjectID> GOID_List;

	void WwiseAudioInit(void);
	void WwiseAudioRead(void);
	void WwiseAudioUpdate(void);
	void WwiseAudioShutdown(void);

};


void WwiseAudioTriggerEvent(std::string chosenEvent);

