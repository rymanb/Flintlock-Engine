//------------------------------------------------------------------------------
//
// File Name:	FLEntityFactory.cpp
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
#include "FLEntityFactory.h"
#include "Stream.h"
#include "Transform.h"
#include "ECS.h"
#include "FLEngine.h"
#include "FLSceneManager.h"
#include "Scene.h"



//******************************************************************************//
// Public Variables															    //
//******************************************************************************//

//******************************************************************************//
// Function Declarations												        //
//******************************************************************************//

void FLEntityFactory::RegisterArchetype(std::string sceneName, std::string archetypeName)
{
	ECSArchetype* ecs = FLEngine::Instance().Get<FLSceneManager>()->GetScene(sceneName)->GetArchetypeECS();

	mRegisteredArchetype.emplace(archetypeName, sceneName);

	Entity newArchetype = FLEntityFactory::Create(ecs, archetypeName);

	// Create path to file
	std::string path = std::string("./Data/Objects/") + archetypeName + std::string(".json");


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

			ecs->Read(&newArchetype, list);
#pragma omp critical
			{
				ecs->Add(newArchetype.ID(), archetypeName, ecs->mEntityManager.Components(newArchetype.ID()));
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

void FLEntityFactory::Init()
{
	if (GetParent()->Get<FLSceneManager>()->SceneHasMainGame())
	{
		//RegisterArchetype("Main Game", "EnvironmentImpact");
		//RegisterArchetype("Main Game", "DamageExplosion");
		//RegisterArchetype("Main Game", "ShieldExplosion");
		//RegisterArchetype("Main Game", "EnemyImpact");
		//RegisterArchetype("Main Game", "ShieldAbsorb");
		//RegisterArchetype("Main Game", "PlayerBullet");
		//RegisterArchetype("Main Game", "EnemyBullet");
		//RegisterArchetype("Main Game", "SlowExplosion");
		//RegisterArchetype("Main Game", "SlowExplosion");
		//RegisterArchetype("Main Game", "AmmoPickup");
		//RegisterArchetype("Main Game", "RangedEnemy");
		//RegisterArchetype("Main Game", "FlyingEnemy");
		//RegisterArchetype("Main Game", "ExitDoor");
		RegisterArchetype("InGame UI", "ReloadCursor");
		RegisterArchetype("InGame UI", "ReloadCircle");
		//RegisterArchetype("InGame UI", "ReloadPass");
		//RegisterArchetype("InGame UI", "ReloadSuccess");
		//RegisterArchetype("InGame UI", "ReloadSuccess");
		//RegisterArchetype("InGame UI", "ReloadFailure");

		std::string path = "./Data/Objects/";
		std::filesystem::path p(path);
		for (auto& entry : std::filesystem::directory_iterator(p))
		{
			std::string fileName = entry.path().filename().string();
			// Remove .json
			fileName = fileName.substr(0, fileName.size() - 5);

			if (fileName.find("Tilemap") == std::string::npos)
			{
				if (fileName == "ReloadCursor" || fileName == "ReloadCircle")
				{
					continue;
				}
				if (fileName.find("Reload") != std::string::npos || fileName.find("UI_") != std::string::npos)
				{
					RegisterArchetype("InGame UI", fileName);
					continue;
				}
				RegisterArchetype("Main Game", fileName);
			}
			
		}


		mInitialized = true;
	}

}

void FLEntityFactory::Shutdown()
{
	mInitialized = false;
}

// Creates a blank entity, with the given name (doesn't read or init)
Entity FLEntityFactory::Create(ECS* ecs, std::string objectName)
{
	EntityID entityID = ecs->mEntityManager.Create();

	Entity entity(entityID, ecs);

	entity.Name() = objectName;

	return entity;
}


// Creates an entity clone of the given archetype (does read and init)
Entity FLEntityFactory::Build(ECS* ecs, std::string_view archetype)
{

		Entity entity = Create(ecs, (std::string)archetype);
		if (archetype != "")
		{
			ECSArchetype* archetypeEcs = ecs->mParentScene->mArchetypeECS;

			entity.Read(ecs, archetypeEcs, (std::string)archetype);

			// Init each component
			entity.Init();

			entity.Parent()->SetToDestroyEntity(entity.ID(), false);
		
		}


		return entity;
}

Entity FLEntityFactory::Build(ECS* ecs, std::string_view archetype, std::string_view name)
{

	Entity entity = Create(ecs, (std::string)name);
	if (archetype != "")
	{
		ECSArchetype* archetypeEcs = ecs->mParentScene->mArchetypeECS;

		entity.Read(ecs, archetypeEcs, (std::string)archetype);

		// Init each component
		entity.Init();

		entity.Parent()->SetToDestroyEntity(entity.ID(), false);

	}
	return entity;
}


Entity FLEntityFactory::SpawnArchetype(std::string_view archetype)
{
	ECS* ecs = FLEngine::Instance().Get<FLSceneManager>()->GetScene(mRegisteredArchetype.at((std::string)archetype))->GetECS();

	Entity entity = Build(ecs, (std::string)archetype);

	return entity;
}





