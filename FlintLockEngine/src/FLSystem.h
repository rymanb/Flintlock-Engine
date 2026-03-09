//------------------------------------------------------------------------------
//
// File Name:	FLSystem.h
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
#include "Module.h"
#include "Core.h"
#include "ImGuiLayer.h"
#include "FLInput.h"
#include "ThreadPool.h"

//******************************************************************************//
// Class		  																//
//******************************************************************************//

//! Holds info on window
class FL_API FLSysInitInfo
{
public:

	//! Desired window width
	int				mWinWidth; 

	//! Desired window width
	int				mWinHeight;

	//! Should console be created
	int				mCreateConsole;

	//! Max framerate to support
	unsigned int	mMaxFrameRate;

	//! Window pointer
	GLFWwindow* mWindow;
};

//! Class for the FL systems
class FL_API FLSys : public Module
{
public:

	FLSys();
	void Init() {}
		//! Overide Update function
	void Update();
	//! Overide Shutdown function
	void Shutdown();

	static std::string_view Name() { return "System"; }

	int InitWindow(FLSysInitInfo* sysInfo);

	void FrameStart(); // starts a frame
	GLFWwindow* Window(); // returns the window

  bool WindowClosed();

	//! Check if the window exit
	/*!
		\return true if should exit, false if not
	*/
	bool ShouldExit()
	{
		return glfwWindowShouldClose(glfwGetCurrentContext());
	}

	//! Return or create Instance of system
	/*!
		\return static Instance of system
	*/

	void AttatchGui()
	{
		gui = new ImGuiLayer();
		gui->SetParent(GetParent());
		
	}

	std::string getDocPath()
	{
		return documentsPath;
	}
	
	ImGuiLayer*& GetGuiLayer()
	{
		return gui;
	}

	void AddTask(std::function<void()> task)
	{
		threadPool.QueueJob(task);
	}
	void ToggleFullscreen();
	void setFullscreen(bool fullscreen);

	void setResolution(glm::vec2 dimensions);

	glm::vec2 getResolution(void) {
		return { mWindowSize[0],mWindowSize[1] };
	}
	void SetCameraZoom(glm::vec2 zoom);
private:
	ImGuiLayer* gui = NULL;
	std::thread* editorThread = NULL;

	std::string documentsPath = "";
	ThreadPool threadPool;

	bool mFullscreen = false;
	int mWindowPos[2];
	int mWindowSize[2];

	friend class ImGuiPannel;
	friend class SceneViewPannel;
	friend class SceneHierarchyPannel;
	
};
