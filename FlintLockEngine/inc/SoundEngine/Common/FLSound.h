#pragma once

#include "stdafx.h"

#include "../../Core.h"

#include "../../FLSystem.h"

#include "../../Module.h"

//#include <../AK/SoundEngine/Common/AkSoundEngine.h>                     // Sound engine, type blocking

#include <../Win32/AkFilePackageLowLevelIOBlocking.h>                   // Sample low-level I/O implementation


enum class TestSwitches
{
	Normal = 0,
	Spooky = 1,
	Bright = 2
};


class FL_API FLSound : public Module
{
public:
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


	// Getters and setters
	static std::string Name() { return "Sound"; }


	static const AkGameObjectID UniversalGOID() { return mUniversalGOID; }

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
	const AkGameObjectID mListenerGOID = 2;

	void WwiseAudioInit(void);
	void WwiseAudioRead(void);
	void WwiseAudioUpdate(void);
	void WwiseAudioShutdown(void);

};


void WwiseAudioTriggerEvent(std::string chosenEvent);

