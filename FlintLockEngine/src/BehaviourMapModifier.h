#pragma once
//------------------------------------------------------------------------------
//
// File Name:	BehaviourMapModifier.cpp
// Author(s):	Anthon Ried
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#include "stdafx.h"
#include "Core.h"
#include "Behaviour.h"
#include "NodeBase.h"

enum ModType
{
	None,
	Swarm,
	Door,
};


//REMEMBER TO ADD BEHAVIOUR TYPE TO BEHAVIOUR.H's ENUM

class BehaviourMapModifier : public Behaviour
{
public:

	BehaviourMapModifier(EntityID id);

	~BehaviourMapModifier();

	BehaviourMapModifier(const BehaviourMapModifier& other);

	BehaviourMapModifier& operator=(const BehaviourMapModifier& other);

	void Read(rapidjson::Value& stream);

	void Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer);

	ComponentPtr Clone() const;

	void Init() override;

	void onInit() override;

	void onUpdate(float dt) override;

	void onExit() override;

	void Shutdown() override;

	auto operator==(BehaviourMapModifier const& other) const
	{
		return false;
	}

	void SwarmMod();
	void DoormMod();

	void ResetTempCollision();

	void ResetMapFlag(bool flag);

	// Events
	void OnHurtBoxCollide(ColliderPtr obj2);
	void OnEnvironmentCollide(ColliderPtr obj2);
	void OnCollide(ColliderPtr obj2);

	static std::string_view TypeName() { return "BehaviourMapModifier"; }

private:
	std::string_view Name() const override { return TypeName(); }
	float mTimer;
	ModType mType;
	std::vector<NavNode> mNodes;
	bool mSet;
};

