//------------------------------------------------------------------------------
//
// File Name:	tintmod.cpp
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
#include "TintMod.h"
#include "FLTime.h"
#include "Random.h"
#include "Transform.h"
#include "ParticleEmitter.h"
#include "ECS.h"
#include "IComponentManager.h"

#include "FLEngine.h"
//******************************************************************************//
// Public Variables															    //
//******************************************************************************//

//******************************************************************************//
// Function Declarations												        //
//******************************************************************************//

TintMod::TintMod() : ParticleComponent()
{
}

ParticleComponent* TintMod::Clone()
{
	return new TintMod(*this);
}

TintMod::~TintMod()
{
}

void TintMod::Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer)
{
	writer.Key("type");
	writer.String(Name().data());

	writer.Key("InitTint");
	writer.StartArray();
	writer.Double(mInitTint.x);
	writer.Double(mInitTint.y);
	writer.Double(mInitTint.z);
	writer.Double(mInitTint.w);
	writer.EndArray();

	writer.Key("EndTint");
	writer.StartArray();
	writer.Double(mEndTint.x);
	writer.Double(mEndTint.y);
	writer.Double(mEndTint.z);
	writer.Double(mEndTint.w);
	writer.EndArray();

}

static glm::vec2 readVector(rapidjson::Value& array)
{
	//verify it is array and has 2 values
	if (array.IsArray() && array.Size() == 2)
	{
		return { array[0].GetFloat(), array[1].GetFloat() };
	}
}
static glm::vec4 readVec4(rapidjson::Value& array)
{
	//verify it is array and has 2 values
	if (array.IsArray() && array.Size() == 4)
	{
		return { array[0].GetFloat(), array[1].GetFloat(), array[2].GetFloat(), array[3].GetFloat() };
	}

	return { 0,0,0,0 };
}
void TintMod::Read(rapidjson::Value& stream)
{
	if (stream.HasMember("InitTint"))
	{
		mInitTint = readVec4(stream["InitTint"].GetArray());
	}
	if (stream.HasMember("EndTint"))
	{
		mEndTint = readVec4(stream["EndTint"].GetArray());
	}

}


void TintMod::onSpawn(ParticleInstance& instance)
{
	instance.mTint = mInitTint;
}

void TintMod::onUpdate(ParticleInstance& instance)
{
	instance.mTint = mInitTint + (((instance.mInitialLifetime - instance.mLifetime) / instance.mInitialLifetime) * (mEndTint - mInitTint));
}


void TintMod::onDeath(ParticleInstance& instance)
{
}
