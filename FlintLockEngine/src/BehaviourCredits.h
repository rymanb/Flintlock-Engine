#pragma once
//------------------------------------------------------------------------------
//
// File Name:	BehaviourCredits.h
// Author(s):	Anthon Reid 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#include "stdafx.h"
#include "Core.h"
#include "Behaviour.h"


//REMEMBER TO ADD BEHAVIOUR TYPE TO BEHAVIOUR.H's ENUM

class BehaviourCredits : public Behaviour
{
public:

	BehaviourCredits(EntityID id);

	~BehaviourCredits();

	BehaviourCredits(const BehaviourCredits& other);

	BehaviourCredits& operator=(const BehaviourCredits& other);

	void Read(rapidjson::Value& stream);

	void Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer);

	ComponentPtr Clone() const;

	void Init() override;

	void onInit() override;

	void onUpdate(float dt) override;

	void onExit() override;

	void Shutdown() override;

	auto operator==(BehaviourCredits const& other) const
	{
		return false;
	}


	// Events
	void OnHurtBoxCollide(ColliderPtr obj2);
	void OnEnvironmentCollide(ColliderPtr obj2);
	void OnCollide(ColliderPtr obj2);

	static std::string_view TypeName() { return "BehaviourCredits"; }

private:
	std::string_view Name() const override { return TypeName(); }

};

