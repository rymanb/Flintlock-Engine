#pragma once
//------------------------------------------------------------------------------
//
// File Name:	ParticleSettings.h
// Author(s):	Ryman Barnett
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

class ParticleSettings : public ParticleComponent
{
public:
	ParticleSettings();

	~ParticleSettings();
	ParticleSettings(const ParticleSettings& rhs) = default;
	ParticleComponent* Clone();

	void Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer) override;
	void Read(rapidjson::Value& stream) override;

	void onSpawn(ParticleInstance& instance) override;
	void onUpdate(ParticleInstance& instance) override;
	void onDeath(ParticleInstance& instance) override;

	const glm::vec4& GetTint();

	void SetTint(const glm::vec4& color);

	static std::string_view TypeName() { return "ParticleSettings"; }

public:
	std::string_view Name() const override { return TypeName(); }

	int mMaxParticles = 100;
	int mEmissionRate = 10;
	float mEmitCooldown = 0;
	float mEmitCycleLimit = 0;
	std::string mTextureName = "TemplateParticleSprite";
	std::string mShaderName = "default";
	
};

