#pragma once
//------------------------------------------------------------------------------
//
// File Name:	IComponentManager.h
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
//#include "Component.h"

//******************************************************************************//
// Definitions  														        //
//******************************************************************************//

typedef class ECS* ECSPtr;
typedef class Component Component;
using EntityID = uint32_t;


//******************************************************************************//
// Public constants														        //
//******************************************************************************//



//******************************************************************************//
// Public structures													        //
//******************************************************************************//

//! this is a interface class for the templated component managers
class IComponentManager 
{
public:
	virtual ~IComponentManager() {};

	virtual std::string_view ManagedTypeName() const = 0;

	virtual void Destroy(EntityID id) = 0;

	virtual Component& Get(EntityID id) = 0;

	virtual void Clone(const IComponentManager& archetype, EntityID archetypeID, EntityID id) = 0;

	//! Component-specific render code.
	virtual void Update(/*float dt*/) { /*UNREFERENCED_PARAMETER(dt); */ };

	//! Component-specific render code.
	virtual void Draw() const {};

	//! Component-specific render code.
	virtual void Shutdown(/*float dt*/) { /*UNREFERENCED_PARAMETER(dt); */ };

	//! Component-specific render code.
	virtual void Init()  {};

	virtual ECSPtr ParentECS() = 0;

	virtual bool Has(EntityID id) = 0;

	virtual bool HasUpdateFunction() const = 0;

	virtual bool HasDrawFuntion() const = 0;

	virtual bool HasInitFunction() const = 0;

	virtual bool HasShutdownFunction() const = 0;

	//friend class Sprite;

};

