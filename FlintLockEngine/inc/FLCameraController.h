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
	void Update();
	void Shutdown() {}

	static std::string Name() { return "FLCameraController"; }

	void AddCamera(std::string name, glm::vec2 translation, float rotation, glm::vec2 zoom);
	Camera* GetCamera(std::string name);
private:
	std::vector<std::pair<std::string, Camera*>> mCameras;
};