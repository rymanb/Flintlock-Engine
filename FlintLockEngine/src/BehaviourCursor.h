#pragma once
//------------------------------------------------------------------------------
//
// File Name:	BehaviourCursor.h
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
#include "BehaviourCursor.h"

class BehaviourCursor : public Behaviour
{
public:

	BehaviourCursor(EntityID id);

	~BehaviourCursor();

	BehaviourCursor(const BehaviourCursor& other);

	ComponentPtr Clone() const;


	void onInit() override;

	void onUpdate(float dt) override;

	void onExit() override;

	static std::string_view TypeName() { return "BehaviourCursor"; }

private:
	std::string_view Name() const override { return TypeName(); }
};

