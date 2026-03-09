#pragma once
//------------------------------------------------------------------------------
//
// File Name:	PhysicsMod.h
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

class PhysicsMod : public ParticleComponent
{
public:
	PhysicsMod();
	PhysicsMod(const PhysicsMod& rhs) = default;
	ParticleComponent* Clone();
	~PhysicsMod();

	void Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer) override;
	void Read(rapidjson::Value& stream) override;

	void onSpawn(ParticleInstance& instance) override;
	void onUpdate(ParticleInstance& instance) override;
	void onDeath(ParticleInstance& instance) override;

	static std::string_view TypeName() { return "PhysicsMod"; }

public:
	std::string_view Name() const override { return TypeName(); }

	float mStartSpeed = 0;
	float mEndSpeed = 0;
	bool mHasEndSpeed = false;
	bool mExplode = false;
	bool mImplode = false;

	glm::vec2 mAcceleration = { 0,0 };

	float mAngle = 0;
	//ranges from +x axis counterclockwise
	float mAngleRange = 0;
};

