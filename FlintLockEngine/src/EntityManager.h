#pragma once
//------------------------------------------------------------------------------
//
// File Name:	EntityManager.h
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
#include <unordered_map>


//******************************************************************************//
// Definitions  														        //
//******************************************************************************//


using EntityComponents = std::vector<std::string>;

using EntityNames = std::string;

using EntityID = uint32_t;

using Archetype = std::string;



//******************************************************************************//
// Public constants														        //
//******************************************************************************//

//******************************************************************************//
// Public structures													        //
//******************************************************************************//

class FL_API EntityManager
{
public:
	EntityManager();
	~EntityManager();

	EntityID Create();

	void Add(EntityID id, EntityNames name, std::string_view component);

	void Add(EntityID id, std::string_view component);

	void AddArchtype(EntityID id, Archetype archetype);

	EntityID GetIDByName(EntityNames name);
	EntityNames GetNameByID(EntityID id);

	void Destroy(EntityID entityId);


	std::unordered_map< EntityID, EntityComponents> ID() { return mInternalEntities; };
	std::unordered_map< EntityID, EntityComponents> Entitie() { return mInternalEntities; };

	EntityComponents Components(EntityID id) {	return mInternalEntities[id]; }

	void RemoveComponentFromList(EntityID id, std::string_view component);

	EntityNames Names(EntityID id) {	return mEntityNames[id]; }

	void UpdateName(EntityID id, EntityNames name);

	bool IsDestroyed(EntityID id);

	void IntiateDestruction(EntityID id, bool destroy);

	std::unordered_map<EntityID, Archetype> eArchetype() { return mEntityArchtype; };

	Archetype OriginalArchetype(EntityID id) { return mEntityArchtype[id]; };

	std::unordered_map<EntityID, EntityNames> EntityList() { return mEntityNames; }

	bool EntityExists(EntityID id);

	bool IsActive(EntityID id) { return mIsActive[id]; }

	void SetEntityState(EntityID id, bool state) { mIsActive[id] = state; }

	//EntityID MarkedID();

private:

	std::unordered_map<EntityID, EntityComponents> mInternalEntities;

	std::unordered_map<EntityID, EntityNames> mEntityNames;


	std::unordered_map<EntityID, Archetype> mEntityArchtype;

	std::unordered_map<EntityID, bool> mIsDestroyed;

	std::unordered_map<EntityID, bool> mIsActive;

	std::vector<EntityID> mRecycledID;

	uint32_t mEntity_Id_Counter{ 0 };

	friend class ImGuiPannel;
	friend class Script;
	friend class Children;
	friend class FLSceneManager;
	friend class ComponentViews;
	friend class ObjectComponentPannel;
	friend class SceneViewPannel;
	friend class FLSceneManager;
	friend struct Check;
	friend class BehaviourAmmoIndicators;
};


//well now i gotta destroy entities without necessarily destroy them;