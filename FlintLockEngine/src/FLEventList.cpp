//------------------------------------------------------------------------------
//
// File Name:	FLEventList.cpp
// Author(s):   Riley Durbin
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

//******************************************************************************//
// Includes																        //
//******************************************************************************//
#include "stdafx.h"
#include "FLEventList.h"
#include "FLSceneManager.h"
#include "FLEngine.h"
#include "ImGuiPannel.h"
#include "SceneViewPannel.h"

#include "FLMenuManager.h"

// Win audio (probably should tranfer to subscribing by audio event), and temporary audio stopping
#include "Audio.h"
#include <../AK/SoundEngine/Common/AkSoundEngine.h>                // Sound engine
#include <../Win32/AkFilePackageLowLevelIOBlocking.h>                   // Sample low-level I/O implementation
#include "BehaviourBackgroundAudio.h"

// testing hiding cursor
#include "Windows.h"
// Declarations

void ResetScenes(int placeholder);

// Member functions

void StopGame(int placeholder);

void WinGame(int placeholder);
void StartMainGame(int placeholder);

void RoomStart(int placeholder);
void RoomFinish(int placeholder);

void LevelFinish(int placeholder);


void EventList::Init()
{
	restartMainGame.Subscribe(ResetScenes, "ResetScenes");
	stopMainGame.Subscribe(StopGame, "StopGame");
	playerWinEvent.Subscribe(WinGame, "WinGame");
	startMainGame.Subscribe(StartMainGame, "StartMainGame");
	roomStart.Subscribe(RoomStart, "RoomStart");
	roomFinish.Subscribe(RoomFinish, "RoomFinish");
	levelFinish.Subscribe(LevelFinish, "LevelFinish");
}

void EventList::Shutdown()
{
	restartMainGame.Unsubscribe("ResetScenes");
	stopMainGame.Unsubscribe("StopGame");
	playerWinEvent.Unsubscribe("WinGame");
	startMainGame.Unsubscribe("StartMainGame");
	roomStart.Unsubscribe("RoomStart");
	roomFinish.Unsubscribe("RoomFinish");
	levelFinish.Unsubscribe("LevelFinish");
}


// Local functions
void ResetScenes(int placeholder)
{
	FLSceneManager* manager = FLEngine::Instance().Get<FLSceneManager>();

	//FLEngine::IEngine::Get<FLSceneManager>()->Instance();

	//FLSceneManager* manager = FLEngine::Instance().Get<IEngine>()->Get<FLSceneManager>()->Instance();
	std::vector<std::string> scNames;
	// detatch all scripts

	scNames.push_back("Main Game");
	scNames.push_back("InGame UI");
	scNames.push_back("Background");
	for (int i = 0; i < scNames.size(); i++)
	{
		Scene* scene = manager->GetScene(scNames[i]);
		int index = manager->GetSceneIndex(scNames[i]);

		if (scene && index >= 0)
		{

			scene->mInternalECS->Shutdown();
			// Detaches each script
			for (auto& ent : scene->mInternalECS->mEntityManager.ID()) // Entities in main scene
			{
				if (scene->mInternalECS->HasComponent<Script>(ent.first))
				{
					scene->mInternalECS->GetComponentFrommanager<Script>(ent.first).Detatch();
				}
			}


			delete scene;

			// Creates a fresh scene using saved name
			scene = new Scene();
			scene->name = scNames[i];
			manager->AddSceneAtIndex(scene, index);

			scene->SceneDeserialize(scene->name, false); // Re-reads scene

			//scene->mInternalECS->Init();

			
			// init cameras
			FLEngine::Instance().Get<FLCameraController>()->InitCameras();
		}
	}

	std::vector<Scene*>& scList = manager->GetSceneList();

	// Inits each scene
	for (int i = 0; i < scList.size(); ++i)
	{
		scList[i]->mInternalECS->Init();
	}



	FLSceneManager* scManager = FLEngine::Instance().Get<FLSceneManager>();

	// Activates other scenes
	//FLEngine::Instance().Get<FLSceneManager>()->activateScene("Main Game");
	//FLEngine::Instance().Get<FLSceneManager>()->activateScene("InGame UI");
	//FLEngine::Instance().Get<FLSceneManager>()->activateScene("Background");

	////FLEngine::Instance().Get<FLCameraController>()->GetMainCamera()->SetTranslationXY(0, 0);
	//FLEngine::Instance().Get<FLSceneManager>()->deactivateScene("Main Menu");

	//// Deativates win scene
	//FLEngine::Instance().Get<FLSceneManager>()->deactivateScene("Glory Screen");

	// Stops all audio, should only have generic GO's still playing
	AK::SoundEngine::PostEvent("STOP_ALL", FLSound::UniversalGOID());
	AK::SoundEngine::PostEvent("STOP_ALL", FLSound::UniversalListener());
}

