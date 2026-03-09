#pragma once
//------------------------------------------------------------------------------
//
// File Name:	FLComponentFactory.h
// Author(s):	Anthon Reid 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

//******************************************************************************//
// Includes																        //
//******************************************************************************//
#include "stdafx.h"
#include "Core.h"
#include "Module.h"
#include <functional>
#include "Component.h"
#include <unordered_map>
#include "Entity.h"

//******************************************************************************//
// Definitions  														        //
//******************************************************************************//
typedef class Writer Writer;

//******************************************************************************//
// Public constants														        //
//******************************************************************************//

//******************************************************************************//
// Public structures													        //
//******************************************************************************//

class FL_API FLComponentFactory : public Module
{
public:

	void Init() override;
	
	void Update()
	{}
	
	void Shutdown()
	{}

	Component& Create(std::string_view, Entity& entity);

	void write(std::string component, Writer* write, rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer, EntityID id, EntityID arch = 0);

	void AddComponentCreateFunction(std::string_view component, std::function < Component& (Entity&)> function);

	void AddComponentWriteFunction(std::string_view component, std::function<void(Writer* write, rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer, EntityID id, EntityID arch)> function);

	static std::string_view Name() { return "FLComponentFactory"; }



	bool Has(std::string_view component) const;
	std::vector<std::string> GetNames() const;

private:
	
	std::unordered_map<std::string, std::function<Component& (Entity&)> > mComponentMap {};
	std::unordered_map<std::string, std::function<void (Writer* write, rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer, EntityID id, EntityID arch)> > mWriterMap {};

};

