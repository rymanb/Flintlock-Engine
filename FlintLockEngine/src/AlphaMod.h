#pragma once
//------------------------------------------------------------------------------
//
// File Name:	AlphaMod.h
// Author(s):	Cyrus Bozorgzad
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

class AlphaMod : public ParticleComponent
{
public:
	AlphaMod();
	AlphaMod(const AlphaMod& rhs) = default;

	~AlphaMod();

	void Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer) override;
	void Read(rapidjson::Value& stream) override;
	ParticleComponent* Clone();

	void onSpawn(ParticleInstance& instance) override;
	void onUpdate(ParticleInstance& instance) override;
	void onDeath(ParticleInstance& instance) override;


	static std::string_view TypeName() { return "AlphaMod"; }
public:
	std::string_view Name() const override { return TypeName(); }

	float mInitValue;
	float mEndValue;
	float mDeltaValue;
	float mD_Time;
	float mTimer;
	bool mFadeInAndOut;
};

