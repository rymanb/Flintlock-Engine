//------------------------------------------------------------------------------
//
// File Name:	LifetimeMod.cpp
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
#include "LifetimeMod.h"
#include "Random.h"

//******************************************************************************//
// Public Variables															    //
//******************************************************************************//

//******************************************************************************//
// Function Declarations												        //
//******************************************************************************//

LifetimeMod::LifetimeMod() : ParticleComponent()
{
}

LifetimeMod::~LifetimeMod()
{
}

ParticleComponent* LifetimeMod::Clone()
{
	return new LifetimeMod(*this);
}

void LifetimeMod::Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer)
{
	writer.Key("type");
	writer.String("LifetimeMod");
	
	writer.Key("MaxLifetime");
	writer.Double(mMaxValue);

	writer.Key("MinLifetime");
	writer.Double(mMinValue);
	
	writer.Key("Randomize");
	writer.Bool(mRandomize);
	
}

void LifetimeMod::Read(rapidjson::Value& stream)
{
	if (stream.HasMember("MaxLifetime"))
	{
		mMaxValue = GetMemberValue(stream, "MaxLifetime").GetFloat();
	}

	if (stream.HasMember("MinLifetime"))
	{
		mMinValue = GetMemberValue(stream, "MinLifetime").GetFloat();
	}

	if (stream.HasMember("Randomize"))
	{
		mRandomize = GetMemberValue(stream, "Randomize").GetBool();
	}
}


void LifetimeMod::onSpawn(ParticleInstance& instance)
{
	if (mRandomize)
	{
		float rand = Random::RangeFloat(mMinValue, mMaxValue);
		instance.mLifetime = rand;
		instance.mInitialLifetime = rand;
	}
	else
	{
		instance.mLifetime = mMaxValue;
		instance.mInitialLifetime = mMaxValue;
	}
}

void LifetimeMod::onUpdate(ParticleInstance& instance)
{
}


void LifetimeMod::onDeath(ParticleInstance& instance)
{
}
