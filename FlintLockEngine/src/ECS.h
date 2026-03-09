#pragma once
//------------------------------------------------------------------------------
//
// File Name:	ECS.h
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
#include "EntityManager.h"
#include "Component.h"
#include "ComponentManager.h"
#include "IComponentManager.h"
#include "FLCameraController.h"
#include <omp.h>
#include "ThreadPool.h"
#include <stack>


//******************************************************************************//
// Definitions  														        //
//******************************************************************************//

typedef class Entity Entity, * EntityPtr;
typedef class Scene* ScenePtr;

//******************************************************************************//
// Public constants														        //
//******************************************************************************//

//******************************************************************************//
// Public structures													        //
//******************************************************************************//


//! This is the overseeing ECS class which each scene will hold
//! it houses an templated component manager, an entitymanager
//!  and a vector that can be used to pull an entities componets in one list.
class FL_API ECS
{
public:
	ECS();
	~ECS();

	//! This adds a component to its manager type
	//! \params EntityID entityID : the id of the parent entity
	template<typename T>
	T& AddComponentTomanager(EntityID entityId)
	{
		ComponentManager<T>& manager = GetOrCreateComponentManager<T>();
		return manager.Create(entityId);
	}

	//! This adds a component to its manager type
	//! \params EntityID entityID : the id of the parent entity
	template<typename T>
	void AddComponentTomanager(const T& component)
	{
		ComponentManager<T>& manager = GetOrCreateComponentManager<T>();
		manager.Add(component);
	}

	//! This gets a component from its manager type
	//! \params EntityID entityID : the id of the parent entity
	template<typename T>
	T& GetComponentFrommanager(EntityID entityId)
	{
		ComponentManager<T>& manager = GetOrCreateComponentManager<T>();
		return manager.Get(entityId);
	}

	//! This reads in from a file to create game objects
	//! \params EntityPtr entity : pointer to the entity that needs to be modified
	//! \params rapidjson::Document& stream: file from which the info will be read
	void Read(EntityPtr entity, rapidjson::Value& obj);


	//! This destroys an entities attached components to a manager.
	//! \params EntityPtr entity : pointer to the entity that needs to be modified
	void RemoveComponentFrommanager(EntityID entityId, std::string_view component);

	void RemoveAllComponentsExceptParticleEmitterProAdvancedUltraDoNotCallUnlessYouAReSUUPerCOOUL(EntityID ent, std::string_view comp);
	
	void Queue(std::function<void()>);

	//! This destroys an entity and removes it from the manager.
	//! \params EntityPtr entity : pointer to the entity that needs to be modified
	void RemoveEntityfromManager(EntityID entityId);

	//! This destroys an entity and removes its attached components to a manager.
	//! \params EntityPtr entity : pointer to the entity that needs to be modified
	void DestroyEntity(EntityID entityId);

	//! This grabs all the components attached to an entity and puts them in a vector
	//! \params EntityID entityID : the id of the entity in question
	std::vector<ComponentPtr> GetAnEntitiesComponents(EntityID entityId);

	//! This updates every components in a component manager.
	void Update();

	//! This draws every components in a component manager.
	void Draw();

	//! This updates every components in a component manager.
	void Init();

	//! This draws every components in a component manager.
	void Shutdown();

	EntityManager& EManager() { return mEntityManager; }

	bool EntityIsDestroyed(EntityID id);
	bool EntityIsActive(EntityID id);

	void SetToDestroyEntity(EntityID id, bool destroy);


	ScenePtr ParentScene() { return mParentScene; }

	void SetParent(ScenePtr parent) { mParentScene = parent; }

	void SetEntityState(EntityID id, bool active);

	void CheckCollisions(void);

	ComponentPtr GetComponent(std::string_view, EntityID id);

	void CloneEntity(EntityID id, std::string_view name, ECS& achetypeEcs, EntityID archetypeID);

	template<typename T>
	bool HasComponent(EntityID id) 
	{
		if (ComponentManagerExists<T>())
		{
			ComponentManager<T>* newManager = &GetComponentManager<T>();

			return newManager->Has(id);
		}

		return false;
	}

	template<typename T>
	bool ComponentManagerExists() const
	{
		for (auto* manager : mComponentManagers)
		{
			if (manager->ManagedTypeName() == T::TypeName())
			{
				return true;
			}
		}

		return false;
	}
	
	IComponentManager* GetIComponentManager(std::string_view type) const;


	//! This fetches a component's manager.
	template<typename T>
	ComponentManager<T>& GetComponentManager() 
	{
		ComponentManager<T>* newManager = NULL;
		for (auto* manager : mComponentManagers)
		{
			if (manager->ManagedTypeName() == T::TypeName())
			{
				newManager = (ComponentManager<T>*)manager;
				return *newManager;
			}
		}
		assert(false);
		return *newManager;
	}


	ThreadPool& Thread() { return mPool; }

private:
	ThreadPool mPool;

	std::vector<IComponentManager*> mComponentManagers;

	std::stack<std::function<void()> > queue;

	EntityManager mEntityManager;

	ScenePtr mParentScene;

	//! This fetches a component's manager. If it doesnt exist it creates one
	template<typename T>
	ComponentManager<T>& GetOrCreateComponentManager()
	{
		for (auto* manager : mComponentManagers)
		{
			if (manager)
			{
				if (manager->ManagedTypeName() == T::TypeName())
				{
					ComponentManager<T>* newManager = (ComponentManager<T>*)manager;
					return *newManager;
				}
			}
		}
		ComponentManager<T>* newManager = new ComponentManager<T>();
		newManager->Parent(this);
		mComponentManagers.push_back(newManager);
		return *newManager;

	}




	template<typename T>
	void AddComponentToVector(EntityID entityId, std::vector<ComponentPtr>* ComponentsWithSameID)
	{
		for (int i = 0; i < mComponentManagers.size(); i++)
		{
			ComponentManager<T>* newManager = (ComponentManager<T>*)mComponentManagers[i];

			if (newManager->ManagedTypeName() == T::TypeName())
			{
				T* component = &newManager->Get(entityId);

				if (component)
				{
					ComponentsWithSameID->push_back(component);
				}
			}
		}
	}



	template<typename T>
	friend class ComponentManager;

	friend class ImGuiPannel;
	friend class Scene;
	friend class ECSArchetype;
	friend class Entity;
	friend class FLCameraController;
	friend class FLEntityFactory;
	friend class ObjectComponentPannel;
	friend class FLSceneManager;
	friend class SceneViewPannel;
	friend class FLSceneManager;
	friend void ResetScenes(int placeholder);
	friend void StopGame(int placeholder);

	friend struct Check;
};