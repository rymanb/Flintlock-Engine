#pragma once
//------------------------------------------------------------------------------
//
// File Name:	SizeMod.h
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


class SizeMod : public ParticleComponent
{
public:

	glm::vec2 mInitSize = { 50,50 };
	glm::vec2 mEndSize = { 0,0 };
	float rate = 0;

	std::string_view Name() const override { return TypeName(); }

public:
	SizeMod();
	SizeMod(const SizeMod& rhs) = default;
	ParticleComponent* Clone();
	~SizeMod();

	void Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer) override;
	void Read(rapidjson::Value& stream) override;

	void onSpawn(ParticleInstance& instance) override;
	void onUpdate(ParticleInstance& instance) override;
	void onDeath(ParticleInstance& instance) override;

	static std::string_view TypeName() { return "SizeMod"; }
};

