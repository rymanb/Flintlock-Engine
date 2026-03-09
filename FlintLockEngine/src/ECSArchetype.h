#pragma once
//------------------------------------------------------------------------------
//
// File Name:	ECSArchetype.h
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
	~ECSArchetype() = default;

	void Add(EntityID originalID, Archetype name, std::vector<std::string> components);

	void Clone(EntityPtr entity, ECSPtr ECS);

	//void Read(EntityPtr entity, const Archetype& archetype);

	bool Has(const Archetype& name);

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

	EntityID OriginalID(Archetype arch) { return mOriginaID[arch]; }
	Archetype OriginalArchetype(EntityID arch) { return mOriginalArchetype[arch]; }

private:

	std::unordered_map<Archetype, EntityID> mOriginaID;
	std::unordered_map<EntityID, Archetype> mOriginalArchetype;

	std::unordered_map<Archetype, EntityComponents> mArchetype;

	friend class ECS;

	template <typename T>
	T Clone(EntityID id, ECSPtr ecs)
	{
		T& originalcomponent = ecs->GetComponentFrommanager<T>(id);

		T newComponent = originalcomponent.Clone();

		return newComponent;
	}

	EntityID CrossReferenceArchetype(ECSPtr ecs, EntityID id, Archetype archetype)
	{
		Archetype arc = ecs->mEntityManager.eArchetype()[id];
		if (arc != archetype)
		{
			for (auto a : ecs->mEntityManager.eArchetype())
			{
				if (a.second == archetype)
				{
					return a.first;
				}
				else
				{
					return id;
				}
			}
		}

		return id;
	}

	template <typename T>
	void Clone(ECSPtr ecs, EntityID entityId, Archetype archetype, std::string_view component, std::string entityName)
	{
		if (ArchetypeECSHasComponent<T>(archetype))
		{
			EntityID id = mOriginaID[archetype];

			T& archetypecomponent = this->GetComponentFrommanager<T>(id);

			T newComponent = archetypecomponent.Clone();

			newComponent.SetParentID(entityId);

			ecs->AddComponentTomanager(newComponent);

			ecs->mEntityManager.Add(entityId, entityName, component);
		}
	}
};

