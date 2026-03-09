#pragma once
//------------------------------------------------------------------------------
//
// File Name:	BehaviourCloseButton.h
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

class BehaviourCloseButton : public Behaviour
{
public:

	BehaviourCloseButton(EntityID id);

	~BehaviourCloseButton();

	BehaviourCloseButton(const BehaviourCloseButton& other);

	BehaviourCloseButton Clone() const;

	void Init() override;

	void onInit() override;

	void onUpdate(float dt) override;

	void onExit() override;

	void Shutdown() override;

	// Events
	void OnCollide(ColliderPtr obj2);

	static std::string_view TypeName() { return "BehaviourCloseButton"; }

private:
	std::string_view Name() const override { return TypeName(); }
	// Events
	Action<int> onClick;
	Action<int> onHold;
	Action<int> onHover;
};

