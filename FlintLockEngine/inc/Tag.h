#pragma once
//------------------------------------------------------------------------------
//
// File Name:	filename.h
// Author(s):	First Name 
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
#include "Module.h"
#include "Component.h"

//******************************************************************************//
// Definitions  														        //
//******************************************************************************//



//******************************************************************************//
// Public constants														        //
//******************************************************************************//

//******************************************************************************//
// Public structures													        //
//******************************************************************************//


class Tag : public Component
{
public:
	Tag(EntityID parent);
	~Tag();


	Tag(const Tag& other);

	Tag& Clone() const;

	typedef enum EntityTag
	{
		Untagged = 0,
	}EntityTag;


	void Read(rapidjson::Value& component);

	static std::string TypeName() { return "Transform"; }

	IComponentManagerPtr Manager() { return Component::Manager(); }

	EntityID ID() { return Component::ID(); };

private:
	std::string Name() const override { return TypeName(); }

	EntityTag mTag;
};

