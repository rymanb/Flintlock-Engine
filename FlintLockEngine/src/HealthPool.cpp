//------------------------------------------------------------------------------
//
// File Name:	HealthPool.cpp
// Author(s):	Anthon Reid 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#include "stdafx.h"
#include "Component.h"
#include "IComponentManager.h"
#include "ECS.h"
#include "HealthPool.h"
#include "Tag.h"



HealthPool::HealthPool(EntityID parent)
	: Pool(parent, pType::pHealth) // Type can be set only during construction.
{
}


HealthPool::HealthPool(const HealthPool& other) : Pool(other)
{
	*this = other;
}

HealthPool& HealthPool::operator=(const HealthPool& other)
{
	// Copy data from other to this.
	// this->member = other.member;
	Pool::operator=(other);
	return *this;
}

void HealthPool::Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer)
{
	HealthPool& pool = *this;

	writer.StartObject();
	writer.Key("type");
	writer.String(pool.TypeName().data());

	writer.Key("Max");
	writer.Int(pool.PoolMax());

	writer.EndObject();
}

HealthPool::~HealthPool()
{
}

// Create a clone of the current component
ComponentPtr HealthPool::Clone() const
{
	HealthPool* newHealthPool = new HealthPool(*this);

	return newHealthPool;
}

void HealthPool::onInit()
{
	PoolCurr() = 1;
}

void HealthPool::onUpdate(float dt)
{

	//if (PoolCurr() <= 0)
	//{
	//	Manager()->ParentECS()->SetToDestroyEntity(ID(), true);
	//}
}

void HealthPool::onExit()
{
}
