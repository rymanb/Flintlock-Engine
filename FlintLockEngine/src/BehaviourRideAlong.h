#pragma once
//------------------------------------------------------------------------------
//
// File Name:	BehaviourRideAlong.h
// Author(s):	Riley Durbin
// Class: GAM 250
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#include "stdafx.h"
#include "Core.h"
#include "Behaviour.h"


class BehaviourRideAlong : public Behaviour
{
public:

	BehaviourRideAlong(EntityID id);

	~BehaviourRideAlong();

	BehaviourRideAlong(const BehaviourRideAlong& other);

	BehaviourRideAlong& operator=(const BehaviourRideAlong& other);

	void Read(rapidjson::Value& stream);

	void Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer);

	ComponentPtr Clone() const;

	void Init() override;

	void onInit() override;

	void onUpdate(float dt) override;

	void onExit() override;

	void Shutdown() override;

	bool operator==(BehaviourRideAlong const& other) const;


	// Getters and setters
	void SetDriver(EntityID driverID); // When given and Id


	// Events
	void OnHurtBoxCollide(ColliderPtr obj2);
	void OnEnvironmentCollide(ColliderPtr obj2);
	void OnCollide(ColliderPtr obj2);

	static std::string_view TypeName() { return "BehaviourRideAlong"; }

private:
	std::string_view Name() const override { return TypeName(); }

	EntityID mDriverID; // Id of entity to follow
	float mCurrLifeTimer; // Timer for counting lifetime
	float mLifeTime; // Time that the entity exists
	bool mIsPersistent; // If the entity follows the life timer

	std::string mOriginalDriverName;
};

