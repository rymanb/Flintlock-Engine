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
#include <unordered_map>

//******************************************************************************//
// Definitions  														        //
//******************************************************************************//

using Archetype = std::string;

typedef class Entity Entity, * EntityPtr;

//******************************************************************************//
// Public constants														        //
//******************************************************************************//

//******************************************************************************//
// Public structures													        //
//******************************************************************************//

class ECSArchetype : public ECS
{
public:
	ECSArchetype();
	~ECSArchetype();

	void Add(EntityID originalID,Archetype name, std::vector<std::string> components);

	void Clone(EntityPtr entity, ECSPtr ECS);

	void Read(EntityPtr entity, Archetype archetype);

	bool Has(Archetype name);

	template <typename T>
	bool ArchetypeECSHasComponent(Archetype arch)
	{
		for (auto component : mArchetype[arch])
		{
			if (component == T::TypeName())
			{
				return true;
			}
		}

		return false;
	}

private:

	std::unordered_map<Archetype, EntityID> mOriginaID;

	std::unordered_map<Archetype, EntityComponents> mArchetype;

	template <typename T>
	T Clone(EntityID id, ECSPtr ecs)
	{
		T originalcomponent = ecs->GetComponentFrommanager<T>(id);

		T newComponent = originalcomponent.Clone();

		return newComponent;
	}

	template <typename T>
	void Clone(ECSPtr ecs, EntityID entityId, Archetype archetype, std::string component, std::string entityName)
	{
		if (ArchetypeECSHasComponent<T>(archetype))
		{
			EntityID id = mOriginaID[archetype];

			T archetypecomponent = GetComponentFrommanager<T>(id);

			T newComponent = archetypecomponent.Clone();

			newComponent.SetParentID(entityId);

			ecs->AddComponentTomanager(newComponent);

			ecs->mEntityManager.Add(entityId, entityName, component);
		}
	}
};

