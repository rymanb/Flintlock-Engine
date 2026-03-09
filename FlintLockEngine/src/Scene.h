//------------------------------------------------------------------------------
//
// File Name:	Scene.h
// Author(s):	Ryman Barnett 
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
#include "Core.h"
#include "Module.h"
#include "Component.h"
#include "Transform.h"
#include "Stream.h"
#include "ECS.h"
#include "ECSArchetype.h"
#include "Vector.h"


//******************************************************************************//
// Class		  																//
//******************************************************************************//

class FL_API Scene
{
public:

	bool active = 0; // is the scene active
	bool main_game = 0;

	Scene();
	~Scene();

	void AddName(const std::string& sceneN);

	std::string GetName();

	ECS* GetECS();
	ECSArchetype* GetArchetypeECS();
	int SceneSerialize(bool temp = false);
	int SceneDeserialize(const std::string& path, bool temp = false); // read a scene from file
	
	static EntityID ReadObject(rapidjson::Value& list, ECS* mInternalECS, ECSArchetype* mArchetypeECS, std::string defaultName = "None");


	ECS* mInternalECS;

	ECSArchetype* mArchetypeECS;

	std::string name;

private:
	//GameObjectManager* objManager; // each scene has its own object manager


	friend class ImGuiPannel;
	friend class FLSceneManager;
};

class Writer
{
public:
	Writer(ECS* ecs, ECSArchetype* arch) : mInternalECS(ecs), mArchetypeECS(arch) {}

	template <typename T>
	void Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer, EntityID id, EntityID arch = 0)
	{
		T& obj = mInternalECS->GetComponentFrommanager<T>(id);
		T* Aobj = nullptr;

		if ( arch != 0 && mArchetypeECS->ArchetypeECSHasComponent<T>(mInternalECS->EManager().OriginalArchetype(id)))
		{
			
			Aobj = &mArchetypeECS->GetComponentFrommanager<T>(arch);
		}

		if (arch == 0 || mArchetypeECS == nullptr || !Aobj ||  obj != *Aobj)
		{
			obj.Write(writer);
		}
	}

	void WriteComponents(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer, EntityID id, const EntityComponents& components, EntityID arch = 0);

private:
	ECS* mInternalECS;
	ECSArchetype* mArchetypeECS;
};