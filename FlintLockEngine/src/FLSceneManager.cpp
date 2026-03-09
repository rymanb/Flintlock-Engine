//------------------------------------------------------------------------------
//
// File Name:	FLSceneManager.cpp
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
#include "FLSceneManager.h"
#include "rapidjson/prettywriter.h"
#include "FLEngine.h"
#include "FLGraphics.h"
#include "FLRenderer.h"
#include "CameraHandler.h"
#include <thread>
#include "Scene.h"
#include <omp.h>
#include "BezierCurve.h"
#include "FLEventList.h"
#include "EntityManager.h"
#include "FLNavigationMesh.h"
#include "FLEvent.h" // Subscribing/ unsubscribing to pause event
#include "FLEventList.h" // Pause game event
//******************************************************************************//
// Public variables																//
//******************************************************************************//

FLSceneManager* FLSceneManager::mInstance = nullptr;
bool renderScene = false;


//******************************************************************************//
// Private Functions		  													//
//******************************************************************************//



//******************************************************************************//
// Public Functions		  														//
//******************************************************************************//

void FLSceneManager::Init()
{
	restart = false;

	stop = false;

	sceneSwitchDelay = -1.0;

	{
		// Create path to file
		std::string fileP = std::string("./Data/Scenes/") + std::string("paths") + std::string(".json");

		// Open file
		std::ifstream file(fileP);

		// Open it as a Json document
		rapidjson::Document doc;
		rapidjson::IStreamWrapper is(file);

		// Parse it into Document
		doc.ParseStream(is);

		// Make sure file is open
		if (file.is_open())
		{
			// And no parse errors
			if (!doc.HasParseError())
			{
				rapidjson::Value& list = doc["list"];  // Object array

				for (rapidjson::SizeType i = 0; i < list.Size(); i++)
				{
					sceneNames.push_back(list[i]["path"].GetString());
				}
			}
		}

		file.close();
	}

	
	// Pause event
	EventList::PauseGameEvent().SubscribeMember(FLSceneManager, PauseLayers, "PauseSceneLayers");
	// Resume event
	EventList::ResumeGameEvent().SubscribeMember(FLSceneManager, ResumePausedLayers, "ResumeSceneLayers");

	// Init each scene in path list and read its objects

	LoadLayers(sceneNames[0]);
	GetParent()->Get<FLCameraController>()->InitCameras();
}

// Looks for the player in the current scene
// If found, returns it's entity ID, and parent ECS
// If player is not found, returns ID of 0, ECS as NULL
std::tuple<EntityID, ECS*> FLSceneManager::GetPlayer()
{
	for (auto& scene : layerList)
	{
		if (scene->main_game)
		{
			auto player = scene->mInternalECS->mEntityManager.GetIDByName("PlayerParent");
			return std::make_tuple(player, scene->mInternalECS);

		}
	}

	// Player was not found, returns ID of 0, nullptr for ECS
	return std::make_tuple(EntityID(0), nullptr);
}

void FLSceneManager::LoadLayers(std::string sceneN)
{
	
	currentLayer = sceneN;

	ImGuiLayer* layer = GetParent()->Get<FLSys>()->GetGuiLayer();
	if (layer)
	{
		layer->mPannel->currentScene = sceneN;
	}
	
	// Create path to file
	std::string fileP = std::string("./Data/Scenes/ScenePkg/") + sceneN + std::string(".scene");

	// Open file
	std::ifstream file(fileP);

	// Open it as a Json document
	rapidjson::Document doc;
	rapidjson::IStreamWrapper is(file);

	// Parse it into Document
	doc.ParseStream(is);

	// Make sure file is open
	if (file.is_open())
	{
		// And no parse errors
		if (!doc.HasParseError())
		{
			rapidjson::Value& list = doc["list"];  // Object array

			for (rapidjson::SizeType i = 0; i < list.Size(); i++)
			{
				layerPaths.push_back(list[i]["path"].GetString());
				
				Scene* newScene = new Scene;
				newScene->name = layerPaths[i];
				layerList.push_back(newScene);

				newScene->active = list[i]["active"].GetInt();
				if (list[i].HasMember("main game"))
				{
					newScene->main_game = list[i]["main game"].GetInt();
				}
			}
		}
	}

	file.close();
	
	for (int i = 0; i < layerPaths.size(); ++i)
	{
		layerList[i]->SceneDeserialize(layerPaths[i], tempScene);

		FLEngine::Instance().Get<FLCameraController>()->InitCameras();
	}
	for (int i = 0; i < layerPaths.size(); ++i)
	{
		layerList[i]->mInternalECS->Init();
	}

	auto* layerP =FLEngine::Instance().Get<FLSys>()->GetGuiLayer();
	if (layerP)
	{
		bool found = false;
		for (int i = 0; i < layerList.size(); ++i)
		{
			if (layerList[i]->name == layerP->mPannel->currentLayer)
			{
				layerP->mPannel->elayer = layerList[i];
				found = true;
				break;
			}
		}

		if (!found)
		{
			layerP->mPannel->elayer = nullptr;
			layerP->mPannel->currentLayer = "";
		}
	}

}

