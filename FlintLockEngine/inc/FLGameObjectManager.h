#pragma once
//------------------------------------------------------------------------------
//
// File Name:	GameObjectManager.h
// Author(s):	Riley Durbin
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

//******************************************************************************//
// Definitions  														        //
//******************************************************************************//
typedef class FL_API GameObject GameObject, * GameObjectPtr;
typedef class FL_API GameObjectManager GameObjectManager, * GameObjectManagerPtr;
typedef class FL_API GameObjectManagerList GameObjectManagerList, * GameObjectManagerListPtr;


//******************************************************************************//
// Public constants														        //
//******************************************************************************//
enum class FL_API ObjectListNums {
	ObjectListSize = 100
};

//******************************************************************************//
// Public structures													        //
//******************************************************************************//
//! Individual gameobject manager class, one used for active game objects, one for the archetypes
class FL_API GameObjectManagerList
{
//	public:
//		GameObjectManagerList();
//
//		~GameObjectManagerList() {};
//
//		const GameObjectPtr ObjectList(const unsigned int index) { return mObjectList[index]; }
//		void ObjectList(GameObjectPtr obj);
//
//		const unsigned int ObjectCount() { return mObjectCount; }
//		void ObjectCount(unsigned int count) { mObjectCount = count; }
//
//		const unsigned int ObjectMax() { return mObjectMax; }
//
//		void ClearSlot(const unsigned int index) { mObjectList[index] = 0; } // Sets the element with the given index to 0
//
//		GameObjectPtr GetObjectByName(const char* name); // For use in game, only call for the active list
//
//	private:
//
//		unsigned int mObjectCount; // How many objects there are
//
//		unsigned int mObjectMax; // The maximum objects in the game
//		
//		std::vector<GameObjectPtr> mObjectList;
//};
//
////! Singleton class, contains all lists of game objects, and handles managing them
//class FL_API GameObjectManager : public Module
//{
//	public:
//		
//		void Init() override;// Prototyped, but not needed or used (lazy initialization in GetInstance())
//		void Update() override; // Updates all active game objects
//		void Shutdown() override; // Mainly clears all game object arrays (objects freed by destructors)
//
//		void Draw(); // Draws all active game objects'
//	private:
//		GameObjectManagerListPtr mActiveList; // Contains all active game objects
//		GameObjectManagerListPtr mArchetypesList; // Contains all archived game objects
//
//	public:
//		GameObjectManager();
//
//		~GameObjectManager() {};
//
//
//		//const GameObjectManagerListPtr ActiveList() { return mActiveList; }
//		//const GameObjectManagerListPtr ArchetypesList() { return mArchetypesList; }
//		void Add(GameObjectPtr obj) { mActiveList->ObjectList(obj); } // Adds the given object to the active objects list
//		
//		void AddArchetype(GameObjectPtr obj) { mArchetypesList->ObjectList(obj); }
//
//		GameObjectPtr GetObjectByName(const char* name) { return mActiveList->GetObjectByName(name); } // Checks for the named active object
//
//		GameObjectPtr GetArchetype(const char* name) { return mArchetypesList->GetObjectByName(name); }
//
//		// NOTE: Does not yet run through all game objects, and check for collisions
//



};