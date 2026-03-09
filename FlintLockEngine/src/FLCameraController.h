//------------------------------------------------------------------------------
//
// File Name: FLCameraController.h
// Author(s):	Cyrus Bozorgzad 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#pragma once
#include "stdafx.h"
#include "Core.h"
#include "Module.h"
#include "Camera.h"

// Stub Class
class FL_API FLCameraController : public Module
{
public:
	void Init();
	void InitCameras();
	void Update();
	void Shutdown();

	static std::string_view Name() { return "FLCameraController"; }

	void AddCamera(std::string name, glm::vec2 translation, float rotation, glm::vec2 zoom);
	void AddCamera(std::string name, Camera* camera);

	Camera* GetCamera(std::string name);

	Camera* GetMainCamera()
	{
		return mainCam;
	}

	void PauseCamera(int placeholder);
	void ResumeCamera(int placeholder);

private:
	std::vector<std::pair<std::string, Camera*>> mCameras;
	Camera* mainCam;

	glm::vec3 mPausedPosition = { 0,0,0 };
};