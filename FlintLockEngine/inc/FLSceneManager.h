#pragma once

//******************************************************************************//
// Include		  																//
//******************************************************************************//
#include "stdafx.h"
#include "Core.h"
#include "Module.h"
#include "Scene.h"
#include "ImGuiLayer.h"

//******************************************************************************//
// Class		  																//
//******************************************************************************//

template class FL_API std::vector<Scene*>;

class FL_API FLSceneManager : public Module
{
public:

	// Virts for running state
	void Init() override;
	void Update() override;
	void Shutdown() override;

	virtual ~FLSceneManager() = default;
	static FLSceneManager* Instance()
	{
		if (mInstance == nullptr)
		{
			mInstance = new FLSceneManager;
		}

		return mInstance;
	}

	static std::string Name() { return "SceneManager"; }


	void activateScene(std::string sceneN)
	{
		for (auto* scene : sceneList)
		{
			if (scene->name == sceneN)
			{
				scene->active = true;
			}
		}
	}

	void deactivateScene(std::string sceneN)
	{
		for (auto* scene : sceneList)
		{
			if (scene->name == sceneN)
			{
				scene->active = false;
			}
		}
	}

	
	void AddScene(Scene* newScene)
	{
		sceneList.push_back(newScene);
	}

	Scene* GetScene(std::string sceneN)
	{
		for (auto* scene : sceneList)
		{
			if (scene->name == sceneN)
			{
				return scene;
			}
		}

		return nullptr;
	}

	void moveUp(std::string name)
	{
		for (int i = 0; i < sceneList.size(); ++i)
		{
			if (sceneList[i]->name == name)
			{
				if (i != 0)
				{
					Scene* temp = sceneList[i];
					sceneList[i] = sceneList[i - 1];
					sceneList[i - 1] = temp;
				}

				break;
			}
		}
	}

	void moveDown(std::string name)
	{
		for (int i = 0; i < sceneList.size(); ++i)
		{
			if (sceneList[i]->name == name)
			{
				if (i != sceneList.size() - 1)
				{
					Scene* temp = sceneList[i];
					sceneList[i] = sceneList[i + 1];
					sceneList[i + 1] = temp;
				}

				break;
			}
		}
	}

	void SerializePaths();
	
	friend class ImGuiPannel;

private:
	static FLSceneManager* mInstance;

	std::vector<Scene*> sceneList;

	std::vector<std::string> scenePaths = {};

	friend ImGuiLayer;

};