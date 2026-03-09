//------------------------------------------------------------------------------
//
// File Name:	StubBehaviour.cpp
// Author(s):	Ryman Barnett 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "Behaviour.h"
#include "StubBehaviour.h"
#include "FLEngine.h"
#include "IComponentManager.h"

typedef enum States
{
	pInvalid = -1,

}States;



BehaviourStub::BehaviourStub(EntityID id)
	: Behaviour(id, BehaviourType::stub) // Type can be set only during construction.
{
}


BehaviourStub::~BehaviourStub()
{
}

BehaviourStub::BehaviourStub(const BehaviourStub& other) : Behaviour(other)
{
	*this = other;
}

BehaviourStub& BehaviourStub::operator=(const BehaviourStub& other)
{
	Behaviour::operator=(other);
	// Add specific variables

	return *this;
}

void BehaviourStub::Read(rapidjson::Value& stream)
{
	Behaviour::Read(stream);
	/// Read specific variavles
}


void BehaviourStub::Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer)
{
	BehaviourStub& beh = *this;

	writer.StartObject();

	// Write variables
	// Key with name
	// Then write variable

	writer.EndObject();
}

// Create a clone of the current component
ComponentPtr BehaviourStub::Clone() const
{
	return new BehaviourStub(*this);
}

void BehaviourStub::Init()
{
	SubscribeEvent();
}


void BehaviourStub::onInit()
{
	if (StateCurr() == pInvalid)
	{

	}
}

void BehaviourStub::onUpdate(float dt)
{
	(dt);
		switch (StateCurr())
		{
		case pInvalid:
			break;
		}
}

void BehaviourStub::onExit()
{
}

void BehaviourStub::Shutdown()
{
	UnSubscribeEvent();
}


void BehaviourStub::OnHurtBoxCollide(ColliderPtr obj2)
{
	if (obj2)
	{
	}
}

void BehaviourStub::OnEnvironmentCollide(ColliderPtr obj2)
{
	if (obj2)
	{
	}
}

void BehaviourStub::OnCollide(ColliderPtr obj2)
{
	if (obj2)
	{
	}
}
