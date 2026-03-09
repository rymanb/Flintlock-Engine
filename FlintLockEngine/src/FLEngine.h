//------------------------------------------------------------------------------
//
// File Name:	FLEngine.h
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
#include "Core.h"
#include "Module.h"
#include "FLSceneManager.h"
#include "FLSystem.h"
#include "FrameBuffer.h"


//******************************************************************************//
// Class		  																//
//******************************************************************************//



//! FLEngine wrapper class: contains all components
class FL_API FLEngine : public IEngine
{
public:
	void Init() override;           // Initialize FLEngine
	void Update(float dt) override; // Update FLEngine
	void Shutdown() override;       // Shutdown FLEngine
	
	void Add(Module* component, std::string_view id) override;

	Module* Get(std::string_view id) const override;

	FrameBuffer* fbo = nullptr;

	static IEngine& Instance()
	{

		static FLEngine instance;
		return instance;
	}


	static bool editor;
	
private:
	int frames = 0;
	float framerateTimer = 0;

	FLEngine() = default;
	//! Vector containing all FLEngine Components
	std::vector<std::pair<Module*, std::string>> components;



};