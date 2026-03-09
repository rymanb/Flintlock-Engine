#pragma once
//------------------------------------------------------------------------------
//
// File Name:	filename.h
// Author(s):	First Name 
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
#include "FactoryTemplate.h"
#include "ParticleComponent.h"

//******************************************************************************//
// Definitions  														        //
//******************************************************************************//



//******************************************************************************//
// Public constants														        //
//******************************************************************************//

//******************************************************************************//
// Public structures													        //

//******************************************************************************//

class FL_API FLParticleComponentFactory : public Module
{
public:
	void Init() override;
	void Update() override
	{}

	void Shutdown() override
	{}

	ParticleComponent* Create(std::string_view component);

	static std::string_view Name() { return "FLParticleComponentFactory"; }

	bool Has(std::string_view component) const;

	std::vector<std::string> GetNames() const;

private:
	FactoryTemplate<ParticleComponent*> mParticleComponentMap{};
};
