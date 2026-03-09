#pragma once
//------------------------------------------------------------------------------
//
// File Name:	BehaviourCamera.h
// Author(s):	Cyrus Bozorgzad
// Course:		GAM200
//
// Copyright © 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "Core.h"
#include "Behaviour.h"


//REMEMBER TO ADD BEHAVIOUR TYPE TO BEHAVIOUR.H's ENUM

class BehaviourCamera : public Behaviour
{
public:
	BehaviourCamera(EntityID id);

	~BehaviourCamera();

	BehaviourCamera(const BehaviourCamera& other);

	BehaviourCamera& Clone() const;

	void onInit() override;

	void onUpdate(float dt) override;

	void onExit() override;

	static std::string_view TypeName() { return "BehaviourCamera"; }

private:
	std::string_view Name() const override { return TypeName(); }
};

