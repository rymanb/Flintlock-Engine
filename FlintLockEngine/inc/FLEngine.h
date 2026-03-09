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

private:
	float framerateTimer = 0;

	FLEngine() = default;
	//! Vector containing all FLEngine Components
	std::vector<std::pair<Module*, std::string>> components;

};