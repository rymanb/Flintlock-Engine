#pragma once
#include "stdafx.h"
#include "Core.h"
#include "Behaviour.h"
#include "SoundEngine/Common/FLSound.h"                            // Universal GOID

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

	void onInit() override;

	void onUpdate(float dt) override;

	void onExit() override;

	// Audio functions
	void PlayTestTrack_W_States();
	void TestState(TestStates name);
	void StopAllSound();
	void UpdateVolumeRTPC();

private:
	float mVolume;
};