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
#include "Component.h"

//******************************************************************************//
// Definitions  														        //
//******************************************************************************//

typedef class ECS* ECSPtr;


//******************************************************************************//
// Public constants														        //
//******************************************************************************//



//******************************************************************************//
// Public structures													        //
//******************************************************************************//

//! this is a interface class for the templated component managers
struct IComponentManager 
{
	virtual ~IComponentManager() {};

	virtual std::string ManagedTypeName() const = 0;

	virtual void Destroy(EntityID id) = 0;

	//! Component-specific render code.
	virtual void Update(/*float dt*/) { /*UNREFERENCED_PARAMETER(dt); */ };

	//! Component-specific render code.
	virtual void Draw() const {};

	virtual ECSPtr ParentECS() = 0;

	//friend class Sprite;
};

