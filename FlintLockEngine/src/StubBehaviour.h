#pragma once
//------------------------------------------------------------------------------
//
// File Name:	StubBehaviour.h
// Author(s):	Ryman Barnett 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#include "stdafx.h"
#include "Core.h"
#include "Behaviour.h"


//REMEMBER TO ADD BEHAVIOUR TYPE TO BEHAVIOUR.H's ENUM

class BehaviourStub : public Behaviour
{
public:

	BehaviourStub(EntityID id);

	~BehaviourStub();

	BehaviourStub(const BehaviourStub& other);

	BehaviourStub& operator=(const BehaviourStub& other);

	void Read(rapidjson::Value& stream);

	void Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer);

	ComponentPtr Clone() const;

	void Init() override;

	void onInit() override;

	void onUpdate(float dt) override;

	void onExit() override;

	void Shutdown() override;

	auto operator==(BehaviourStub const& other) const
	{
		return false;
	}


	// Events
	void OnHurtBoxCollide(ColliderPtr obj2);
	void OnEnvironmentCollide(ColliderPtr obj2);
	void OnCollide(ColliderPtr obj2);

	static std::string_view TypeName() { return "BehaviourStub"; }

private:
	std::string_view Name() const override { return TypeName(); }
};

