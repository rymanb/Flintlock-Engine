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
#include "ECS.h"
#include "ECSArchetype.h"


//******************************************************************************//
// Definitions  														        //
//******************************************************************************//

using EntityID = uint32_t;

//******************************************************************************//
// Public constants														        //
//******************************************************************************//

//******************************************************************************//
// Public structures													        //
//******************************************************************************//

class FL_API Entity
{
public:

	Entity(EntityID id, ECS* parent) : mId(id), mParentECS(parent)
	{

	}

	Entity() = default;
	

	~Entity();

	void Read(ECS* ecs, ECSArchetype* ecsArch, std::string archeTypeName);

	//! This returns the name of the entity
	std::string& Name() { return mName; }

	//! This returns the ID of the entity
	EntityID ID() { return mId; }


	//! This adds a component to the entity
	template<typename T>
	T& Add()
	{
		return mParentECS->AddComponentTomanager<T>(mId);
	}

	template<typename T>
	void Add(T& component)
	{
		mParentECS->AddComponentTomanager<T>(component);
	}


	//! This gets a component attached to the entity from the manager
	template<typename T>
	T& Get()
	{
		return mParentECS->GetComponentFrommanager<T>(mId);
	}

	//! This removes a component attached to the entity from the manager
	void Remove()
	{
		mParentECS->RemoveComponentFrommanager(mId, "");
	}

	//! This tells us the parent ecs of the entity
	ECS* Parent() { return mParentECS; }

private:
	EntityID mId;

	std::string mName;

	ECS* mParentECS;

	friend class EntityManager;
};

