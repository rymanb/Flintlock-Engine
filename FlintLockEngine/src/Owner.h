#pragma once
//------------------------------------------------------------------------------
//
// File Name:	Owner.h
// Author(s):	Cyrus Bozorgzad 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#include "stdafx.h"
#include "Core.h"
#include "Component.h"



class FL_API Owner : public Component
{
public:

	Owner(EntityID ownerID);

	~Owner();

	Owner(const Owner& other);

	ComponentPtr Clone() const;

	Owner& operator=(const Owner& other);

	auto operator==(Owner const& other) const
	{
		return false;
	}

	void Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer) {}

	void Read(rapidjson::Value& stream);

	static std::string_view TypeName() { return "Owner"; }
		
	void OwnerID(EntityID ownerID) { mOwnerID = ownerID; }

	EntityID GetOwnerID() { return mOwnerID; }
	
	EntityID ID() const { return Component::ID(); };

	IComponentManagerPtr Manager() const { return Component::Manager(); }

private:
	std::string_view Name() const override { return TypeName(); }

	EntityID mOwnerID;
};

