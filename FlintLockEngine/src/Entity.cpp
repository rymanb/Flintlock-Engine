//------------------------------------------------------------------------------
//
// File Name:	Entity.cpp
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
#include "Entity.h"

#include "ECS.h"
#include "Stream.h"
#include "Entity.h"
#include "FLEntityFactory.h"

#include "Transform.h"
#include "Sprite.h"

#include "BehaviourBackgroundAudio.h"
#include "Physics.h"
#include "Script.h"
#include "Animation.h"
#include "Component.h"
//******************************************************************************//
// Public Variables															    //
//******************************************************************************//

//******************************************************************************//
// Function Declarations												        //
//******************************************************************************//



void Entity::Read(ECS* ecs, ECSArchetype* ecsArch, std::string archeTypeName)
{

	if (!ecsArch->Has(archeTypeName))
	{
		Entity entity = FLEntityFactory::Create(ecsArch, archeTypeName);

		// Create path to file
		std::string path = std::string("./Data/Objects/") + archeTypeName + std::string(".json");


		// Open file
		Stream file;
		file.Open(path);

		// Open it as a Json document
		rapidjson::Document doc;
		rapidjson::IStreamWrapper is(*file.File());

		// Parse it into Document
		doc.ParseStream(is);

		// Make sure file is open
		if (file.File()->is_open())
		{
			// And no parse errors && it is a gameobject file
			if (!doc.HasParseError() && doc.HasMember("components"))
			{
				rapidjson::Value& list = doc["components"];
				// Read it into object

				ecsArch->Read(&entity, list);
				{
					ecsArch->Add(entity.ID(), archeTypeName, ecsArch->mEntityManager.Components(entity.ID()));
				}
				file.Close();
			}
			else
			{
				Trace::log("Could not Open file in path:" + path);
				//parse error
				assert(false);
			}

			file.Close();
		}
	}

	EntityID originalID = ecsArch->OriginalID(archeTypeName);
	ecs->CloneEntity(ID(),Name(), *ecsArch, originalID);

	ecs->EManager().AddArchtype(ID(), archeTypeName);
}

// initializes each component in the entity
void Entity::Init()
{
	std::vector<ComponentPtr> componentList = Parent()->GetAnEntitiesComponents(ID());
	for (ComponentPtr component : componentList)
	{
		if (component->Manager()->HasInitFunction())
		{
			component->Init();
		}
	}
}

// NOTE: This may be able to be used, but at least at the time of this message, this code is just copied into destroy entity, because you can't get an entity to call this from
void Entity::Shutdown()
{
	std::vector<ComponentPtr> componentList = Parent()->GetAnEntitiesComponents(ID());
	for (ComponentPtr component : componentList)
	{
		if (component->Manager()->HasShutdownFunction())
		{
			component->Shutdown();
		}
	}
}
