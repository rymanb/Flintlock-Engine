#pragma once
//******************************************************************************//
// Include		  																//
//******************************************************************************//
#include "stdafx.h"
#include "IComponentManager.h"
#include "Component.h"
#include <unordered_map>
#include "FLTime.h"


typedef class ECS* ECSPtr;

using EntityID = uint32_t;

//******************************************************************************//
// Class		  																//
//******************************************************************************//

//******************************************************************************//
// This is the component manager												//
// which should create components, attach and remove them from entities			//
//******************************************************************************//

//! This is a templated class that serves as each component type's manager
//! it houses an unordered map of components
template <typename T>
class ComponentManager : public IComponentManager
{
public:

	//! This is ads a component to its respective manager.
	//! \params const T& component : the component that is to be added to the list.
	void Add(T component)
	{
		mInternalComponents.insert({component.ID(), component });
	}

	//! This gets a specific component from the manager using the id.
	//! \params EntityID entityID : the id of the parent entity
	T& Get(EntityID id)
	{
		//size_t index = mID_Map[id];

		//return mInternalComponents[index];
		if (mInternalComponents.find(id) != mInternalComponents.end())
		{
			return mInternalComponents.at(id);

		}

		assert(false);

		return mInternalComponents.at(id);
	}

	//! This creates a new component and adds it to its manager.
	//! \params EntityID entityID : the id of the parent entity
	T& Create(EntityID id)
	{
		/*mID_Map[id] = mInternalComponents.size();

		mInternalComponents.push_back(T(id));*/
		if (!mInternalComponents.count(id))
		{
			mInternalComponents.insert({ id, T(id) });
			mInternalComponents.at(id).ParentManager(this);

			return 	 mInternalComponents.at(id);

		}
		else
		{
			return mInternalComponents.at(id);
		}
	

	}


	//! This remove the component from the manager
	//! \params EntityID entityID : the id of the parent entity
	void Destroy(EntityID id) override
	{
		//size_t index = mID_Map[id];

 		mInternalComponents.erase(id);

	}

	//! This updates every components in a component manager..
	void Update(/*float dt*/)
	{
		for (auto& component : mInternalComponents)
		{
			if (!mParentECS->EntityIsDestroyed(component.first))
			{
				component.second.Update(Time::DeltaTime());
			}
		}

	}

	//! This draws every components in a component manager.
	void Draw() const 
	{
		for (auto& component : mInternalComponents)
		{
			if (!mParentECS->EntityIsDestroyed(component.first))
			{
				component.second.Draw();
			}
		}
	}

	//! This draws every components in a component manager.
	void CheckCollision()
	{
		for (auto& component : mInternalComponents)
		{
			for (auto& component2 : mInternalComponents)
			{
				if (component.first != component2.first)
				{
					component.second.Check(&component2.second);
				}
			}
		}
	}


	
	void Parent(ECSPtr ecs) { mParentECS = ecs; }


	ECSPtr ParentECS() override { return mParentECS; }
	


	//! This tells us what kind of components a manager holds.
	std::string ManagedTypeName() const override { return T::TypeName(); }

	

private:

	//std::unordered_map <EntityID, size_t> mID_Map;

	//std::vector<T> mInternalComponents;

	std::unordered_map<EntityID, T> mInternalComponents;

	ECSPtr mParentECS;

	//friend class Sprite;
};
