#pragma once
//------------------------------------------------------------------------------
//
// File Name:	Component.h
// Author(s):	Anthon Reid 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
// 
//******************************************************************************//
// Include		  																//
//******************************************************************************//
#include "stdafx.h"
#include "Core.h"
#include <compare>




//******************************************************************************//
// Definitions	  																//
//******************************************************************************//
typedef class Component Component, * ComponentPtr;

typedef class IComponentManager* IComponentManagerPtr;

typedef class ECS* ECSPtr;

using EntityID = uint32_t;


//******************************************************************************//
// Class		  																//
//******************************************************************************//

//! Component class for game Objects
class FL_API Component
{
public:

	//! Constructor
	//! \param type type of component
	Component(EntityID id) : mParent(id)
	{
	}

	

	//! Constructor
	//! \param type type of component
	Component(IComponentManagerPtr parent): mParentManager(parent)
	{
	}

	Component(const Component& other)
	{
		*this = other;
	}


	//virtual ComponentPtr Clone() const = 0;

	//! Virt deconstructor
	virtual ~Component(void){};

	virtual void Read(rapidjson::Value&) {}

	//! Component-specific render code.
	virtual void Update(float dt) { UNREFERENCED_PARAMETER(dt); }

	//! Component-specific render code.
	virtual void Draw(/*FLEngine* engine*/) const {}

	//! Component-specific render code.
	virtual void Init() {};

	//! Component-specific render code.
	virtual void Shutdown(/*FLEngine* engine*/) {}


	//! Set parent of component
	//! \param parent gameobject to set as parent
	__inline void SetParentID(EntityID parent) { mParent = parent; }

	__inline void ParentManager(IComponentManagerPtr parent) { mParentManager = parent; }

	virtual std::string_view Name() const = 0;// { return mType;  }

	//virtual Component& Clone() const = 0;


	__inline EntityID ID() const { return mParent; }

	__inline IComponentManagerPtr Manager() const { return mParentManager; }



	template <typename T>
	bool ComponentExists() const
	{
		return const_cast<Component*>(this)->ParentECS()->HasComponent<T>(ID());
	}

	bool QueuedToBeDestroyed();

	template <typename T>
	bool ComponentExists(EntityID id) 
	{
		return ParentECS()->HasComponent<T>(id);
	}

	template <typename T>
	T& ParentHas() const
	{
		return Manager()->ParentECS()->GetComponentFrommanager<T>(ID());
	}

	template <typename T>
	T& ParentHas(EntityID id) const
	{
		return Manager()->ParentECS()->GetComponentFrommanager<T>(id);
	}

	rapidjson::Value& GetMemberValue(rapidjson::Value& component, const std::string& memberName)
	{
		rapidjson::GenericMemberIterator itr = component.FindMember(memberName.c_str());
		rapidjson::Value& v = itr->value;
		return v;
	} 
	
	void DestroyParentEntity(bool destroy);

	void DestroyParentEntity(EntityID id, bool destroy);

	void SetEntityState(EntityID id, bool active);

	void SetEntityState(bool active);

	ECSPtr ParentECS();

	ECSPtr ParentArchetypeECS();

	ECSPtr SceneSpecificECS(std::string scenename);

	EntityID& SetID() { return mParent; }

private:
	EntityID mParent = -1;
	IComponentManagerPtr mParentManager = NULL;
};