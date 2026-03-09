#pragma once
//------------------------------------------------------------------------------
//
// File Name:	RotationMod.h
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

class RotationMod : public ParticleComponent
{
public:
	RotationMod();
	ParticleComponent* Clone();
	RotationMod(const RotationMod& rhs) = default;
	~RotationMod();

	void Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer) override;
	void Read(rapidjson::Value& stream) override;

	void onSpawn(ParticleInstance& instance) override;
	void onUpdate(ParticleInstance& instance) override;
	void onDeath(ParticleInstance& instance) override;

	static std::string_view TypeName() { return "RotationMod"; }

public:
	float mInitRotation = 0;
	float mEndRotation = 0;
	float mRotationOffset = 0;
	bool mRotateWithParentVelocity = false;
	bool mRotateTowardsParent = false;
	bool mRandomizeInit = false;
	std::string_view Name() const override { return TypeName(); }
};

