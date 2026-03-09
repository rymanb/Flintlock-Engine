#pragma once
//------------------------------------------------------------------------------
//
// File Name:	BehaviourSettingView.h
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

class BehaviourSettingView : public Behaviour
{
public:

	BehaviourSettingView(EntityID id);

	~BehaviourSettingView();

	BehaviourSettingView(const BehaviourSettingView& other);

	BehaviourSettingView& operator=(const BehaviourSettingView& other);

	void Read(rapidjson::Value& stream);

	void Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer);

	ComponentPtr Clone() const;

	void Init() override;

	void onInit() override;

	void onUpdate(float dt) override;

	void onExit() override;

	void Shutdown() override;

	bool operator==(BehaviourSettingView const& other) const;


	// Events
	void OnHurtBoxCollide(ColliderPtr obj2);
	void OnEnvironmentCollide(ColliderPtr obj2);
	void OnCollide(ColliderPtr obj2);

	static std::string_view TypeName() { return "BehaviourSettingView"; }

private:
	std::string_view Name() const override { return TypeName(); }

	std::string mSettingName;
};

