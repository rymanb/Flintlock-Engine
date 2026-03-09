//------------------------------------------------------------------------------
//
// File Name:	BehaviourBackgroundAudio.h
// Author(s):	Riley Durbin 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#pragma once
#include "stdafx.h"
#include "Core.h"
#include "Behaviour.h"
#include "FLSound.h"                            // Universal GOID

// Public constants
enum class TestStates
{
	Normal = 0,
	Spooky = 1,
	Bright = 2
};


class BehaviourBackgroundAudio : public Behaviour
{
public:
	BehaviourBackgroundAudio(EntityID id);
	~BehaviourBackgroundAudio();
	BehaviourBackgroundAudio& operator=(const BehaviourBackgroundAudio& other);

	bool operator==(const BehaviourBackgroundAudio& other) const;

	static std::string_view TypeName() { return "BehaviourBackgroundAudio"; }

	void Read(rapidjson::Value& stream);

	void Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer);

	void Init() override;

	void onInit() override;

	void onUpdate(float dt) override;

	void onExit() override;

	void Shutdown() override;

	// Audio functions
	void PlayTestTrack_W_States();
	void TestState(TestStates name);
	void StopAllSound();
	void UpdateVolumeRTPC();
	void StopAudioEvent(int placeholder);

	void AmbientToBattleBGM(int placeholder);
	void BattleToAmbientBGM(int placeholder);

private:
	std::string_view Name() const override { return TypeName(); }

	std::string mAmbientBGM;
	std::string mAmbientToBattleEvent;
	std::string mBattleToAmbientEvent;
	std::string mBattleTrackState;
	//std::string mStopBattleBGM;

	float mVolume;
};