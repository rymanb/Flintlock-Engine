//------------------------------------------------------------------------------
//
// File Name:	ECS.cpp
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
#include "ECS.h"
#include "Stream.h"
#include "Entity.h"
#include "Collider.h"
#include "Tag.h"
#include <omp.h>
#include "FLComponentFactory.h"
#include "FLGraphics.h"

//-------components----------
#include "Transform.h"
#include "Sprite.h"



#include "BehaviourBackgroundAudio.h"
#include "BehaviourSpeaker.h"


#include "Physics.h"
#include "Script.h"

#include "Animation.h"
#include "Audio.h"
#include "Collider.h"
#include "Children.h"
#include "CameraHandler.h"
#include "Owner.h"

#include "Script.h"
#include "BehaviourCamera.h"

#include "AmmoPool.h"
#include "ShieldPool.h"
#include "HealthPool.h"
#include "Tileset.h"

#include "Tilemap.h"

#include "StubBehaviour.h"

#include "ColliderHurt.h"
#include "ColliderEnvironment.h"


//******************************************************************************//
// Public Variables															    //
//******************************************************************************//

//******************************************************************************//
// Function Declarations												        //
//******************************************************************************//

ECS::ECS()
{
	mPool.Start();
}

ECS::~ECS()
{
	mPool.Stop();
}



void ECS::Read(EntityPtr entity, rapidjson::Value& obj)
{
	// Make sure it is an object array
	if (obj.IsArray())
	{
		// Read the components
		for (rapidjson::SizeType i = 0; i < obj.Size(); i++)
		{
			// Check object type to read
			if (obj[i].IsObject()) {
				std::string type = obj[i]["type"].GetString();
				rapidjson::Value& component = obj[i];

				FLComponentFactory* factory =  FLEngine::Instance().Get<FLComponentFactory>();

				if (factory->Has(type))
				{
					Component& newComponent = factory->Create(type, *entity);

					newComponent.Read(component);
					mEntityManager.Add(entity->ID(), entity->Name(), type);

					Trace::log("Added: " + (std::string)newComponent.Name() + "to entity with ID " + std::to_string((int)entity->ID()) + ", " + entity->Name());
				}
			}
		}
	}
}


std::vector<ComponentPtr> ECS::GetAnEntitiesComponents(EntityID entityId)
{
	EntityComponents list = mEntityManager.Components(entityId);
	std::vector<ComponentPtr> mComponentsWithSameID;

	for (std::string_view component : list)
	{

		ComponentPtr comp = GetComponent(component, entityId);

		mComponentsWithSameID.push_back(comp);

	}
	return mComponentsWithSameID;
}


ComponentPtr ECS::GetComponent(std::string_view component, EntityID id)
{
	for (int i = 0; i < mComponentManagers.size(); i++)
	{
		if (mComponentManagers[i]->ManagedTypeName() == component)
		{
			ComponentPtr comp =  &mComponentManagers[i]->Get(id);

			return comp;
		}
	}

	return NULL;
}



void ECS::RemoveComponentFrommanager(EntityID entityId, std::string_view components)
{
	for (std::string_view component : mEntityManager.Components(entityId))
	{
		if (!components.empty())
		{
			if (component == components)
			{
				for (int i = 0; i < mComponentManagers.size(); i++)
				{
					if (mComponentManagers[i]->ManagedTypeName() == component)
					{
						mComponentManagers[i]->Destroy(entityId);

						mEntityManager.RemoveComponentFromList(entityId, component);
					}
				}
			}
		}
		else
		{
			for (int i = 0; i < mComponentManagers.size(); i++)
			{
				if (mComponentManagers[i]->ManagedTypeName() == component)
				{
					mComponentManagers[i]->Destroy(entityId);

					mEntityManager.RemoveComponentFromList(entityId, component);
					break;
				}
			}
		}
	}
}

