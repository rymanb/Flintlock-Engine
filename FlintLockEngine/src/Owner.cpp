//------------------------------------------------------------------------------
//
// File Name:	Owner.cpp
// Author(s):	Cyrus Bozorgzad 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#include "stdafx.h"
#include "Component.h"
#include "Owner.h"



Owner::Owner(EntityID ownerID)
	: Component(ownerID)
{
}

Owner::Owner(const Owner& other) : Component(other)
{
	*this = other;
}

void Owner::Read(rapidjson::Value& component)
{
	OwnerID(ID());
}

Owner& Owner::operator=(const Owner& other)
{
	mOwnerID = other.mOwnerID;

	return *this;
}

ComponentPtr Owner::Clone() const
{
	return new Owner(*this);
}

Owner::~Owner()
{
}
