//------------------------------------------------------------------------------
//
// File Name:	pulsemod.cpp
// Author(s):	Anthon Ried
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

//******************************************************************************//
// Includes																        //
//******************************************************************************//
#include "stdafx.h"
#include "PulseMod.h"
#include "FLTime.h"
#include "Random.h"
#include "Transform.h"
#include "ParticleEmitter.h"
#include "ECS.h"
#include "IComponentManager.h"

#include "FLEngine.h"
#include "FLTime.h"
//******************************************************************************//
// Public Variables															    //
//******************************************************************************//

//******************************************************************************//
// Function Declarations												        //
//******************************************************************************//

PulseMod::PulseMod() : ParticleComponent()
{
}

ParticleComponent* PulseMod::Clone()
{
	return new PulseMod(*this);
}

PulseMod::~PulseMod()
{
}

void PulseMod::Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer)
{
	writer.Key("type");
	writer.String(Name().data());

	writer.Key("StartDistance");
	writer.Double(mStartDistance);

	writer.Key("EndDistance");
	writer.Double(mEndDistance);

	writer.Key("Rate");
	writer.Double(mRate);

}

static glm::vec2 readVector(rapidjson::Value& array)
{
	//verify it is array and has 2 values
	if (array.IsArray() && array.Size() == 2)
	{
		return { array[0].GetFloat(), array[1].GetFloat() };
	}
}

void PulseMod::Read(rapidjson::Value& stream)
{
	if (stream.HasMember("EndDistance"))
	{
		mEndDistance = GetMemberValue(stream, "EndDistance").GetFloat();
	}
	if (stream.HasMember("StartDistance"))
	{
		mStartDistance = GetMemberValue(stream, "StartDistance").GetFloat();
	}
	if (stream.HasMember("Rate"))
	{
		mRate = GetMemberValue(stream, "Rate").GetFloat();
	}

}

void PulseMod::onSpawn(ParticleInstance& instance)
{
	Parent()->SetFollowParent(true);
	onUpdate(instance);
}

void PulseMod::onUpdate(ParticleInstance& instance)
{
	float lerpValue = sin(Time::RunTime() * 2 * ((float)M_PI / mRate)) * mEndDistance + mStartDistance + 1;
	instance.mOffset = lerpValue * glm::normalize(instance.mSpawnLoc) + instance.mSpawnLoc;
}

void PulseMod::onDeath(ParticleInstance& instance)
{
}
