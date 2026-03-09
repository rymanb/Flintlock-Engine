#pragma once
//------------------------------------------------------------------------------
//
// File Name:	ScriptComponent.h
// Author(s):	David 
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
#include "Component.h"

//******************************************************************************//
// Public Functions																//
//******************************************************************************//

using ScriptID = uint32_t;

class FL_API Script : public Component
{
public:

	Script(EntityID parent);

	~Script() //destroy
	{
	}


	static std::string TypeName()
	{ 
		return "Script"; 
	}

	void Read(rapidjson::Value& component);

	void Update(float dt) override;

	EntityID ID() { return Component::ID(); };

	IComponentManagerPtr Manager() { return Component::Manager(); }

private:
	std::string Name() const override { return TypeName(); }

	const char* mFileName; //name of the LUA file
};

