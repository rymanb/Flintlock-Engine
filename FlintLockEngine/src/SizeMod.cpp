#pragma once
//------------------------------------------------------------------------------
//
// File Name:	sizemod.cpp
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
#include "SizeMod.h"
#include "ParticleEmitter.h"
#include "Component.h"
#include "Transform.h"
#include "Physics.h"
#include "Random.h"
//******************************************************************************//
// Definitions  														        //
//******************************************************************************//


//******************************************************************************//
// Public constants														        //
//******************************************************************************//

//******************************************************************************//
// Public structures													        //
//******************************************************************************//

SizeMod::SizeMod() : ParticleComponent()
{
}

ParticleComponent* SizeMod::Clone()
{
	return new SizeMod(*this);
}

SizeMod::~SizeMod()
{
}

void SizeMod::Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer)
{

	writer.Key("type");
	writer.String(Name().data());

	writer.Key("InitSize");
	writer.StartArray();
	writer.Int(mInitSize.x);
	writer.Int(mInitSize.y);
	writer.EndArray();


	writer.Key("EndSize");
	writer.StartArray();
	writer.Int(mEndSize.x);
	writer.Int(mEndSize.y);
	writer.EndArray();


	//writer.Key("EndSize");
	//writer.Double(mEndValue);

}


static glm::vec2 readVector(rapidjson::Value& array)
{
	//verify it is array and has 2 values
	if (array.IsArray() && array.Size() == 2)
	{
		return { array[0].GetFloat(), array[1].GetFloat() };
	}

	return { 0,0 };
}

void SizeMod::Read(rapidjson::Value& stream)
{
	if (stream.HasMember("InitSize"))
	{
		mInitSize = readVector(stream["InitSize"].GetArray());
	}
	if (stream.HasMember("EndSize"))
	{
		mEndSize = readVector(stream["EndSize"].GetArray());
	}
}

void SizeMod::onSpawn(ParticleInstance& instance)
{
	instance.mScale = mInitSize;
}

void SizeMod::onUpdate(ParticleInstance& instance)
{
	float lerpValue = (instance.mInitialLifetime - instance.mLifetime) / instance.mInitialLifetime;
	instance.mScale = mInitSize + (lerpValue * (mEndSize - mInitSize));
}

void SizeMod::onDeath(ParticleInstance& instance)
{
}