void ECS::RemoveAllComponentsExceptParticleEmitterProAdvancedUltraDoNotCallUnlessYouAReSUUPerCOOUL(EntityID id, std::string_view comp)
{
	queue.push([this, id, comp]()
		{
			std::vector<ComponentPtr> components = GetAnEntitiesComponents(id);
			for (auto& component : components)
			{
				
				if (component->Name() == comp.data() || component->Name() == Transform::TypeName())
				{
					if (component->Name() == ParticleEmitter::TypeName())
					{
						ParticleEmitter& pe = (ParticleEmitter&)*component;
						pe.DestroyOnEmpty();
					}

					continue;
				}

				component->Shutdown();
				RemoveComponentFrommanager(id, component->Name());
				component = nullptr;
			}


			if (components.size() == 0)
			{
				std::function<void()> func = std::bind(&ECS::DestroyEntity, this, id);
				Queue(func);
			}
		});
	

}

void ECS::Queue(std::function<void()> f)
{
	queue.push(f);
}





void ECS::RemoveEntityfromManager(EntityID entityId)
{
	//this-> // RILEY NOTE: Right here for shutting down an entity before destruction

	this->mEntityManager.Destroy(entityId);
}


void ECS::DestroyEntity(EntityID entityId)
{
	// Shuts down entity

	std::vector<ComponentPtr> componentList = GetAnEntitiesComponents(entityId);
	for (ComponentPtr component : componentList)
	{
		if (component->Manager()->HasShutdownFunction())
		{
			component->Shutdown();
		}
	}

	this->RemoveComponentFrommanager(entityId, "");

	this->RemoveEntityfromManager(entityId);
}

void ECS::SetToDestroyEntity(EntityID id, bool destroy)
{
	if (!HasComponent<ParticleEmitter>(id))
	{
		mEntityManager.IntiateDestruction(id, destroy);
	}
	else if (destroy)
	{

		//mEntityManager.IntiateDestruction(id, destroy);
		RemoveAllComponentsExceptParticleEmitterProAdvancedUltraDoNotCallUnlessYouAReSUUPerCOOUL(id, "ParticleEmitter");

	}
}

void ECS::Update()
{
	while (!queue.empty())
	{
		queue.top()();
		queue.pop(); // RILEY NOTE: Sometimes breaks here //ANTHON NOTE: It do be breaking here fr tho
	}
	
	for (auto& id : mEntityManager.ID())
	{
		if (EntityIsDestroyed(id.first))
		{
			DestroyEntity(id.first);
		}
	}
	for (int i = 0; i < mComponentManagers.size(); i++)
	{
		if (mComponentManagers[i]->HasUpdateFunction())
		{
			mComponentManagers[i]->Update();
		}
	}
}

// Check collisions between all objects held by the game object manager.
void ECS::CheckCollisions(void) {

	//Hurts
	if (ComponentManagerExists<ColliderHurt>())
	{
		ComponentManager<ColliderHurt>& manager = GetComponentManager<ColliderHurt>();

		manager.CheckCollision();
	}

	//Bodies
	if (ComponentManagerExists<Collider>())
	{
		ComponentManager<Collider>& manager = GetComponentManager<Collider>();

		manager.CheckCollision();
	}	
	
	//Evironnement
	if (ComponentManagerExists<ColliderEnvironment>())
	{
		ComponentManager<ColliderEnvironment>& manager = GetComponentManager<ColliderEnvironment>();

		manager.CheckMapCollision();
	}

	//if (ComponentManagerExists<ColliderEnvironment>())
	//{
	//	ComponentManager<ColliderEnvironment>& manager = GetComponentManager<ColliderEnvironment>();

	//	manager.CheckCollision();
	//}


}

void ECS::Draw()
{
	for (int i = 0; i < mComponentManagers.size(); i++)
	{
		if (mComponentManagers[i]->HasDrawFuntion())
		{
			if (mComponentManagers[i]->ManagedTypeName() == "Collider" || 
				mComponentManagers[i]->ManagedTypeName() == "ColliderHurt" ||
				mComponentManagers[i]->ManagedTypeName() == "ColliderEnvironment")
			{
				if (FLEngine::Instance().Get<FLGfx>()->DebugDrawEnabled()) mComponentManagers[i]->Draw();
			}
			else
				mComponentManagers[i]->Draw();
		}
	}
}

