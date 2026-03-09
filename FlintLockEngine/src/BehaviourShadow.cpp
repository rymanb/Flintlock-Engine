//------------------------------------------------------------------------------
//
// File Name:	BehaviourDrops.cpp
// Author(s):	Anthon Reid & David Porter
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#include "stdafx.h"
#include "Behaviour.h"
#include "BehaviourShadow.h"


typedef enum States
{
	pInvalid = -1,

}States;



BehaviourShadow::BehaviourShadow(EntityID id)
	: Behaviour(id, BehaviourType::stub) // Type can be set only during construction.
{
}


BehaviourShadow::~BehaviourShadow()
{
}

BehaviourShadow::BehaviourShadow(const BehaviourShadow& other) : Behaviour(other)
{
	*this = other;
}

// Create a clone of the current component
ComponentPtr BehaviourShadow::Clone() const
{
	return new BehaviourShadow(*this);
}

void BehaviourShadow::Read(rapidjson::Value& stream)
{
	Behaviour::Read(stream);

}

void BehaviourShadow::Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer)
{
	Behaviour::Write(writer);

}

void BehaviourShadow::Init()
{

}

void BehaviourShadow::onInit()
{
	if (StateCurr() == pInvalid)
	{

	}

	SubscribeEvent();
}

void BehaviourShadow::onUpdate(float dt)
{


}

void BehaviourShadow::onExit()
{
	UnSubscribeEvent();
}

void BehaviourShadow::Shutdown()
{
	onExit();
}

