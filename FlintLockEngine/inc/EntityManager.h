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

class EntityManager
{
public:
	EntityManager();
	~EntityManager();

	EntityID Create();

	void Add(EntityID id, EntityNames name, std::string component);

	void Add(EntityID id, std::string component);

	void AddArchtype(EntityID id, Archetype archetype);

	EntityID GetIDByName(EntityNames name);

	void Destroy(EntityID entityId);


	std::unordered_map< EntityID, EntityComponents> ID() { return mInternalEntities; };

	EntityComponents Components(EntityID id) {	return mInternalEntities[id]; }

	void RemoveComponentFromList(EntityID id, std::string component);

	EntityNames Names(EntityID id) {	return mEntityNames[id]; }

	void UpdateName(EntityID id, EntityNames name);

	bool IsDestroyed(EntityID id);

	void IntiateDestruction(EntityID id, bool destroy);

	//EntityID MarkedID();



private:

	std::unordered_map<EntityID, EntityComponents> mInternalEntities;

	std::unordered_map<EntityID, EntityNames> mEntityNames;

	std::unordered_map<EntityID, Archetype> mEntityArchtype;

	std::unordered_map<EntityID, bool> mIsDestroyed;

	std::vector<EntityID> mRecycledID;

	uint32_t mEntity_Id_Counter{ 0 };

	friend class ImGuiPannel;
};


//well now i gotta destroy entities without necessarily destroy them;