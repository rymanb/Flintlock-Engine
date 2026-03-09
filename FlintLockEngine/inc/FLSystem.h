#pragma once

//******************************************************************************//
// Include		  																//
//******************************************************************************//
#include "stdafx.h"
#include "Module.h"
#include "Core.h"
#include "ImGuiLayer.h"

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
	void Init() {}
		//! Overide Update function
	void Update();
	//! Overide Shutdown function
	void Shutdown();

	static std::string Name() { return "System"; }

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

private:
	ImGuiLayer* gui = NULL;
};
