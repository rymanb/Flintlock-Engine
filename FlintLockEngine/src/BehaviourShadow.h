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


class BehaviourShadow : public Behaviour
{
public:

	BehaviourShadow(EntityID id);

	~BehaviourShadow();

	BehaviourShadow(const BehaviourShadow& other);

	ComponentPtr Clone() const;


	void Read(rapidjson::Value& stream);
	void Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer);

	void Init() override;

	void onInit() override;

	void onUpdate(float dt) override;

	void onExit() override;

	void Shutdown() override;

	static std::string_view TypeName() { return "BehaviourShadow"; }

private:
	std::string_view Name() const override { return TypeName(); }

};