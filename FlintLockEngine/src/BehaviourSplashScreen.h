//------------------------------------------------------------------------------
//
// File Name:	BehaviourSplashScreen.h
// Author(s):	Riley Durbin 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

//******************************************************************************//
// Includes																        //
//******************************************************************************//
#pragma once
#include "stdafx.h"
#include "Core.h"
#include "Behaviour.h"



class BehaviourSplashScreen : public Behaviour
{
public:

	BehaviourSplashScreen(EntityID id);

	~BehaviourSplashScreen();

	BehaviourSplashScreen(const BehaviourSplashScreen& other);

	BehaviourSplashScreen Clone() const;

	void Read(rapidjson::Value& component);

	bool operator==(BehaviourSplashScreen const& other) const;

	void onInit() override;

	void onUpdate(float dt) override;

	void TriggerNextLayer();

	void onExit() override;

	void Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer);

	static std::string_view TypeName() { return "BehaviourSplashScreen"; }

private:
	std::string_view Name() const override { return TypeName(); }

	float mTotalScreenTime;
	float mScreenTimer;
	std::string mParentScene;
	std::string mNextScene;
	std::string mNextScenePKG;
	bool mIsSkippable;
	float mSkippablePastPercent;
	bool mSwitchScene;

};

