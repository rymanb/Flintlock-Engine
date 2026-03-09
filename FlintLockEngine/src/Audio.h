#pragma once
//------------------------------------------------------------------------------
//
// File Name:	Audio.h
// Author(s):	Riley Durbin
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

//******************************************************************************//
// Includes																        //
//******************************************************************************//
#include "stdafx.h"
#include "Core.h"
#include "Module.h"
#include "Component.h"
#include <../Win32/AkFilePackageLowLevelIOBlocking.h>  // GameObjectID
#include "FLSound.h"
#include "FLEvent.h"
#include "JsonHelper.h"


//******************************************************************************//
// Definitions  														        //
//******************************************************************************//



//******************************************************************************//
// Public constants														        //
//******************************************************************************//

//******************************************************************************//
// Public structures													        //
//******************************************************************************//

class FL_API Audio : public Component
{
public:
	Audio(EntityID parent);
	Audio(const Audio& other);
	~Audio();

	Audio Clone() const;

	Audio& operator=(const Audio& other);

	void Read(rapidjson::Value& component);

	void Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer);

	void Init() override;

	void Update(float dt);

	void Shutdown() override;

	static std::string_view TypeName() { return "Audio"; }



	bool operator==(Audio const& other) const;


	// Getters and setters
	const AkGameObjectID GO_ID() { return GOID; }

	const std::string_view GetGOName() { return GOName; }
	void SetGOName(std::string_view name);

	const std::string_view GetAnimEventName() { return mAnimEventName; }
	void SetAnimEventName(std::string_view name) { mAnimEventName = name; }

	const std::string GetPlayFrames();
	void SetPlayFrames(std::string_view framesList);

	// Event functions
	void PlayEvent(const char* eventName, AkGameObjectID GOID = FLSound::UniversalGOID());

#pragma region Entity Functions
	EntityID ID() { return Component::ID(); };

	IComponentManagerPtr Manager() { return Component::Manager(); }
#pragma endregion

private:
	std::string_view Name() const override { return TypeName(); }

	AkGameObjectID GOID;

	std::string GOName;

	std::vector<unsigned int> mPlayFrames;

	std::string mAnimEventName;

	bool isPaused; // temp variable to test pausing

	//Debug
	AkPlayingID mPausedEvent; // For checking if game object is paused


#pragma region Helpers
	float PixelsToAKPos_X(float x, int scrnWidth);
	float PixelsToAKPos_Y(float y, int scrnHeight);
	bool IndexIsPlayFrame(const unsigned int frameIndex, std::vector<unsigned int>playFrames);
	void PlayAnimationAudio();
#pragma endregion

};