void FLSceneManager::Update()
{
	// Update and draw each object per scene#
	//const auto processor_count = std::thread::hardware_concurrency();
	FLEngine::Instance().Get<FLGfx>()->BeginRender();
	//#pragma omp parallel for num_threads (1)
	if (restart && !stop) // Only restrts if not also stopping
	{
		EventList::RestartMainGameEvent().Invoke(1);
		restart = false;
	}
	if (stop) // Will overtake the restart bool
	{
		EventList::StopMainGameEvent().Invoke(1);
		stop = false;
		restart = false;
	}

	for (auto& scene : layerList)
	{
		for (auto& obj : scene->mInternalECS->mEntityManager.mInternalEntities)
		{
			if (scene->mInternalECS->HasComponent<Script>(obj.first))
			{
				scene->mInternalECS->GetComponentFrommanager<Script>(obj.first).UpdateS();
			}
		}
		
		if (scene->active == true)
		{
			scene->mInternalECS->Update();
			if (!Time::IsFrozen())
			{
				scene->mInternalECS->CheckCollisions();
			}
			scene->mInternalECS->Draw();
		}
	}

	if (GetParent()->Get<FLNavigationMesh>())
		GetParent()->Get<FLNavigationMesh>()->Draw();

	FLEngine::Instance().Get<FLGfx>()->EndRender();

	// Debug scene switch
	if (Input::KeyPressed(GLFW_KEY_F7))
	{
		NextScene();
	}

	static int passes = 6;

	RenderSettings& rs = FLEngine::Instance().Get<FLGfx>()->GetRenderSettings();
	if (sceneSwitchDelay < 0) // commented out scene delay
	{

		if (switchScene && (currentLayer == "Load Screen" || resetScene) && passes == 5)
		{
			if (rs.alpha == 1)
			{
				if (!resetScene)
					rs.alpha = 0;

				LoadScene();
				resetScene = false;
				switchScene = false;
			}
		}
		else if (switchScene && passes < 5)
		{
			passes++;
		}
		else if (switchScene)
		{

			if (rs.alpha > 0)
			{
				rs.alpha -= 3 * Time::EditorDt();
			}
			else
			{
				rs.alpha = 1;
				if (!resetScene)
				{

					LoadScene("Load Screen");
					FLEngine::Instance().Get<FLGfx>()->ResumeLighting(true);
				}
				passes = 0;
			}
		}
		else
		{
			if (rs.alpha < 1)
			{
				if (Time::EditorDt() < 0.2)
					rs.alpha +=  Time::EditorDt() / 2;

			}
			else
			{
				rs.alpha = 1;
			}


			
		}
	}
	


	UpdateSceneSwitchDelay();	
	
}



void FLSceneManager::LoadScene(std::string scene)
{
	if (scene == "")
	{
		FLNavigationMesh* nav = GetParent()->Get<FLNavigationMesh>();
		if (nav)
		{
			delete nav->GetPolymap();
			nav->GetPolymap() = nullptr;
		}
		Shutdown();
		layerList.clear();
		layerPaths.clear();

		if (sceneToSwitchTo != "")
		{
			LoadLayers(sceneToSwitchTo);

		}

		//GetParent()->Get<FLCameraController>()->Shutdown();
		//GetParent()->Get<FLCameraController>()->InitCameras();


		if ( nav && !GetParent()->Get<FLNavigationMesh>()->GetInit() || (SceneHasMainGame() && sceneToSwitchTo != previousScene))
		{
			GetParent()->Get<FLNavigationMesh>()->Shutdown();
			GetParent()->Get<FLNavigationMesh>()->Init();
		}

		if (!GetParent()->Get<FLEntityFactory>()->GetInit())
		{
			GetParent()->Get<FLEntityFactory>()->Shutdown();
			GetParent()->Get<FLEntityFactory>()->Init();
		}

		if (nav)
			GetParent()->Get<FLNavigationMesh>()->ResetInfluenceData();

		sceneToSwitchTo = "";

		tempScene = false;

		// Resub to events

	}
	else
	{
		Shutdown();
		layerList.clear();
		layerPaths.clear();
		
		LoadLayers(scene);

		// Resub to events
	}

	for (auto& scene : layerList)
	{
		if (scene->main_game)
		{
			GetParent()->Get<FLGfx>()->SetVignetteValue(15.0f);
			GetParent()->Get<FLGfx>()->SetVignetteColor(glm::vec3(0));
			
			break;
		}
		else
		{
			GetParent()->Get<FLGfx>()->SetVignetteValue(0.0f);
		}
	}
}

