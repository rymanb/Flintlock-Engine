//------------------------------------------------------------------------------
//
// File Name:	ColliderHurt.cpp
// Author(s):	David Porter
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

//******************************************************************************//
// Includes																        //
//******************************************************************************//
#include "stdafx.h"
#include "ColliderHurt.h"


//******************************************************************************//
// Public Variables															    //
//******************************************************************************//

//******************************************************************************//
// Function Declarations												        //
//******************************************************************************//

ColliderHurt::ColliderHurt(EntityID id)
	:Collider(id)
{
}


ColliderHurt::~ColliderHurt()
{
}


ColliderHurt::ColliderHurt(const ColliderHurt & other) : Collider (other)
{
	*this = other;
}


ColliderHurt& ColliderHurt::operator=(const ColliderHurt & other)
{
	Collider::operator=(other);

	return *this;
}


ComponentPtr ColliderHurt::Clone() const
{
	return new ColliderHurt(*this);
}

void ColliderHurt::Read(rapidjson::Value& Collider)
{
	Collider::Read(Collider);
}


void ColliderHurt::Update(float dt)
{
	Collider::Update(dt);
}


void ColliderHurt::Check(ColliderPtr other)
{
	Collider::Check(other);
}


void ColliderHurt::Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer)
{
	Collider::Write(writer);
}