//------------------------------------------------------------------------------
//
// File Name:	BehaviorBlock.h
// Author(s):	Anthon Reid & David Porter
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#pragma once

#include "stdafx.h"
#include "Core.h"
#include "FLEngine.h"
#include "Behaviour.h"
#include "Component.h"



class FL_API BehaviourAbility : public Behaviour
{
public:

	BehaviourAbility(EntityID parent);

	BehaviourAbility(const BehaviourAbility& other);

	void Read(rapidjson::Value& stream);

	void Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer);

	BehaviourAbility Clone() const;
	//void Init() override;

	void Init() override;

	void onInit() override;

	void onUpdate(float dt) override;

	void onExit() override;

	void Shutdown() override;

	// Events
	void OnEnvironmentCollide(ColliderPtr obj2);
	void OnHurtBoxCollide(ColliderPtr obj2);

	static std::string_view TypeName() { return "BehaviourAbility"; }

private:

	std::string_view Name() const override { return TypeName(); }

};