void ECS::Init()
{
	for (int i = 0; i < mComponentManagers.size(); i++)
	{
		if (mComponentManagers[i]->HasInitFunction())
		{
			mComponentManagers[i]->Init();
		}
	}
}

void ECS::Shutdown()
{
	for (int i = 0; i < mComponentManagers.size(); i++)
	{
		if (mComponentManagers[i]->HasShutdownFunction())
		{
			mComponentManagers[i]->Shutdown();
		}
	}
}

bool ECS::EntityIsDestroyed(EntityID id)
{
	return mEntityManager.IsDestroyed(id);
}

bool ECS::EntityIsActive(EntityID id)
{
	return mEntityManager.IsActive(id);
}

void ECS::SetEntityState(EntityID id, bool state)
{
	mEntityManager.SetEntityState(id, state);
}


void ECS::CloneEntity(EntityID id, std::string_view name, ECS& archetypeEcs, EntityID archetypeID)
{
	EntityComponents components = archetypeEcs.mEntityManager.Components(archetypeID);
	FLComponentFactory* factory = FLEngine::Instance().Get<FLComponentFactory>();
	Entity entity(id, this);

	for (const auto component : components)
	{
		IComponentManager* archetypeManager = archetypeEcs.GetIComponentManager(component);

		if (factory->Has(component))
		{
			Component& newComponent = factory->Create(component, entity);
			
			IComponentManager* manager = GetIComponentManager(component);

			manager->Clone(*archetypeManager, archetypeID, id);

			mEntityManager.Add(id, (std::string)name, component);
		
	

			if (manager->ManagedTypeName() == "Children")
			{
				ComponentManager<Owner>& OwnerManager = GetOrCreateComponentManager<Owner>();
				ComponentManager<Children>* newManager = (ComponentManager<Children>*)manager;
				Children& clone = newManager->Get(id);
			
		/*		Owner* owner;*/

				ECSArchetype* arch = archetypeEcs.ParentScene()->GetArchetypeECS();

				std::vector<EntityID> oldIds = clone.ChildrenID();

				clone.ResetChildren();
				for (EntityID originaChildID : oldIds)
				{
					for (auto originaId : arch->mOriginaID)
					{
						if (originaId.second == originaChildID)
						{
							for (auto name : this->mEntityManager.EntityList())
							{
								if (name.second == originaId.first)
								{
									SetToDestroyEntity(name.first, true);
									break;
								}
							}
						
							Entity child = FLEntityFactory::Build(this, originaId.first);

							Owner& owner = child.Parent()->AddComponentTomanager<Owner>(child.ID());
							owner.OwnerID(id);
							clone.UpdateChildren(child.ID());
							mEntityManager.Add(child.ID(), child.Name(), owner.TypeName());
							break;
						}
						else
						{
							if (originaId.second == archetypeID)
							{

								SetToDestroyEntity(originaChildID, true);

								std::string  name = EManager().OriginalArchetype(originaChildID);
								Entity child = FLEntityFactory::Build(this, name);

								Owner& owner = child.Parent()->AddComponentTomanager<Owner>(child.ID());
								owner.OwnerID(id);
								clone.UpdateChildren(child.ID());
								mEntityManager.Add(child.ID(), child.Name(), owner.TypeName());
								break;
							}
						}
					}
			
				}
			}

		}
	}
}


IComponentManager* ECS::GetIComponentManager(std::string_view type) const
{

	for (int i = 0; i < mComponentManagers.size(); i++)
	{
		if (mComponentManagers[i]->ManagedTypeName() == type)
		{
			return mComponentManagers[i];
		}
	}

	return NULL;
}
