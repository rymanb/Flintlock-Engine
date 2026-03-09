#pragma once
//------------------------------------------------------------------------------
//
// File Name:	BEhaviourParallax.cpp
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

class BehaviourParallax : public Behaviour
{
public:

	BehaviourParallax(EntityID id);

	~BehaviourParallax();

	BehaviourParallax(const BehaviourParallax& other);

	BehaviourParallax& operator=(const BehaviourParallax& other);

	void Read(rapidjson::Value& stream);

	void Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer);

	ComponentPtr Clone() const;

	void Init() override;

	void onInit() override;

	void onUpdate(float dt) override;

	void onExit() override;

	void Shutdown() override;

	auto operator==(BehaviourParallax const& other) const
	{
		return false;
	}


	// Events
	void OnHurtBoxCollide(ColliderPtr obj2);
	void OnEnvironmentCollide(ColliderPtr obj2);
	void OnCollide(ColliderPtr obj2);

	static std::string_view TypeName() { return "BehaviourParallax"; }

private:
	enum class TrackingObject {CURSOR, PLAYER};
	std::string_view Name() const override { return TypeName(); }
	
	glm::vec2 mOriginalPosition;
	
	float mParallaxFactor;
	
	TrackingObject mTrackingObject = TrackingObject::CURSOR;

};

