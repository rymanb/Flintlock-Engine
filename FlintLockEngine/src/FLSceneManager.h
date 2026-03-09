//------------------------------------------------------------------------------
//
// File Name:	FLSceneManager.h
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
#include "Scene.h"
#include "ImGuiLayer.h"

//******************************************************************************//
// Class		  																//
//******************************************************************************//

template class FL_API std::vector<Scene*>;

extern glm::vec2 p1t;
extern glm::vec2 p2t;
extern glm::vec2 p3t;
extern glm::vec2 p4t;
extern float thickness;
extern bool tangent;
extern bool draw;

class FL_API FLSceneManager : public Module
{
public:

	// Virts for running state
	void Init() override;
	void Update() override;
	void Shutdown() override;

	// Used the unload function to unsubscribe, because shutdown is called multiple times
	void Unload() override;

	virtual ~FLSceneManager() = default;
	static FLSceneManager* Instance();

	static std::string_view Name() { return "SceneManager"; }

	void activateScene(std::string sceneN);

	void deactivateScene(std::string sceneN);

	// pausing the game
	void PauseLayers(int placeHolder);

	void ResumePausedLayers(int placeHolder);

	//void activateLayer(std::string layerName, std::string sceneName = "");

	void LoadScene(std::string sceneN = "");

	void SwitchScene(std::string sceneN, bool temp = false, float delay = -1);
	void RestartScene();
	void NextScene();
	void PreviousScene();
	
	void FirstScene();

	std::tuple<EntityID, ECS*> GetPlayer();

	void LoadLayers(std::string sceneN);
	
	void AddScene(Scene* newScene);

	void RemoveScene(std::string name);

	void AddSceneAtIndex(Scene* newScene, unsigned int index); // For restarting a scene

	Scene* GetScene(std::string sceneN);

	std::vector<Scene*>& GetSceneList();

	int GetSceneIndex(std::string sceneN);

	Scene* GetSceneWithCamera();

	void moveUp(std::string name);

	void moveDown(std::string name);

	void SerializePaths();

	bool& Restart() { return restart; }

	bool& Stop() { return stop; }

	bool SceneIsMainGame(std::string name);

	void NewScene(std::string name);

	std::string GetCurrent() { return currentLayer; }

	bool SceneHasMainGame();
	
	
	friend class ImGuiPannel;

private:
	static FLSceneManager* mInstance;

	std::vector<Scene*> layerList;

	std::vector<std::string> layerPaths = {};

	std::vector<std::string> sceneNames = {};

	std::string currentLayer = "";

	bool resetScene = false;

	bool restart;

	bool stop;

	bool switchScene;
	bool tempScene;
	
	std::string sceneToSwitchTo;
	std::string previousScene;

	float sceneSwitchDelay;

	std::vector<std::string> pausedLayers;

#pragma region Helpers
	void UpdateSceneSwitchDelay();
#pragma endregion

	friend ImGuiLayer;
	friend class ComponentViews;
	friend Script;
	friend class SceneViewPannel;
	friend class SceneHierarchyPannel;

	friend struct Check;
	
};