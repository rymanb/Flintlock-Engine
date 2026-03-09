//------------------------------------------------------------------------------
//
// File Name:	AnimationMod.cpp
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
#include "AnimationMod.h"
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

AnimationMod::AnimationMod() : ParticleComponent()
{
}

ParticleComponent* AnimationMod::Clone()
{
	return new AnimationMod(*this);
}

AnimationMod::~AnimationMod()
{
}

void AnimationMod::Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer)
{
	writer.Key("type");
	writer.String(Name().data());

	writer.Key("FrameCount");
	writer.Int(mFrameCount);

	writer.Key("RepeatNum");
	writer.Int(mRepeatNum);
}

static glm::vec2 readVector(rapidjson::Value& array)
{
	//verify it is array and has 2 values
	if (array.IsArray() && array.Size() == 2)
	{
		return { array[0].GetFloat(), array[1].GetFloat() };
	}

	return { 0, 0 };
}

void AnimationMod::Read(rapidjson::Value& stream)
{
	if (stream.HasMember("FrameCount"))
	{
		mFrameCount = GetMemberValue(stream, "FrameCount").GetInt();
	}

	if (stream.HasMember("RepeatNum"))
	{
		mRepeatNum = GetMemberValue(stream, "RepeatNum").GetInt();
	}
}


void AnimationMod::onSpawn(ParticleInstance& instance)
{
	ParticleEmitter* parent = Parent();
	SpriteData& sprite = parent->GetSprite();
	instance.mFrameIndex = 0;
	mDuration = instance.mInitialLifetime + (mRepeatNum * instance.mInitialLifetime);
	mFrameTime = instance.mInitialLifetime / (mFrameCount + (mFrameCount * mRepeatNum));
	instance.mAnimationTimer = mFrameTime;
}

void AnimationMod::onUpdate(ParticleInstance& instance)
{
	ParticleEmitter* parent = Parent();
	SpriteData& sprite = parent->GetSprite();
	if (instance.mAnimationTimer <= 0)
	{
		instance.mFrameIndex++;
		if (instance.mFrameIndex == mFrameCount)
		{
			instance.mFrameIndex = 0;
		}
		instance.mAnimationTimer = mFrameTime;
	}
	else
	{
		instance.mAnimationTimer -= Time::EditorDt();
	}
}


void AnimationMod::onDeath(ParticleInstance& instance)
{
}
