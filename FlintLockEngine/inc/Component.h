#pragma once

//******************************************************************************//
// Include		  																//
//******************************************************************************//
#include "stdafx.h"
#include "Core.h"


//******************************************************************************//
// Definitions	  																//
//******************************************************************************//
typedef class Component Component, * ComponentPtr;

typedef struct IComponentManager* IComponentManagerPtr;

using EntityID = uint32_t;


//******************************************************************************//
// Class		  																//
//******************************************************************************//

//! Component class for game Objects
class __declspec(dllexport) Component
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

	//! Virt deconstructor
	virtual ~Component(void){};

	//! Component-specific render code.
	virtual void Update(float dt) { UNREFERENCED_PARAMETER(dt); };

	//! Component-specific render code.
	virtual void Draw(/*FLEngine* engine*/) const {};


	//! Set parent of component
	//! \param parent gameobject to set as parent
	__inline void SetParentID(EntityID parent) { mParent = parent; }

	__inline void ParentManager(IComponentManagerPtr parent) { mParentManager = parent; }

	virtual std::string Name() const = 0;// { return mType;  }

	//virtual Component& Clone() const = 0;


	__inline EntityID ID() const { return mParent; }

	__inline IComponentManagerPtr Manager() const { return mParentManager; }

	template <typename T>
	bool ComponentExists() const
	{
		std::vector<std::string> components = Manager()->ParentECS()->EManager().Components(ID());
		for (std::string component : components)
		{
			if (component == T::TypeName())
			{
				return true;
			}
		}
		return false;
	}

	template <typename T>
	bool ComponentExists(EntityID id) const
	{
		std::vector<std::string> components = Manager()->ParentECS()->EManager().Components(id);
		for (std::string component : components)
		{
			if (component == T::TypeName())
			{
				return true;
			}
		}
		return false;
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

	rapidjson::Value& GetMemberValue(rapidjson::Value& component, std::string memberName)
	{
		rapidjson::GenericMemberIterator itr = component.FindMember(memberName.c_str());
		rapidjson::Value& v = itr->value;
		return v;
	}

private:
	EntityID mParent = -1;
	IComponentManagerPtr mParentManager = NULL;
};