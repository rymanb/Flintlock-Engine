//------------------------------------------------------------------------------
//
// File Name:	SceneHierarchyPannel.h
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
#include "SceneViewPannel.h"



class SceneHierarchyPannel
{
public:
	SceneHierarchyPannel(ImGuiPannel* parent);

	void Render();
	void drawLayerTree(Scene* scene);

	void drawSceneTree();

	void Reset() { currItem = ""; pannel->elayer = nullptr; pannel->currentLayer = ""; pannel->sceneView->SetEditorCam(nullptr);  }
	
private:
	ImGuiPannel* pannel;

	std::string currItem = "";
	
	std::string currScenePkg = "";


	std::string sceneRename = "";
	bool sceneActive = 0;


};