#pragma once
//------------------------------------------------------------------------------
//
// File Name:	BehaviourAudioTrigger.h
// Author(s):	Riley Durbin
// Class: GAM 250
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#include "stdafx.h"
#include "Core.h"
#include "Behaviour.h"


//REMEMBER TO ADD BEHAVIOUR TYPE TO BEHAVIOUR.H's ENUM

class BehaviourAudioTrigger : public Behaviour
{
public:

	BehaviourAudioTrigger(EntityID id);

	~BehaviourAudioTrigger();

	BehaviourAudioTrigger(const BehaviourAudioTrigger& other);

	BehaviourAudioTrigger& operator=(const BehaviourAudioTrigger& other);

	void Read(rapidjson::Value& stream);

	void Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer);

	ComponentPtr Clone() const;

	void Init() override;

	void onInit() override;

	void onUpdate(float dt) override;

	void onExit() override;

	void Shutdown() override;

	bool operator==(BehaviourAudioTrigger const& other) const;


	// Events
	void OnHurtBoxCollide(ColliderPtr obj2);
	void OnEnvironmentCollide(ColliderPtr obj2);
	void OnCollide(ColliderPtr obj2);

	static std::string_view TypeName() { return "BehaviourAudioTrigger"; }

private:
	std::string_view Name() const override { return TypeName(); }

	std::string mEntityToEffectName;
	std::string mStateGroupName;
	std::string mSwitchToStateName;
	std::string mEventName;

	std::string mTriggerType;
	bool mTriggered;
};

