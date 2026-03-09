//------------------------------------------------------------------------------
//
// File Name:	Scene.cpp
// Author(s):	Ryman Barnett 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

//******************************************************************************//
// Include		  																//
//******************************************************************************//
#include "stdafx.h"
#include "Scene.h"
#include "Entity.h"
#include "FLEntityFactory.h"
#include "rapidjson/prettywriter.h"
#include <cstdio>
#include <filesystem>

#include "Sprite.h"


#include "BehaviourBackgroundAudio.h"
#include "Physics.h"
#include "Script.h"
#include "Animation.h"
#include <thread>
#include <algorithm>
#include <chrono>
#include <execution>
#include <mutex>
#include<omp.h>
#include <thread>
#include "Tag.h"
#include "HealthPool.h"
#include "AmmoPool.h"
#include "ShieldPool.h"
#include "Owner.h"

#include "CameraHandler.h"
#include "Tilemap.h"
#include "Collider.h"
#include "Children.h"
#include "FLComponentFactory.h"



//******************************************************************************//
// Public variables																//
//******************************************************************************//

inline Scene::Scene() : name()
{
	mInternalECS = new ECS;
	mInternalECS->mParentScene = this;
	mArchetypeECS = new ECSArchetype;
	mArchetypeECS->SetParent(this);
}

inline Scene::~Scene()
{
	for (auto ent : mInternalECS->mComponentManagers)
	{
		delete ent;
	}
	
	FLEngine::Instance().Get<FLCameraController>()->Shutdown();

	delete mInternalECS;
	delete mArchetypeECS;
}

inline void Scene::AddName(const std::string& sceneN)
{
	name = sceneN;
}

inline std::string Scene::GetName()
{
	return name;
}

inline ECS* Scene::GetECS()
{
	return mInternalECS;
}

inline ECSArchetype* Scene::GetArchetypeECS()
{
	return mArchetypeECS;
}

void Writer::WriteComponents(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer, EntityID id, const EntityComponents& components, EntityID arch)
{
	for (auto component : components)
	{
		FLEngine::Instance().Get<FLComponentFactory>()->write(component, this, writer, id, arch);
	}
}

int Scene::SceneSerialize(bool temp)
{
	std::string fileP;
	if (!temp)
	{
		fileP = std::string("./Data/Scenes/Layers/") + name + std::string(".fls");
	}
	else
	{
		fileP = std::string("./Data/Scenes/Layers/temp") + name + std::string(".fls");
	}

	Stream file;
	file.OpenTruc(fileP);

	rapidjson::StringBuffer sb;
	rapidjson::PrettyWriter<rapidjson::StringBuffer> writer(sb);

	writer.StartObject();

	//writer.Key("active");
	//writer.Int(active);

	writer.Key("list");
	writer.StartArray();


	std::unordered_map< EntityID, EntityComponents> ids = mInternalECS->mEntityManager.ID();

	for (auto id : ids)
	{
		if ((!mInternalECS->HasComponent<Tag>(id.first) || !mInternalECS->GetComponentFrommanager<Tag>(id.first).HasTag("NoSave")))
		{
			Archetype name = (mInternalECS->EManager().OriginalArchetype(id.first));
			EntityID arch = 0;
			if (mArchetypeECS->Has(name))
			{
				arch = mArchetypeECS->OriginalID(name);
			}

			if (mInternalECS->HasComponent<Owner>(id.first))
			{
				continue;
			}


			writer.StartObject();
			writer.Key("name");
			writer.String(mInternalECS->mEntityManager.Names(id.first).c_str());


			if (arch != 0)
			{
				writer.Key("archetype");
				writer.String(name.c_str());
			}


			writer.Key("components");
			writer.StartArray();



			EntityComponents components = id.second;

			Writer proxy(mInternalECS, mArchetypeECS);
			proxy.WriteComponents(writer, id.first, components, arch);


			writer.EndArray();

			writer.EndObject();
		}
		
	}

	writer.EndArray();

	writer.EndObject();

	file.WriteToken(sb.GetString());

	file.Close();

	return 0;

}

int Scene::SceneDeserialize(const std::string& path, bool temp)
{

	name = path;

	// Create path to file
	std::string fileP;
	Stream file;
	
	if (!temp)
	{
		fileP = std::string("./Data/Scenes/Layers/") + name + std::string(".fls");
	}
	else
	{
		fileP = std::string("./Data/Scenes/Layers/temp") + name + std::string(".fls");
	}

	// Open file

	file.Open(fileP);

	// Open it as a Json document
	rapidjson::Document doc;
	rapidjson::IStreamWrapper is(*file.File());

	// Parse it into Document
	doc.ParseStream(is);

	// Make sure file is open
	if (file.File()->is_open())
	{
		// And no parse errors
		if (!doc.HasParseError())
		{
			//active = doc["active"].GetInt(); // Is the scene active

			if (doc.HasMember("list"))
			{
				rapidjson::Value& list = doc["list"];  // Object array

				// Make sure it read an array
				if (list.IsArray())
				{
					// multi thread objects
					const auto processor_count = std::thread::hardware_concurrency();
					//#pragma omp parallel num_threads (1)
					{

						int size = list.Size();
						// read each object
						//#pragma omp for schedule(static)
						for (int i = 0; i < size; i++)
						{
							ReadObject(list[i], mInternalECS, mArchetypeECS);
						}

						//#pragma omp barrier 
					}
				}
			}

			file.Close();
		}
		else
		{
			//scene json parse error
			file.Close();
			assert(false);
		}
		file.Close();
		if (temp)
		{
			remove(fileP.c_str());
		}
	}

	//SceneSerialize();

	return 1;
}

EntityID Scene::ReadObject(rapidjson::Value& list, ECS* mInternalECS, ECSArchetype* mArchetypeECS, std::string defaultName)
{

	// Read it into object using template
	std::string name;
	if (list.HasMember("name"))
	{
		rapidjson::GenericMemberIterator itr = list.FindMember("name");
		rapidjson::Value& v = itr->value;
		name = v.GetString();
	}
	else
	{
		name = defaultName;
	}


	Entity newObj = FLEntityFactory::Create(mInternalECS, name);

	std::string archetype;
	if (list.HasMember("archetype"))
	{
		rapidjson::GenericMemberIterator itr = list.FindMember("archetype");
		rapidjson::Value& v = itr->value;
		archetype = v.GetString();
		newObj.Read(mInternalECS, mArchetypeECS, archetype);
	}
	if (list.HasMember("components"))
	{
		rapidjson::Value& components = list["components"];
		mInternalECS->Read(&newObj, components);
	}
	return newObj.ID();
}
//******************************************************************************//
// Private Functions		  													//
//******************************************************************************//



//******************************************************************************//
// Public Functions		  														//
//******************************************************************************//