void StopGame(int placeholder)
{
	// Closes game if not in editor, returns to editor otherwise
	if (!FLEngine::editor)
	{
		GLFWwindow* window = glfwGetCurrentContext();
		glfwSetWindowShouldClose(window, true);
	}
	else
	{
		FLSceneManager* manager = FLEngine::Instance().Get<FLSceneManager>();

		//FLEngine::IEngine::Get<FLSceneManager>()->Instance();
		Time::ResetDeltaTime();
		Time::Freeze(); // Stops time, and must be done before camera init
		
		// Shows cursor (game should default to having the cursor off, but when it switches to editor, which uses the cursor, needs to turn it on)
		ShowCursor(true);

		// detatch all scripts

		//std::vector<Scene*>& scList = manager->GetSceneList();
		//for (int i = scList.size() - 1; i >= 0; i--)
		//{
		//	scList[i]->mInternalECS->Shutdown();

		//	// Detaches each script
		//	for (auto& ent : scList[i]->mInternalECS->mEntityManager.ID()) // Entities in main scene
		//	{
		//		if (scList[i]->mInternalECS->HasComponent<Script>(ent.first))
		//		{
		//			scList[i]->mInternalECS->GetComponentFrommanager<Script>(ent.first).Detatch();
		//		}
		//	}

		//	std::string scName = scList[i]->name;

		//	delete scList[i];

		//	// Creates a fresh scene using saved name

		//	scList[i] = new Scene();
		//	scList[i]->name = scName;

		//	scList[i]->SceneDeserialize(scList[i]->name, false); // Re-reads scene

		//	scList[i]->mInternalECS->Init();


		//	// Init camera
		//	FLEngine::Instance().Get<FLCameraController>()->InitCameras();

		//}

		//// Inits each scene
		//for (int i = 0; i < scList.size(); ++i)
		//{
		//	scList[i]->mInternalECS->Init();
		//}
		
		// Trying the new way
		manager->FirstScene();

		// Set editor cam RILEY NOTE: Keep an eye on this one, it's quite the getter. Make sure it still works
		Camera* camera = FLEngine::Instance().Get<FLCameraController>()->GetCamera("editor");
		if (camera)
		{
			ImGuiLayer* layer = FLEngine::Instance().Get<FLSys>()->GetGuiLayer();
			if (layer)
			{
				layer->mPannel->GetSceneViewPannel()->SetEditorCam(camera);
			}
		}
		else
		{
			ImGuiLayer* layer = FLEngine::Instance().Get<FLSys>()->GetGuiLayer();
			if (layer)
			{
				FLEngine::Instance().Get<FLCameraController>()->InitCameras();

				//layer->mPannel->GetSceneViewPannel()->SetEditorCam(camera);
			}
				//editorCam = FLEngine::Instance().Get<FLCameraController>()->GetCamera("editor");
		}


		FLMenuManager* menuManager = FLEngine::Instance().Get<FLMenuManager>();
		menuManager->Init();

		// Stops all audio, should only have generic GO's still playing
		AK::SoundEngine::PostEvent("STOP_ALL", FLSound::UniversalGOID());
		AK::SoundEngine::PostEvent("STOP_ALL", FLSound::UniversalListener());
	}

	
}


