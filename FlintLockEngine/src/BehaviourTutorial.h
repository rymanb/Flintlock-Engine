#pragma once
//------------------------------------------------------------------------------
//
// File Name:	BehaviourTutorial.h
// Author(s):	Anthon Ried
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#include "stdafx.h"
#include "Core.h"
#include "Behaviour.h"


//REMEMBER TO ADD BEHAVIOUR TYPE TO BEHAVIOUR.H's ENUM

class BehaviourTutorial : public Behaviour
{
public:

	BehaviourTutorial(EntityID id);

	~BehaviourTutorial();

	BehaviourTutorial(const BehaviourTutorial& other);

	BehaviourTutorial& operator=(const BehaviourTutorial& other);

	void Read(rapidjson::Value& stream);

	void Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer);

	ComponentPtr Clone() const;

	void Init() override;

	void onInit() override;

	void onUpdate(float dt) override;

	void onExit() override;

	void Shutdown() override;

	auto operator==(BehaviourTutorial const& other) const
	{
		return false;
	}


	// Events
	void OnHurtBoxCollide(ColliderPtr obj2);
	void OnEnvironmentCollide(ColliderPtr obj2);
	void OnCollide(ColliderPtr obj2);

	static std::string_view TypeName() { return "BehaviourTutorial"; }

private:
	std::string_view Name() const override { return TypeName(); }

	std::string mKey;

	float mTimer;
};

