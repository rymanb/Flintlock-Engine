#pragma once
//------------------------------------------------------------------------------
//
// File Name:	FLEntityFactory.h
// Author(s):	Anthon Reid 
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
#include "Entity.h"
#include <unordered_map>
//******************************************************************************//
// Definitions  														        //
//******************************************************************************//



//******************************************************************************//
// Public constants														        //
//******************************************************************************//

//******************************************************************************//
// Public structures													        //
//******************************************************************************//



//! This creates a new entity through reading from a file.
//! \params ECS* ecs : the parent ecs of the entity we wish to create
//! \params std::string objectName : the name of the entity object


class FL_API FLEntityFactory : public Module
{
public:
	void Init();
	void Update() {}
	void Shutdown();

	static Entity Create(ECS* ecs, std::string objectName);

	static Entity Build(ECS* ecs, std::string_view archetype);
	static Entity Build(ECS* ecs, std::string_view archetype, std::string_view name);

	Entity SpawnArchetype(std::string_view archetype);

	bool GetInit() { return mInitialized; }

	static std::string_view Name() { return "FLEntityFactory"; }
private:
	void RegisterArchetype(std::string sceneName, std::string archetypeName);

	std::unordered_map<std::string, std::string> mRegisteredArchetype;

	bool mInitialized = false;
};

