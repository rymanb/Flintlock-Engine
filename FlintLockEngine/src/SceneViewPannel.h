//------------------------------------------------------------------------------
//
// File Name:	SceneViewPannel.h
// Author(s):	Ryman Barnett 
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
#include "ImGuiPannel.h"



class SceneViewPannel
{
public:
	SceneViewPannel(ImGuiPannel* parent);
	~SceneViewPannel();
	void Render();
	void controlCamera();
	// Getters and setters
	void SetEditorCam(Camera* cam) { editorCam = cam; }

	void SceneControls();

	void stop();
	
private:
	ImGuiPannel* pannel;
	Camera* editorCam;

	bool compiling = false;

	Texture* playButton;
	Texture* stopButton;
	Texture* fullScreenButton;
	Texture* historyButton;
	Texture* dragButton;
	Texture* transformButton;
	Texture* resizeButton;
	Texture* rotateButton;

	Texture* workButton;
	Texture* flyButton;

	int gizmoType = -1;

	static bool flyMode;

	std::string startScene = "";


	friend void scroll_callback(GLFWwindow* window, double xoffset, double yoffset);
	friend class FLSys;
};