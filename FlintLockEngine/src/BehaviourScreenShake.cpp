//------------------------------------------------------------------------------
//
// File Name:	BehaviourScreenShake.cpp
// Author(s):	Ryman Barnett 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "Behaviour.h"
#include "BehaviourScreenShake.h"
#include "FLEngine.h"
#include "FLGraphics.h"
#include "IComponentManager.h"
#define _USE_MATH_DEFINES
#include <math.h>
#include "FLOptions.h" // Toggling screen shake on/off

//credits https://easings.net/#easeOutElastic

typedef enum States
{
	pInvalid = -1,

}States;



BehaviourScreenShake::BehaviourScreenShake(EntityID id)
	: Behaviour(id, BehaviourType::ScreenShake) // Type can be set only during construction.
	, mStartPostion()
	, mElapsedTime(0)
	, mDuration(0)
	, mMagnitude(0)
	, mIsPersistent(0)
{
}


BehaviourScreenShake::~BehaviourScreenShake()
{
}

BehaviourScreenShake::BehaviourScreenShake(const BehaviourScreenShake& other) : Behaviour(other)
{
	*this = other;
}

BehaviourScreenShake& BehaviourScreenShake::operator=(const BehaviourScreenShake& other)
{
	Behaviour::operator=(other);
	// Add specific variables
	mDuration = other.mDuration;
	mElapsedTime = other.mElapsedTime;
	mMagnitude = other.mMagnitude;
	mIsPersistent = other.mIsPersistent;

	return *this;
}

void BehaviourScreenShake::Read(rapidjson::Value& stream)
{
	Behaviour::Read(stream);
	/// Read specific variavles
	if (stream.HasMember("duration"))
		mDuration = GetMemberValue(stream, "duration").GetFloat();

	if (stream.HasMember("magnitude"))
		mMagnitude = GetMemberValue(stream, "magnitude").GetInt();

	if (stream.HasMember("IsPersistent"))
	{
		mIsPersistent = GetMemberValue(stream, "IsPersistent").GetBool();
	}


}


void BehaviourScreenShake::Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer)
{
	BehaviourScreenShake& beh = *this;

	writer.StartObject();

	// Write variables
	// Key with name
	// Then write variable


	writer.Key("duration");
	writer.Double(mDuration);

	writer.Key("magnitude");
	writer.Double(mMagnitude);

	writer.Key("IsPersistent");
	writer.Bool(mIsPersistent);

	writer.EndObject();
}

// Create a clone of the current component
ComponentPtr BehaviourScreenShake::Clone() const
{
	return new BehaviourScreenShake(*this);
}

void BehaviourScreenShake::Init()
{
	SubscribeEvent();
}


void BehaviourScreenShake::onInit()
{
	Camera* camera = FLEngine::Instance().Get<FLCameraController>()->GetMainCamera();
	if (camera)
	{
		mStartPostion = glm::vec2(camera->GetTranslationVec3().x, camera->GetTranslationVec3().y);
	}
}

void BehaviourScreenShake::onUpdate(float dt)
{
	(dt);
		switch (StateCurr())
		{
		case pInvalid:
			break;
		}


		Camera* camera = FLEngine::Instance().Get<FLCameraController>()->GetMainCamera();
		if (camera)
		{
			mStartPostion = glm::vec2(camera->GetTranslationVec3().x, camera->GetTranslationVec3().y);

			while (mElapsedTime < mDuration)
			{
				if(!mIsPersistent)
					mElapsedTime += Time::DeltaTime();
				else
				{
					mElapsedTime = 1;
				}

				 //Only screen shakes if setting is on
				if (FLEngine::Instance().Get<FLOptions>()->screenShake == true)
				{
					vector2D vec = vector2D().RandomUnitVector() * ShakeStrength((mElapsedTime / mDuration)) * static_cast<float>(mMagnitude);
					camera->SetTranslationXY(mStartPostion.x + vec._x, mStartPostion.y + vec._y);

				}
				// this setting is always off and its value is read in so i cant change it lol so im commenting it out. 


				FLEngine::Instance().Get<FLGfx>()->SetChromaticAbberationValue(ShakeStrength((mElapsedTime / mDuration)) * .0075f);
				FLEngine::Instance().Get<FLGfx>()->SetDesaturationValue(.8f);

				return;
			}

			FLEngine::Instance().Get<FLGfx>()->SetChromaticAbberationValue(0);
			FLEngine::Instance().Get<FLGfx>()->SetDesaturationValue(1);
			camera->SetTranslationXY(mStartPostion.x, mStartPostion.y);
			DestroyParentEntity(true);
		}
		
}

void BehaviourScreenShake::onExit()
{
}

void BehaviourScreenShake::Shutdown()
{
	UnSubscribeEvent();
	Camera* camera = FLEngine::Instance().Get<FLCameraController>()->GetMainCamera();
	// gets rid of changes no matter what, once object is gone
	if (camera)
	{
		FLEngine::Instance().Get<FLGfx>()->SetChromaticAbberationValue(0);
		FLEngine::Instance().Get<FLGfx>()->SetDesaturationValue(1);
		camera->SetTranslationXY(mStartPostion.x, mStartPostion.y);
	}
}

void BehaviourScreenShake::SetDuration(float duration)
{
	mDuration = duration;
}


void BehaviourScreenShake::OnHurtBoxCollide(ColliderPtr obj2)
{
	if (obj2)
	{
	}
}

void BehaviourScreenShake::OnEnvironmentCollide(ColliderPtr obj2)
{
	if (obj2)
	{
	}
}

void BehaviourScreenShake::OnCollide(ColliderPtr obj2)
{
	if (obj2)
	{
	}
}

float BehaviourScreenShake::ShakeStrength(float x)
{
	int c4 = static_cast<int>((2 * M_PI) / 3);

	return x == 0
		? 0
		: x == 1
		? 1
		: std::pow(2, -10 * x) * std::sinf((x * 10 - 0.75f) * c4) + 1;
}
