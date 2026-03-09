#pragma once
//------------------------------------------------------------------------------
//
// File Name:	Stub.c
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
#include <FLEngine.h>



//******************************************************************************//
// Definitions  														        //
//******************************************************************************//
typedef class GameObject GameObject, * GameObjectPtr;
typedef class GameObjectManager GameObjectManager, * GameObjectManagerPtr;


//******************************************************************************//
// Public constants														        //
//******************************************************************************//
enum class ObjectListNums {
	objectListSize = 100
};

//******************************************************************************//
// Public constants														        //
//******************************************************************************//
class GameObjectManager : public Module
{
	public:
		GameObjectManager();
		GameObjectManager() {};
		
	private:
		GameObjectManagerPtr mInstance; // The only instance of the game object manager

		unsigned int objectCount; // How many objects there are

		unsigned int objectMax; // The maximum objects in the game
		
		GameObjectPtr objectList[static_cast<unsigned int>(ObjectListNums::objectListSize)];
};