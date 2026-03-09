//------------------------------------------------------------------------------
//
// File Name:	FLEngine.cpp
// Author(s):	Ryman Barnett 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#include "FLEngine.h"
//******************************************************************************//
// Include		  																//
//******************************************************************************//
#include "stdafx.h"
#include "FLSystem.h"
#include "Module.h"
#include "FLEngine.h"
#include "Trace.h"
#include "Texture.h"
#include "Shader.h"
#include "Mesh.h"
#include "FLGraphics.h"
#include "Random.h"
#include "FLEventList.h"
#include "ButtonFunction.h"
#include "UIFunction.h"
#include "CrashHandler.h"
#include "FLSound.h"

// Testing hiding cursor
#include "Windows.h"

//******************************************************************************//
// Public Functions																//
//******************************************************************************//




//******************************************************************************//
// Public Functions																//
//******************************************************************************//

bool FLEngine::editor = false;

//! Initialize FLEngine
void FLEngine::Init()
{


	fbo = new FrameBuffer(1920, 1080);
	Trace::Instance();
	Trace::Init(); // Init Trace file
	EventList::Instance();
	EventList::Init();

	ButtonFunction::Instance();
	ButtonFunction::Init();
	UIFunction::Instance();
	UIFunction::Init();

	Random::RandomInit();

	// Loads each component
	for (int i = 0; i < FLEngine::components.size(); i++)
	{
		FLEngine::components[i].first->Load();
	}

	// Init each component
	for (int i = 0; i < FLEngine::components.size(); i++)
	{
		FLEngine::components[i].first->Init();
	}

	// Log Successful Init
	Trace::log("FLEngine: Init");

}

//! Update the FLEngine
//! \param dt delta time
void FLEngine::Update(float dt)
{
	UNREFERENCED_PARAMETER(dt);

	// Log Update
	Trace::log("FLEngine: Update");
	Trace::log("Error: This is an example error to demonstrate error write out capabilities");

	frames++;
	framerateTimer += Time::EditorDt();
	if (framerateTimer >= 1.0f)
	{
		std::string title = "Chlorofell - FPS: " + std::to_string(frames);
		GLFWwindow* window = glfwGetCurrentContext();
		glfwSetWindowTitle(window, title.c_str());
		framerateTimer = 0;
		frames = 0;
	}

	// Update each component
	for (int i = 0; i < FLEngine::components.size(); i++)
	{
		int width, height;
		glfwGetWindowSize(glfwGetCurrentContext(), &width, &height);
		// make sure not minimized
		if (!(width == 0) && !(height == 0))
		{


			FLEngine::components[i].first->Update();
		}
		else
		{
			FLEngine::Instance().Get<FLSound>()->SuspendAudio();
			// if minimized just poll events and keep dt updated
			glfwPollEvents();
			Time::UpdateDeltaTime();
		}

 	}


	//// RILEY NOTE: Testing turning off the cursor
	//if (Time::IsFrozen())
	//{
	//	ShowCursor(true);
	//	//GLFWwindow* win = glfwGetCurrentContext();
	//	//glfwcur
	//}
	//else
	//{
	//	ShowCursor(false);
	//}
}

//! Shutdown FLEngine
void FLEngine::Shutdown()
{
	// Event list unsubscribing
	EventList::Shutdown();
	// Log Shutdown
	Trace::log("FLEngine: Shutdown");

	// Loads each component
	for (int i = 0; i < FLEngine::components.size(); i++)
	{
		FLEngine::components[i].first->Unload();
	}

	// Shutdown each component backwards
	long long i = FLEngine::components.size() - 1;
	for (i; i >= 0; i--)
	{
		FLEngine::components[i].first->Shutdown();
	}


	// Button Functions shutdown
	ButtonFunction::Shutdown();

	// Shutdown Trace
	Trace::Shutdown();
}

void FLEngine::Add(Module* component, std::string_view id)
{
	component->SetParent(this);
	components.push_back({ component, std::string(id.data()) });
}

Module* FLEngine::Get(std::string_view id) const
{
	for (int i = 0; i < components.size(); ++i)
	{
		if (components[i].second == id)
		{
			return components[i].first;
		}
	}
	return nullptr;
}
