#pragma once

//******************************************************************************//
// Include		  																//
//******************************************************************************//
#include "stdafx.h"
#include "Core.h"
#include "Module.h"
#include "FLGameObjectManager.h"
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

	Scene() : name("")
	{
		mInternalECS = new ECS;
		mInternalECS->mParentScene = this;
		mArchetypeECS = new ECSArchetype;
		mArchetypeECS->SetParent(this);
	}
	~Scene()
	{

	}

	void AddName(std::string sceneN)
	{
		name = sceneN;
	}

	std::string GetName()
	{
		return name;
	}

	ECS* GetECS()
	{
		return mInternalECS;
	}
	ECSArchetype* GetArchetypeECS()
	{
		return mArchetypeECS;
	}
	int SceneSerialize(bool temp = false);
	int SceneDeserialize(std::string path, bool temp = false); // read a scene from file
	
	static EntityID ReadObject(rapidjson::Value& list, ECS* mInternalECS, ECSArchetype* mArchetypeECS);


	friend class FLSceneManager;

private:
	//GameObjectManager* objManager; // each scene has its own object manager

	ECS*  mInternalECS;

	ECSArchetype* mArchetypeECS;

	std::string name;

	friend class ImGuiPannel;
};