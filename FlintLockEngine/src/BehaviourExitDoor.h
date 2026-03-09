#pragma once
//------------------------------------------------------------------------------
//
// File Name:	BehaviourExitDoor.h
// Author(s):	Anthon Reid 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#include "stdafx.h"
#include "Core.h"
#include "Behaviour.h"


//REMEMBER TO ADD BEHAVIOUR TYPE TO BEHAVIOUR.H's ENUM

class BehaviourExitDoor : public Behaviour
{
public:

	BehaviourExitDoor(EntityID id);

	~BehaviourExitDoor();

	BehaviourExitDoor(const BehaviourExitDoor& other);

	ComponentPtr Clone() const;

	void Init() override;

	void onInit() override;

	void onUpdate(float dt) override;

	void onExit() override;

	void Shutdown() override;

	void OnCollide(ColliderPtr obj2);
	void OnEnvironmentCollide(ColliderPtr obj2);

	void PlayerWin(int i);


	static std::string_view TypeName() { return "BehaviourExitDoor"; }

private:
	std::string_view Name() const override { return TypeName(); }

	bool mHasExited;
};

