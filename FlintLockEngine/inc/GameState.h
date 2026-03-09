#pragma once

//******************************************************************************//
// Include		  																//
//******************************************************************************//
#include "stdafx.h"

//******************************************************************************//
// Class		  																//
//******************************************************************************//
 
//! Base gamestate class
class GameState
{
public:
	//! Virtual load function
	virtual void Load() = 0;
	//! Virtual Init function
	virtual void Init() = 0;	
	//! Virtual Update function
	virtual void Update(float dt) = 0;	
	//! Virtual Shutdown function
	virtual void Shutdown() = 0;	
	//! Virtual Unload function
	virtual void Unload() = 0;			

	//! Virtual Deconstructor
	virtual ~GameState() = default;
	//! name of state
	std::string name;
};
