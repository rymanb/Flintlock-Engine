#pragma once
//------------------------------------------------------------------------------
//
// File Name:	PulseMod.h
// Author(s):	Cyrus Borzorgazod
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

class PulseMod : public ParticleComponent
{
public:
	PulseMod();
	PulseMod(const PulseMod& rhs) = default;
	ParticleComponent* Clone();
	~PulseMod();

	void Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer) override;
	void Read(rapidjson::Value& stream) override;

	void onSpawn(ParticleInstance& instance) override;
	void onUpdate(ParticleInstance& instance) override;
	void onDeath(ParticleInstance& instance) override;

	static std::string_view TypeName() { return "PulseMod"; }

public:
	std::string_view Name() const override { return TypeName(); }
  
	glm::vec2 directionVector;
	float mStartDistance;
	float mEndDistance;
	float mRate;
};

