#pragma once
//------------------------------------------------------------------------------
//
// File Name:	LifetimeMod.h
// Author(s): Cyrus Bozorgzad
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

class LifetimeMod : public ParticleComponent
{
public:
	LifetimeMod();
	LifetimeMod(const LifetimeMod& rhs) = default;
	~LifetimeMod();
	ParticleComponent* Clone();
	void Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer) override;
	void Read(rapidjson::Value& stream) override;

	void onSpawn(ParticleInstance& instance) override;
	void onUpdate(ParticleInstance& instance) override;
	void onDeath(ParticleInstance& instance) override;

	static std::string_view TypeName() { return "LifetimeMod"; }

public:
	float mMaxValue = 0;
	float mMinValue = 0;
	bool mRandomize = false;
	std::string_view Name() const override { return TypeName(); }
};

