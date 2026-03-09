//------------------------------------------------------------------------------
//
// File Name:	EntityManager.cpp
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
#include "EntityManager.h"
#include "Component.h"



//******************************************************************************//
// Public Variables															    //
//******************************************************************************//

//******************************************************************************//
// Function Declarations												        //
//******************************************************************************//


EntityManager::EntityManager()
{
}

EntityManager::~EntityManager()
{
}

EntityID EntityManager::Create()
{
	if (!mRecycledID.empty())
	{
		EntityID recycledEntity = mRecycledID.back();
		mRecycledID.pop_back();
		return recycledEntity;
	}

	EntityID entity = ++mEntity_Id_Counter;

	return entity;
}

void EntityManager::Add(EntityID id, EntityNames name, std::string_view component)
{
	std::string comp;
	if (mInternalEntities.count(id))
	{
		
		if (!component.empty())
		{
			bool found = false;
			for (auto comp : Components(id))
			{
				if (comp == component)
				{
					found = true;
					break;
				}
			}
			if (!found)
			{
				mInternalEntities[id].push_back((std::string)component);
			}
		}
		if (!name.empty())
		{
			mEntityNames.insert({id, name});
		}

		mIsDestroyed.insert({ id, false });

		mIsActive.insert({ id, true });
	}
	else
	{
		mInternalEntities.insert(std::make_pair(id, EntityComponents(0)));

		if (!component.empty())
		{
			bool found = false;
			for (auto comp : Components(id))
			{
				if (comp == component)
				{
					found = true;
					break;
				}
			}
			if (!found)
			{
				mInternalEntities[id].push_back((std::string)component);
			}
		}

		if (!name.empty())
		{

			mEntityNames.insert({ id, name });
		}

		mIsDestroyed.insert({ id, false });

		mIsActive.insert({ id, true });
	}
}

void EntityManager::Add(EntityID id, std::string_view component)
{
	if (mInternalEntities.count(id))
	{
		if (!component.empty())
		{
			int check = 1;
			for (std::string_view components : mInternalEntities[id])
			{
				if (component == components)
				{
					check = 0;
				}
			}
			if (check!=0)
			{
				mInternalEntities[id].push_back((std::string)component);
			}
		}
	}
	else
	{
		mInternalEntities.insert(std::make_pair(id, EntityComponents()));

		if (!component.empty())
		{
			mInternalEntities[id].push_back((std::string)component);
		}
	}
}


void EntityManager::AddArchtype(EntityID id, Archetype archetype)
{
	if (mEntityArchtype.size())
	{
		if (!archetype.empty())
		{
			mEntityArchtype.insert({ id, archetype });
		}
	}
	else
	{
		if (!archetype.empty())
		{
			mEntityArchtype.insert({ id, archetype });
		}
	}
}

void EntityManager::RemoveComponentFromList(EntityID id, std::string_view component)
{
	auto it = find(mInternalEntities[id].begin(), mInternalEntities[id].end(), component);

	// If element was found
	if (it != mInternalEntities[id].end())
	{

		INT64 index = it - mInternalEntities[id].begin();

		mInternalEntities[id].erase(mInternalEntities[id].begin() + index);
	}
}


EntityID EntityManager::GetIDByName(EntityNames name)
{
	for (auto& entity : mEntityNames)
	{
		if (entity.second == name)
		{
			return entity.first;
		}
	}
	return 0;
}

EntityNames EntityManager::GetNameByID(EntityID id)
{
	for (auto& entity : mEntityNames)
	{
		if (entity.first == id)
		{
			return entity.second;
		}
	}
	return "";
}


void EntityManager::Destroy(EntityID entityId)
{
	// Riley Note: trying to call shutdown for entities, so that bullets unregister their wwise game objects on destruction
	//EntityComponents componentList = mInternalEntities[entityId];
	//	for (ComponentPtr component : componentList)
	//	{
	//		if (component->Manager()->HasInitFunction())
	//		{
	//			component->Shutdown();
	//		}
	//	}

	// clear the component list for this entity
	mInternalEntities[entityId].clear();

	// removes this entity from the manager
	mInternalEntities.erase(entityId);

	mIsDestroyed.erase(entityId);
	mIsActive.erase(entityId);

	mEntityNames.erase(entityId);

	if (mRecycledID.empty())
	{
		mRecycledID.push_back(entityId);

	}
	else
	{
		auto check = std::find(mRecycledID.begin(), mRecycledID.end(), entityId);
		if (check == mRecycledID.end())
		{
			// marks entity's id as reusable
			mRecycledID.push_back(entityId);
		}
	}

}

void EntityManager::UpdateName(EntityID id, EntityNames name)
{
	auto index = mEntityNames.find(id);
	if (index != mEntityNames.end()) {
		index->second = name;
	}
	else {
		mEntityNames.insert(std::make_pair(id, name));
	}
}



bool EntityManager::IsDestroyed(EntityID id)
{
	auto isDestroyed = mIsDestroyed.find(id);

	if (isDestroyed != mIsDestroyed.end())
	{
		return mIsDestroyed.at(id);
	}

	//for (auto& component : mIsDestroyed)
	//{
	//	if (id == component.first) 
	//	{
	//		return component.second;
	//	}
	//}

	return true;
}

void EntityManager::IntiateDestruction(EntityID id, bool destroy)
{
	for (auto& component : mIsDestroyed)
	{
		if (id == component.first)
		{
			component.second = destroy;
		}
	}
}
bool EntityManager::EntityExists(EntityID id)
{
	auto entity = mInternalEntities.find(id);

	if (entity != mInternalEntities.end())
	{
		return true;
	}

	return false;
}
//
//EntityID EntityManager::MarkedID()
//{
//	for (auto entity : mIsDestroyed)
//	{
//		if (entity.second == true) 
//		{
//			return entity.first;
//		}
//	}
//	return 0;
//}