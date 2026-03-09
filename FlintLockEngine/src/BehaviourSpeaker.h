#pragma once
#include "stdafx.h"
#include "Core.h"
//------------------------------------------------------------------------------
//
// File Name:	BehaviourSpeaker.h
// Author(s):	Riley Durbin 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

//******************************************************************************//
// Includes																        //
//******************************************************************************//
#include "Behaviour.h"
#include "FLSound.h"                            // Universal GOID



class FL_API BehaviourSpeaker : public Behaviour
{
public:
	BehaviourSpeaker(EntityID id);
	~BehaviourSpeaker();

	void onInit() override;

	void onUpdate(float dt) override;

	void onExit() override;

	static std::string_view TypeName() { return "BehaviourSpeaker"; }

	// Audio functions
	void UpdateVolumeRTPC();

	// Test stuff
	//void TestEvent(const char* string)

private:
	std::string_view Name() const override { return TypeName(); }
	float mVolume;
};
