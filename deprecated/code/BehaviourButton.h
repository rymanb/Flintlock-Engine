#pragma once
//------------------------------------------------------------------------------
//
// File Name:	BehaviourButton.h
// Author(s):	Riley Durbin 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

//******************************************************************************//
// Includes																        //
//******************************************************************************//
#include "stdafx.h"
#include "Core.h"
#include "Behaviour.h"
#include "FLEvent.h"

typedef class Collider Collider;

//REMEMBER TO ADD BEHAVIOUR TYPE TO BEHAVIOUR.H's ENUM

class BehaviourButton : public Behaviour
{
public:

	BehaviourButton(EntityID id);

	~BehaviourButton();

	BehaviourButton(const BehaviourButton& other);

	BehaviourButton Clone() const;

	void Read(rapidjson::Value& component);

	void Init() override;

	void onInit() override;

	void onUpdate(float dt) override;

	void onExit() override;

	void Shutdown() override;

	// Events
	void OnCollide(ColliderPtr obj2);

	void PlayerWin(int i);

	static std::string_view TypeName() { return "BehaviourButton"; }

private:
	std::string_view Name() const override { return TypeName(); }
	// Events
	Action<int> onClick;
	Action<int> onHold;
	Action<int> onHover;

	bool isColliding;

	vector2D ogScale;
};

