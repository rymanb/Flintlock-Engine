#pragma once
//------------------------------------------------------------------------------
//
// File Name:	BehaviourScreenShake.h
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

class BehaviourScreenShake : public Behaviour
{
public:

	BehaviourScreenShake(EntityID id);

	~BehaviourScreenShake();

	BehaviourScreenShake(const BehaviourScreenShake& other);

	BehaviourScreenShake& operator=(const BehaviourScreenShake& other);

	void Read(rapidjson::Value& stream);

	void Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer);

	ComponentPtr Clone() const;

	void Init() override;

	void onInit() override;

	void onUpdate(float dt) override;

	void onExit() override;

	void Shutdown() override;

	void SetDuration(float duration);

	auto operator==(BehaviourScreenShake const& other) const
	{
		return false;
	}


	// Events
	void OnHurtBoxCollide(ColliderPtr obj2);
	void OnEnvironmentCollide(ColliderPtr obj2);
	void OnCollide(ColliderPtr obj2);

	static std::string_view TypeName() { return "BehaviourScreenShake"; }

private:
	std::string_view Name() const override { return TypeName(); }



	float mDuration;
	glm::vec2 mStartPostion;
	float mElapsedTime;
	int mMagnitude;

	bool mShake = false;
	bool mIsPersistent; // If the entity follows the life timer


	float ShakeStrength(float x);
};

