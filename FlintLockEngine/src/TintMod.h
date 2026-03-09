#pragma once
//------------------------------------------------------------------------------
//
// File Name:	TintMod.h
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

class TintMod : public ParticleComponent
{
public:
	TintMod();
	TintMod(const TintMod& rhs) = default;
	ParticleComponent* Clone();
	~TintMod();

	void Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer) override;
	void Read(rapidjson::Value& stream) override;

	void onSpawn(ParticleInstance& instance) override;
	void onUpdate(ParticleInstance& instance) override;
	void onDeath(ParticleInstance& instance) override;

	static std::string_view TypeName() { return "TintMod"; }

public:
	std::string_view Name() const override { return TypeName(); }
	
	glm::vec4 mInitTint = { 1,1,1,1 };
	glm::vec4 mEndTint = { 1,1,1,1 };
};

