//------------------------------------------------------------------------------
//
// File Name:	ComponentManager.h
// Author(s):	Anthon Reid 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#pragma once
//******************************************************************************//
// Include		  																//
//******************************************************************************//
#include "stdafx.h"
#include "IComponentManager.h"
#include "Component.h"
#include <unordered_map>
#include <map>
#include "FLTime.h"
#include "Trace.h"

typedef class ECS* ECSPtr;

typedef enum class RidgidBody RidgidBody;

typedef class Collider* ColliderPtr;

typedef class Transform Transform;
typedef class Owner Owner;
typedef class Children Children;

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
		if (!mInternalComponents.count(component.ID()))
		{
			mInternalComponents.emplace(component.ID(), component);
		}
	}

	void Add(Component& component)
	{
		if (!mInternalComponents.count(component.ID()))
		{
			mInternalComponents.emplace(component.ID(), component);
		}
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

	const T& Get(EntityID id) const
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
			mInternalComponents.emplace(id, T(id));
			mInternalComponents.at(id).ParentManager(this);


			if (&T::Update && &T::Update != &Component::Update)
			{
				HasUpdate = true;
			}
			if (&T::Draw && &T::Draw != &Component::Draw)
			{
				HasDraw = true;
			}
			if (&T::Init && &T::Init != &Component::Init)
			{
				HasInit = true;
			}
			if (&T::Shutdown && &T::Shutdown != &Component::Shutdown)
			{
				HasShutdown = true;
			}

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
			if (!mParentECS->EntityIsDestroyed(component.first) && mParentECS->EntityIsActive(component.first))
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
			if (!mParentECS->EntityIsDestroyed(component.first) && mParentECS->EntityIsActive(component.first))
			{
				component.second.Draw();
			}
		}
	}

	//! This checks every components in a component manager.
	void CheckCollision()
	{

		std::vector<std::pair<EntityID, T>> colliders(mInternalComponents.begin(), mInternalComponents.end());

		std::sort(colliders.begin(), colliders.end(), ColliderSorter());

		for (auto component1 = colliders.begin(); component1 != colliders.end(); ++component1)
		{
			if (mParentECS->EntityIsActive(component1->first))
			{
				if (component1->second.IsActive())
				{
					if (component1->second.RidgidbodyType() == RidgidBody::cDynamic)
					{
						for (auto component2 = std::next(component1, 1); component2 != colliders.end(); ++component2)
						{
							if (mParentECS->EntityIsActive(component2->first))
							{
								if (component2->second.IsActive())
								{
									if (component1->first != component2->first)
									{
										if (!mParentECS->EntityIsDestroyed(component1->first))
										{
											mInternalComponents.at(component1->first).Check(&mInternalComponents.at(component2->first));
										}
									}
								}
							}
						}
					}
					else
					{
						break;
					}

				}
			}
		}

		colliders.clear();
	}

	void CheckMapCollision()
	{

		std::vector<std::pair<EntityID, T>> colliders(mInternalComponents.begin(), mInternalComponents.end());

		std::sort(colliders.begin(), colliders.end(), ColliderSorter());
		mParentECS->Thread().resetJobCount();
		int queued = 0;
		for (auto component1 = colliders.begin(); component1 != colliders.end(); ++component1)
		{
			if (mParentECS->EntityIsActive(component1->first))
			{
				if (component1->second.IsActive())
				{
					if (component1->second.RidgidbodyType() == RidgidBody::cDynamic)
					{
						std::function<void(void)>func = std::bind(&T::CheckMapCollision, mInternalComponents.at(component1->first));
						//mInternalComponents.at(component1->first).CheckMapCollision();
						mParentECS->Thread().QueueJob(func);
						queued++;
					}
					else
					{
						break;
					}
				}
			}
		}

		while (mParentECS->Thread().busy() || mParentECS->Thread().isPoolBusy()){}



		
	}

	//! This updates every components in a component manager..
	void Init(/*float dt*/)
	{
		for (auto& component : mInternalComponents)
		{
			if (!mParentECS->EntityIsDestroyed(component.first))
			{
				component.second.Init();
			}
		}
	}

	//! This draws every components in a component manager.
	void Shutdown()
	{
		for (auto& component : mInternalComponents)
		{
			if (!mParentECS->EntityIsDestroyed(component.first))
			{
				component.second.Shutdown();
			}
		}
	}



	std::unordered_map<EntityID, T>& GetComponents() { return mInternalComponents; }

	
	void Parent(ECSPtr ecs) { mParentECS = ecs; }


	ECSPtr ParentECS() override { return mParentECS; }
	


	//! This tells us what kind of components a manager holds.
	std::string_view ManagedTypeName() const override { return T::TypeName(); }



	bool HasUpdateFunction() const override { return HasUpdate; };

	bool HasDrawFuntion()const override { return HasDraw; };


	bool HasInitFunction() const override { return HasInit; };

	bool HasShutdownFunction()const override { return HasShutdown; };



    void Clone(const IComponentManager& archetype, EntityID archetypeID, EntityID id)
	{
		const ComponentManager<T>& newManager = (const ComponentManager<T>&)archetype;

		const T& originalComponent = newManager.Get(archetypeID);


		T& clone = Get(id);

		clone = originalComponent;

		clone.SetParentID(id);

		clone.ParentManager(this);

		Trace::log("Cloned: " + (std::string)clone.TypeName() + "from Archetype of ID" + std::to_string((int)id));

	}

	bool Has(EntityID id) 
	{
		auto component = mInternalComponents.find(id);
		if (component != mInternalComponents.end())
		{
			return true;
		}

		return false;
	}

	

private:

	//std::unordered_map <EntityID, size_t> mID_Map;

	//std::vector<T> mInternalComponents;

	std::unordered_map<EntityID, T> mInternalComponents;

	bool HasDraw;

	bool HasUpdate;

	bool HasInit;

	bool HasShutdown;

	ECSPtr mParentECS;

	//friend class Sprite;

	struct ColliderSorter
	{
		bool operator()(auto left, auto right)const
		{
			return left.second.RidgidbodyType() > right.second.RidgidbodyType();
		}
	};

	struct SpriteSorter
	{
		bool operator()(auto left, auto right)const
		{
			return left.second.ParentHas<Transform>().Translation()._y > right.second.ParentHas<Transform>().Translation()._y;
		}
	};

};