void FLSceneManager::SwitchScene(std::string sceneN, bool temp, float delay)
{
	sceneSwitchDelay = delay;
	sceneToSwitchTo = sceneN;
	previousScene = currentLayer;
	switchScene = true;
	tempScene = temp;
}

void FLSceneManager::RestartScene()
{
	SwitchScene(currentLayer);
	resetScene = true;
}

void FLSceneManager::NextScene()
{
	int index = 0;
	for (int i = 0; i < sceneNames.size(); ++i)
	{
		if (sceneNames[i] == currentLayer)
		{
			index = i;
			break;
		}
	}

	if (index + 1 < sceneNames.size())
	{
		SwitchScene(sceneNames[index + 1]);
	}
	else
	{
		SwitchScene(sceneNames[0]);
	}
}

void FLSceneManager::PreviousScene()
{
	int index = 0;
	for (int i = 0; i < sceneNames.size(); ++i)
	{
		if (sceneNames[i] == currentLayer)
		{
			index = i;
			break;
		}
	}

	if (index - 1 >= 0)
	{
		SwitchScene(sceneNames[index - 1]);
	}
	else
	{
		SwitchScene(sceneNames[sceneNames.size() - 1]);
	}
}

void FLSceneManager::FirstScene()
{
	SwitchScene(sceneNames[0]);
}






void FLSceneManager::Shutdown()
{
	// delete scenes
	for (auto& scene : layerList)
	{
		scene->mInternalECS->Shutdown();
		delete scene;
	}

}

void FLSceneManager::Unload()
{
	// Unsub from pause event (they fell off)
	EventList::PauseGameEvent().Unsubscribe("PauseSceneLayers");
	// Unsub from resume event (too much clickbait)
	EventList::ResumeGameEvent().Unsubscribe("ResumeSceneLayers");
}

inline FLSceneManager* FLSceneManager::Instance()
{
	if (mInstance == nullptr)
	{
		mInstance = new FLSceneManager;
	}

	return mInstance;
}

inline void FLSceneManager::activateScene(std::string sceneN)
{
	if (sceneN == "Main Game")
	{
		for (auto* scene : layerList)
		{
			if (scene->main_game == true)
			{
				scene->active = true;
			}
		}

	}
	else
	{
		for (auto* scene : layerList)
		{
			if (scene->name == sceneN)
			{
				scene->active = true;
			}
		}
	}
}

inline void FLSceneManager::deactivateScene(std::string sceneN)
{
	if (sceneN == "Main Game")
	{
		for (auto* scene : layerList)
		{
			if (scene->main_game == true)
			{
				scene->active = false;
			}
		}

	}
	else
	{
		for (auto* scene : layerList)
		{
			if (scene->name == sceneN)
			{
				scene->active = false;
			}
		}
	}
}

// Deactivates each layer, and return a vector of the names of the deactivated scenes
void FLSceneManager::PauseLayers(int placeholder)
{
	for (Scene* scene : layerList)
	{
		if (scene->active == true)
		{
			pausedLayers.push_back(scene->name);

			scene->active = false;
		}
	}
}
void FLSceneManager::ResumePausedLayers(int placeholder)
{
	for (std::string layerName : pausedLayers)
	{
		activateScene(layerName);
	}

	pausedLayers.clear();
}
//
//void FLSceneManager::activateLayer(std::string layerName, std::string sceneName)
//{
//	std::string workingScene = sceneName;
//	if (workingScene == "")
//	{
//		workingScene = GetCurrent();
//	}
//
//	for (Scene* scene : layerList)
//	{
//		if ()
//	}
//}

inline void FLSceneManager::AddScene(Scene* newScene)
{
	layerList.push_back(newScene);
}



inline void FLSceneManager::RemoveScene(std::string sceneN)
{
	for (auto* scene : layerList)
	{
		if (scene->name == sceneN)
		{

			for (auto ent : scene->mInternalECS->EManager().mInternalEntities)
			{
				if (scene->mInternalECS->HasComponent<Script>(ent.first))
				{
					scene->mInternalECS->GetComponentFrommanager<Script>(ent.first).Detatch();
				}
			}
			
			layerList.erase(std::remove(layerList.begin(), layerList.end(), scene), layerList.end());
		}
	}
}

