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
#include "ParticleComponent.h"

//******************************************************************************//
// Definitions  														        //
//******************************************************************************//
typedef class ParticleEmitter* ParticleEmitterPtr;


//******************************************************************************//
// Public constants														        //
//******************************************************************************//

//******************************************************************************//
// Public structures													        //
//******************************************************************************//

class ParticleComponentStub : public ParticleComponent
{
public:
	ParticleComponentStub();

	~ParticleComponentStub();

	void Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer) override;
	void Read(rapidjson::Value& stream) override;

	void onSpawn(ParticleInstance& instance) override;
	void onUpdate(ParticleInstance& instance) override;
	void onDeath(ParticleInstance& instance) override;

	static std::string_view TypeName() { return "ParticleComponentStub"; }

private:
	std::string_view Name() const override { return TypeName(); }
};

