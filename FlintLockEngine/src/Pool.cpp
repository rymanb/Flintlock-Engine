//------------------------------------------------------------------------------
//
// File Name:	Pool.cpp
// Author(s):	Anthon Reid 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#include "stdafx.h"
#include "Component.h"
#include "Pool.h"



Pool::Pool(EntityID parent, pType type)
	: Component(parent) // Type can be set only during construction.
	, mPoolMax(0)
	, mPoolAmount(-1)
	, mPoolType(type)
{
}


Pool::Pool(const Pool& other) : Component(other)
{
	*this = other;
}

Pool& Pool::operator=(const Pool& other)
{
	Component::operator=(other);
	mPoolAmount = other.mPoolAmount;
	mPoolMax = other.mPoolMax;
	mPoolType = other.mPoolType;

	return *this;
}



Pool::~Pool()
{
}

// Create a clone of the current component
ComponentPtr Pool::Clone() const
{
	return new Pool(*this);
}


void Pool::Read(rapidjson::Value& component)
{
	if (component.HasMember("Max"))
		mPoolMax = GetMemberValue(component, "Max").GetInt();

	if (component.HasMember("Curr"))
		mPoolAmount = GetMemberValue(component, "Curr").GetInt();
}

void Pool::Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer)
{
	Pool* pool = this;

	writer.StartObject();
	writer.Key("type");
	writer.String(pool->Name().data());

	writer.Key("Max");
	writer.Int(mPoolMax);

	writer.Key("Curr");
	writer.Int(mPoolAmount);

	writer.EndObject();
}

void Pool::Update(float dt)
{
	if (mPoolAmount == -1)
	{
		onExit();

		mPoolAmount = mPoolMax;

		onInit();

	}

	onUpdate(dt);
}

int& Pool::PoolMax()
{
	return mPoolMax;
}

int& Pool::PoolCurr()
{
	return mPoolAmount;
}

pType Pool::PoolType()
{
	return mPoolType;
}