void FLSceneManager::AddSceneAtIndex(Scene* newScene, unsigned int index)
{
	if (index < layerList.size())
	{
		layerList[index] = newScene;
	}
}

inline Scene* FLSceneManager::GetScene(std::string sceneN)
{
	if (sceneN == "Main Game")
	{
		for (auto* scene : layerList)
		{
			if (scene->main_game == true)
			{
				return scene;
			}
		}

	}
	for (auto* scene : layerList)
	{
		if (scene->name == sceneN)
		{
			return scene;
		}
	}

	return nullptr;
}

// Returns -1 if not found
inline int FLSceneManager::GetSceneIndex(std::string sceneN)
{
	for (int i = 0; i < layerList.size(); ++i)
	{
		Scene* scene = layerList[i];
		if (scene->name == sceneN)
		{
			return i;
		}
	}

	return -1; // Not found
}

inline std::vector<Scene*>& FLSceneManager::GetSceneList()
{
	return layerList;
}

inline Scene* FLSceneManager::GetSceneWithCamera()
{
	for (auto* scene : layerList)
	{
		if (scene->mInternalECS->ComponentManagerExists<CameraHandler>())
		{
			return scene;
		}
	}

	return nullptr;
}

inline void FLSceneManager::moveUp(std::string name)
{
	for (int i = 0; i < sceneNames.size(); ++i)
	{
		if (sceneNames[i] == name)
		{
			if (i != 0)
			{
				std::string temp = sceneNames[i];
				sceneNames[i] = sceneNames[i - 1];
				sceneNames[i - 1] = temp;
			}

			break;
		}
	}
}

inline void FLSceneManager::moveDown(std::string name)
{
	for (int i = 0; i < sceneNames.size(); ++i)
	{
		if (sceneNames[i] == name)
		{
			if (i != sceneNames.size() - 1)
			{
				std::string temp = sceneNames[i];
				sceneNames[i] = sceneNames[i + 1];
				sceneNames[i + 1] = temp;
			}

			break;
		}
	}
}

void FLSceneManager::SerializePaths()
{
	{
		std::string fileP = std::string("./Data/Scenes/ScenePkg/") + currentLayer + std::string(".scene");

		Stream file;
		file.OpenTruc(fileP);

		rapidjson::StringBuffer sb;
		rapidjson::PrettyWriter<rapidjson::StringBuffer> writer(sb);

		writer.StartObject();
		writer.Key("list");
		writer.StartArray();
		for (auto& scene : layerList)
		{
			writer.StartObject();

			writer.Key("path");
			writer.String(scene->GetName().c_str());

			writer.Key("active");
			writer.Int(scene->active);


			writer.Key("main game");
			writer.Int(scene->main_game);


			writer.EndObject();
		}
		writer.EndArray();
		writer.EndObject();

		file.WriteToken(sb.GetString());

		file.Close();
	}

	{
		std::string fileP = std::string("./Data/Scenes/") + "paths" + std::string(".json");

		Stream file;
		file.OpenTruc(fileP);

		rapidjson::StringBuffer sb;
		rapidjson::PrettyWriter<rapidjson::StringBuffer> writer(sb);

		writer.StartObject();
		writer.Key("list");
		writer.StartArray();
		for (auto& scene : sceneNames)
		{
			writer.StartObject();

			writer.Key("path");
			writer.String(scene.c_str());

			writer.EndObject();
		}
		writer.EndArray();
		writer.EndObject();

		file.WriteToken(sb.GetString());

		file.Close();
	}
}

bool FLSceneManager::SceneIsMainGame(std::string name)
{
	Scene* scene = GetScene(name);
	if (scene->main_game)
	{
		return true;
	}
	return false;
}

void FLSceneManager::NewScene(std::string name)
{
	std::string fileP = std::string("./Data/Scenes/ScenePkg/") + name + std::string(".scene");
	
	sceneNames.push_back(name);

	SwitchScene("");
	
	std::filesystem::copy_file("./Templates/NewScene.scene", fileP);
	
	SwitchScene(name);
	
	SerializePaths();
	
	
}

bool FLSceneManager::SceneHasMainGame()
{
	for (auto* scene : layerList)
	{
		if (scene->main_game == true)
		{
			return true;
		}
	}

	return false;
}

void FLSceneManager::UpdateSceneSwitchDelay()
{
	if (sceneSwitchDelay >= 0)
	{
		sceneSwitchDelay -= Time::DeltaTime();

		if (sceneSwitchDelay < 0)
		{
			sceneSwitchDelay = -1;
		}
	}
}

//******************************************************************************//
// Private Functions  															//
//******************************************************************************//




//******************************************************************************//
// Private Functions  															//
//******************************************************************************//

