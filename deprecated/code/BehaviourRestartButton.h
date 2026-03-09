#pragma once
//------------------------------------------------------------------------------
//
// File Name:	BehaviourRestartButton.h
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

class BehaviourRestartButton : public Behaviour
{
public:

	BehaviourRestartButton(EntityID id);

	~BehaviourRestartButton();

	BehaviourRestartButton(const BehaviourRestartButton& other);

	BehaviourRestartButton Clone() const;

	void Init() override;

	void onInit() override;

	void onUpdate(float dt) override;

	void onExit() override;

	void Shutdown() override;

	// Events
	void OnCollide(ColliderPtr obj2);

	void RestartMainScene(int placeholder);

	static std::string_view TypeName() { return "BehaviourRestartButton"; }

private:
	std::string_view Name() const override { return TypeName(); }
	// Events
	Action<int> onClick;
	Action<int> onHold;
	Action<int> onHover;

	friend class ImGuiLayer; // Nothing to see here...
	friend class FLSceneManager;
};

