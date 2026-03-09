//------------------------------------------------------------------------------
//
// File Name:	BehaviourFadeIn.cpp
// Author(s):	Anthon Reid & David Porter
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#include "stdafx.h"
#include "Component.h"
#include "BehaviourFadeIn.h"
#include "BehaviourFadeOut.h"
#include "BehaviourSplashScreen.h"
#include "Tag.h"





BehaviourFadeIn::BehaviourFadeIn(EntityID parent)
	: Behaviour(parent, BehaviourType::Block)
	, mDone(0)
	, mActive(1)
{
}

BehaviourFadeIn::BehaviourFadeIn(const BehaviourFadeIn& other) : Behaviour(other)
{
	*this = other;
}

BehaviourFadeIn BehaviourFadeIn::Clone() const
{
	return BehaviourFadeIn(*this);
}


void BehaviourFadeIn::Read(rapidjson::Value& stream)
{
	Behaviour::Read(stream);
	/// Read specific variavles

	if (stream.HasMember("FadeDuration"))
		mFadeDuration = GetMemberValue(stream, "FadeDuration").GetFloat();
	if (stream.HasMember("Active"))
		mActive = GetMemberValue(stream, "Active").GetBool();

}


void BehaviourFadeIn::Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer)
{
	BehaviourFadeIn& beh = *this;

	writer.StartObject();

	// Write variables
	// Key with name
	// Then write variable

	writer.Key("type");
	writer.String(beh.Name().data());

	writer.Key("FadeDuration");
	writer.Double(mFadeDuration);

	writer.Key("Active");
	writer.Bool(mActive);

	writer.EndObject();
}

void BehaviourFadeIn::Init()
{

		SubscribeEvent();
		mTimer = 0;
		mDone = 0;
		if (ComponentExists<Sprite>())
		{
			Sprite& sprite = ParentHas<Sprite>();
			sprite.SetTint(glm::vec4(1, 1, 1, 0));
			sprite.Hide() = true;

		}
}


void BehaviourFadeIn::onInit()
{

}

void BehaviourFadeIn::onUpdate(float dt)
{
	//if (ComponentExists<Transform>())
	//{
	//	Transform& transform = ParentHas<Transform>();
	//	int winWidth = 0;
	//	int winHeight = 0;
	//	glfwGetWindowSize(glfwGetCurrentContext(), &winWidth, &winHeight);
	//	transform.Scale() = vector2D(winWidth, winHeight);
	//}

	if (!mActive)
	{
		return;
	}

	if (ComponentExists<Sprite>())
	{
		Sprite& sprite = ParentHas<Sprite>();
		if (Time::IsFrozen())
		{
			sprite.Hide() = true;
			return;
		}
		if (mTimer < mFadeDuration)
		{
			sprite.Hide() = false;
			float lerpValue = (mTimer / mFadeDuration);
			sprite.SetAlpha(lerpValue);
		}
		if (mTimer > mFadeDuration)
		{
			sprite.SetAlpha(1);

			mDone = true;
			mActive = false;

			if (ComponentExists<BehaviourFadeOut>() && !ComponentExists<BehaviourSplashScreen>())
			{
				ParentHas<BehaviourFadeOut>().IsActive() = true;
			}
		}
		mTimer += Time::DeltaTime();
	}
}

void BehaviourFadeIn::onExit()
{
}

bool BehaviourFadeIn::IsDone()
{
	return mDone;
}

bool& BehaviourFadeIn::IsActive()
{
	// TODO: insert return statement here
	return mActive;
}

void BehaviourFadeIn::Shutdown()
{
	onExit();
	UnSubscribeEvent();
}

