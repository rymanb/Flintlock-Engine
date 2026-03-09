#pragma once
//------------------------------------------------------------------------------
//
// File Name:	AnimationMod.h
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

class AnimationMod : public ParticleComponent
{
public:
	AnimationMod();
	AnimationMod(const AnimationMod& rhs) = default;
	ParticleComponent* Clone();
	~AnimationMod();

	void Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer) override;
	void Read(rapidjson::Value& stream) override;

	void onSpawn(ParticleInstance& instance) override;
	void onUpdate(ParticleInstance& instance) override;
	void onDeath(ParticleInstance& instance) override;

	static std::string_view TypeName() { return "AnimationMod"; }

public:
	std::string_view Name() const override { return TypeName(); }

	int mFrameCount;
	int mRepeatNum = 0;
	float mTimer = 0;

	float mFrameTime = 0;
	float mDuration = 0;

};