void WinGame(int placeholder)
{
	FLSceneManager* scManager = FLEngine::Instance().Get<FLSceneManager>();

	//// Deactivates other scenes
	//FLEngine::Instance().Get<FLSceneManager>()->deactivateScene("Main Game");
	//FLEngine::Instance().Get<FLSceneManager>()->deactivateScene("Main Menu");
	//FLEngine::Instance().Get<FLSceneManager>()->deactivateScene("InGame UI");
	//FLEngine::Instance().Get<FLSceneManager>()->deactivateScene("Background");

	//FLEngine::Instance().Get<FLCameraController>()->GetMainCamera()->SetTranslationXY(0, 0);

	//// Activates win scene
	//FLEngine::Instance().Get<FLSceneManager>()->activateScene("Glory Screen");
	AK::SoundEngine::PostEvent("PLAY_STINGER_VICTORY", FLSound::UniversalGOID());
	scManager->SwitchScene("Glory Screen");
}



void StartMainGame(int placeholder)
{
	// RILEY NOTE: Temporary hardcoded track stop until I fix multiple event subscribing/ unsubscribing
	// Gets Audio component of BGM
	ECS* mainMenuEcs = FLEngine::Instance().Get<FLSceneManager>()->GetScene("Main Menu")->GetECS();
	EntityID menuBGM = mainMenuEcs->EManager().GetIDByName("MainMenuMusic");
	if (mainMenuEcs->HasComponent<Audio>(menuBGM))
	{
		// Manually pauses BGM audio
		Audio& au = mainMenuEcs->GetComponentFrommanager<Audio>(menuBGM);
		AK::SoundEngine::PostEvent("PAUSE_ALL", au.GO_ID());
	}


	// Switching scenes
	FLSceneManager* scManager = FLEngine::Instance().Get<FLSceneManager>();

	//// Activates other scenes
	//FLEngine::Instance().Get<FLSceneManager>()->activateScene("Main Game");
	//FLEngine::Instance().Get<FLSceneManager>()->activateScene("InGame UI");
	//FLEngine::Instance().Get<FLSceneManager>()->activateScene("Background");

	////FLEngine::Instance().Get<FLCameraController>()->GetMainCamera()->SetTranslationXY(0, 0);
	//FLEngine::Instance().Get<FLSceneManager>()->deactivateScene("Main Menu");

	//// Deativates win scene
	//FLEngine::Instance().Get<FLSceneManager>()->deactivateScene("Glory Screen");

	scManager->NextScene();
}

void RoomFinish(int placeholder)
{

}
void RoomStart(int z)
{
	// RILEY NOTE: Temporary hardcoded track stop until I fix multiple event subscribing/ unsubscribing
	// Gets Audio component of BGM
	//ECS* mainGameEcs = FLEngine::Instance().Get<FLSceneManager>()->GetScene("Main Game")->GetECS();
	//EntityID gameBGM = mainGameEcs->EManager().GetIDByName("BGM");
	//if (mainGameEcs->HasComponent<Audio>(gameBGM) &&  mainGameEcs->HasComponent<BehaviourBackgroundAudio>(gameBGM))
	//{
	//	// Manually plays BGM, and stops ambience
	//	Audio& au = mainGameEcs->GetComponentFrommanager<Audio>(gameBGM);
	//	BehaviourBackgroundAudio& beh = mainGameEcs->GetComponentFrommanager<BehaviourBackgroundAudio>(gameBGM);

	//	AK::SoundEngine::PostEvent("PLAY_LOOP_BGM", au.GO_ID());
	//	AK::SoundEngine::PostEvent("STOP_AMBIENCE", au.GO_ID());
	//}
}

void LevelFinish(int placeholder)
{
	FLSceneManager* scManager = FLEngine::Instance().Get<FLSceneManager>();
	//if (scManager->GetCurrent() == "Boss Level") // Special win event if boss level
	//{
	//	EventList::PlayerWinEvent().Invoke(1);
	//}
	//else
	//{
		// RILEY NOTE: Currently set to always win for playtesting
		//EventList::PlayerWinEvent().Invoke(1);
		//scManager->SwitchScene("Glory Screen");

	//}
	// Stops all audio, should only have generic GO's still playing
	AK::SoundEngine::PostEvent("STOP_ALL", FLSound::UniversalGOID());
	AK::SoundEngine::PostEvent("STOP_ALL", FLSound::UniversalListener());
	FLSound::PostEvent("PLAY_STINGER_VICTORY");
	scManager->NextScene();

}

//******************************************************************************//
// Public Variables															    //
//******************************************************************************//

//******************************************************************************//
// Function Declarations												        //
//******************************************************************************//