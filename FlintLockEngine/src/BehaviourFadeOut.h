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

typedef class Collider* ColliderPtr;

class FL_API BehaviourFadeOut : public Behaviour
{
public:

	BehaviourFadeOut(EntityID parent);

	BehaviourFadeOut(const BehaviourFadeOut& other);

	BehaviourFadeOut Clone() const;
	//void Init() override;
	bool IsDone();
	bool& IsActive();

	void Init() override;

	void onInit() override;

	void onUpdate(float dt) override;

	void onExit() override;

	void Shutdown() override;
	void Read(rapidjson::Value& stream);
	void Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer);


	static std::string_view TypeName() { return "BehaviourFadeOut"; }

private:

	std::string_view Name() const override { return TypeName(); }

	float mFadeDuration = 2;
	float mTimer = 0;
	bool mDone;
	bool mActive = true;
};

