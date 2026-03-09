//------------------------------------------------------------------------------
//
// File Name:	AlphaMod.cpp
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
#include "AlphaMod.h"
#include "FLTime.h"
#include "FLEngine.h"

//******************************************************************************//
// Public Variables															    //
//******************************************************************************//

//******************************************************************************//
// Function Declarations												        //
//******************************************************************************//

AlphaMod::AlphaMod() 
	: ParticleComponent()
	, mInitValue(0)
	, mEndValue(0)
	, mDeltaValue(0)
	, mD_Time(0)
	, mTimer(0)
{
}

AlphaMod::~AlphaMod()
{
}

void AlphaMod::Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer)
{
	writer.Key("type");
	writer.String("AlphaMod");

	writer.Key("initValue");
	writer.Double(mInitValue);

	writer.Key("endValue");
	writer.Double(mEndValue);

	writer.Key("rate");
	writer.Double(mDeltaValue);

	writer.Key("FadeInAndOut");
	writer.Bool(mFadeInAndOut);
}

void AlphaMod::Read(rapidjson::Value& stream)
{
	if (stream.HasMember("initValue"))
	{
		mInitValue = GetMemberValue(stream, "initValue").GetFloat();
	}

	if (stream.HasMember("endValue"))
	{
		mEndValue = GetMemberValue(stream, "endValue").GetFloat();
	}
	if (stream.HasMember("rate"))
	{
		mDeltaValue = GetMemberValue(stream, "rate").GetFloat();
	}
	if (stream.HasMember("FadeInAndOut"))
	{
		mFadeInAndOut = stream["FadeInAndOut"].GetBool();
	}

}

ParticleComponent* AlphaMod::Clone()
{
	return new AlphaMod(*this);
}


void AlphaMod::onSpawn(ParticleInstance& instance)
{
	// im not sure what on spawn will do but im sure we can figure that out
	onUpdate(instance);
}

void AlphaMod::onUpdate(ParticleInstance& instance)
{
	if (mFadeInAndOut)
	{
		float currLifetime = instance.mLifetime / instance.mInitialLifetime;
		if (currLifetime < .5f)
		{
			float lerpValue = currLifetime;
			instance.mAlpha = lerpValue * 2;
		}
		else
		{
			float lerpValue =  (1 - currLifetime);
			instance.mAlpha = lerpValue * 2;
		}
	}
	else
	{
		float lerpValue = ((instance.mInitialLifetime - instance.mLifetime) / instance.mInitialLifetime);
		instance.mAlpha = mInitValue + (lerpValue * (mEndValue - mInitValue));
	}
}

void AlphaMod::onDeath(ParticleInstance& instance)
{
	// lolol he ded
}
