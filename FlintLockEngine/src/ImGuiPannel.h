//------------------------------------------------------------------------------
//
// File Name:	ImguiPannel.h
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
#include "ContentBrowser.h"
#include "Scene.h"
#include "Entity.h"
#include "ECS.h"
#include "Mesh.h"
#include "Animator.h"
#include "ParticleEditor.h"

#include "Texture.h"
#include <ImGui/imgui_internal.h>

typedef class ObjectComponentPannel* ObjectComponentPannelPtr;
typedef class ContentBrowserPannel* ContentBrowserPannelPtr;
typedef class SceneViewPannel* SceneViewPannelPtr;
typedef class SceneHierarchyPannel* SceneHierarchyPannelPtr;


typedef struct Branch Branch;
typedef std::pair<std::function<void()>, std::string> ActionPair;

class FL_API ImGuiPannel
{
public:

	ImGuiPannel(unsigned fb);
	~ImGuiPannel();
	void Init(IEngine* engine);
	void Pannel();

	SceneViewPannelPtr GetSceneViewPannel() { return sceneView; }



	std::string consoleOut = "";
	bool showParticleEditor = false;

private:
	IEngine* mParent;
	ObjectComponentPannelPtr ocp;
	ContentBrowserPannelPtr contentBrowser; // file hierarchy 
	SceneViewPannelPtr sceneView;
	SceneHierarchyPannelPtr sceneHierarchy;
	ParticleEditor* particleEditor;

	void autoSave();
	void Options();
	void drawConsole();

	void resetButtonColor(); // resets button collor
	void setButtonColor(ImVec4 color); // set button color for every button after until reset

	
	unsigned cfb = 0;
	
	bool optionsOpen = false;
	float autoSaveT = 0;
	std::stringstream buffer;

	EntityID object;
	
	std::string currentScene = "";
	std::string currentLayer = "";
	Scene* elayer = nullptr;
	
	ECS* mInternalECS = nullptr;
	ECSArchetype* mArchetypeECS = nullptr;



	friend class ImGuiLayer;
	friend class ComponentViews;
	friend class ObjectComponentPannel;
	friend class SceneViewPannel;
	friend class SceneHierarchyPannel;
	friend class FLSys;
	friend class FLSceneManager;
	friend class ParticleEditor;

};

const ImGuiPayload* BeginDrapDropTargetWindow(const char* payload_type);