//------------------------------------------------------------------------------
//
// File Name:	FLCameraController.cpp
// Author(s):	Cyrus Bozorgzad 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#pragma once
#include "stdafx.h"
#include "FLCameraController.h"
#include "FLEngine.h"
#include "FLSceneManager.h"
#include "ECS.h"
#include "CameraHandler.h"
#include "ComponentManager.h"
#include "FLEventList.h"


void FLCameraController::Init()
{
	Action<int>& pausedEvent = EventList::PauseGameEvent();
	if (pausedEvent.HasCallback("PauseCamera") == false)
	{
		pausedEvent.SubscribeMember(FLCameraController, PauseCamera, "PauseCamera");
	}

	Action<int>& resumeEvent = EventList::ResumeGameEvent();
	if (resumeEvent.HasCallback("ResumeCamera") == false)
	{
		resumeEvent.SubscribeMember(FLCameraController, ResumeCamera, "ResumeCamera");
	}
}

void FLCameraController::InitCameras()
{
	if (Time::IsFrozen())
	{
		Camera* camera = GetCamera("editor");
		if (!camera)
		{
			Camera* camera = new Camera();
			AddCamera("editor", camera);

		}
	}
	else
	{
		Scene* scene = FLEngine::Instance().Get<FLSceneManager>()->GetScene("Main Game");
		if (scene)
		{
			ECS* ecs = scene->GetECS();
			if (ecs)
			{
				if (ecs->ComponentManagerExists<CameraHandler>())
				{
					for (auto& cameraHandler : ecs->GetComponentManager<CameraHandler>().GetComponents())
					{
						Camera* camera = &cameraHandler.second.GetCamera();
						AddCamera("default", camera);
						mainCam = camera;
					}
				}
			}
		}
		else
		{
			Camera* camera = new Camera();
			if (camera)
			{
				camera->SetZoomXY(1.0f, 1.0f);
				camera->SetTranslationXY(0.0f, 0.0f);
				AddCamera("other", camera);
				mainCam = camera;
			}
		}

		// Re-subscribes to pausing
		Action<int>& pausedEvent = EventList::PauseGameEvent();
		if (pausedEvent.HasCallback("PauseCamera") == false)
		{
			pausedEvent.SubscribeMember(FLCameraController, PauseCamera, "PauseCamera");
		}

		Action<int>& resumeEvent = EventList::ResumeGameEvent();
		if (resumeEvent.HasCallback("ResumeCamera") == false)
		{
			resumeEvent.SubscribeMember(FLCameraController, ResumeCamera, "ResumeCamera");
		}
	}
}

void FLCameraController::Update()
{
	if (Time::IsFrozen())
		mainCam = GetCamera("editor");
	else if (GetCamera("default"))
		mainCam = GetCamera("default");
	else if (GetCamera("other"))
		mainCam = GetCamera("other");

}

void FLCameraController::Shutdown()
{
	mCameras.clear();

	EventList::PauseGameEvent().Unsubscribe("PauseCamera");
	EventList::ResumeGameEvent().Unsubscribe("ResumeCamera");
}

void FLCameraController::AddCamera(std::string name, glm::vec2 translation, float rotation, glm::vec2 zoom)
{
	Camera* newCamera = new Camera(translation, rotation, zoom);
	mCameras.emplace_back(std::pair(std::string(name), newCamera));
}

void FLCameraController::AddCamera(std::string name, Camera* camera)
{
	mCameras.emplace_back(std::pair(std::string(name), camera));
}

Camera* FLCameraController::GetCamera(std::string name)
{
	for (std::pair camera : mCameras)
	{
		if (camera.first == name)
		{
			return camera.second;
		}
	}
	return nullptr;
}

void FLCameraController::PauseCamera(int placeholder)
{
	mPausedPosition = mainCam->GetTranslationVec3();
	mainCam->SetTranslationVec3(glm::vec3(0, 0, 0));
}

void FLCameraController::ResumeCamera(int placeholder)
{
	mainCam->SetTranslationVec3(mPausedPosition);
}

