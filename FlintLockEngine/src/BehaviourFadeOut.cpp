//------------------------------------------------------------------------------
//
// File Name:	BehaviourFadeOut.cpp
// Author(s):	Anthon Reid & David Porter
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#include "stdafx.h"
#include "Component.h"
#include "BehaviourFadeOut.h"
#include "BehaviourFadeIn.h"
#include "Tag.h"





BehaviourFadeOut::BehaviourFadeOut(EntityID parent)
	: Behaviour(parent, BehaviourType::Block)
{
}

BehaviourFadeOut::BehaviourFadeOut(const BehaviourFadeOut& other) : Behaviour(other)
{
	*this = other;
}

BehaviourFadeOut BehaviourFadeOut::Clone() const
{
	return BehaviourFadeOut(*this);
}

bool BehaviourFadeOut::IsDone()
{
	return mDone;
}

bool& BehaviourFadeOut::IsActive()
{
	// TODO: insert return statement here
	return mActive;
}


void BehaviourFadeOut::Read(rapidjson::Value& stream)
{
	Behaviour::Read(stream);
	/// Read specific variavles

	if (stream.HasMember("FadeDuration"))
		mFadeDuration = GetMemberValue(stream, "FadeDuration").GetFloat();

	if (stream.HasMember("Active"))
		mActive = GetMemberValue(stream, "Active").GetBool();


}


void BehaviourFadeOut::Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer)
{
	BehaviourFadeOut& beh = *this;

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

void BehaviourFadeOut::Init()
{

	SubscribeEvent();

	mTimer = 0;
	mDone = false;
	if (ComponentExists<Sprite>())
	{
		Sprite& sprite = ParentHas<Sprite>();
		if (!ComponentExists<BehaviourFadeIn>())
		{
			sprite.SetTint(glm::vec4(1, 1, 1, 1));
		}
	}
}


void BehaviourFadeOut::onInit()
{

}

void BehaviourFadeOut::onUpdate(float dt)
{
	if (!mActive)
	{
		return;
	}
	//if (ComponentExists<Transform>())
	//{
	//	Transform& transform = ParentHas<Transform>();
	//	int winWidth = 0;
	//	int winHeight = 0;
	//	glfwGetWindowSize(glfwGetCurrentContext(), &winWidth, &winHeight);
	//	transform.Scale() = vector2D(winWidth, winHeight);
	//}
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
			float lerpValue = 1-(mTimer / mFadeDuration);
			sprite.SetAlpha(lerpValue);

		}
		if (mTimer > mFadeDuration)
		{
			mDone = true;
		}
		mTimer += Time::DeltaTime();
	}
}

void BehaviourFadeOut::onExit()
{
}

void BehaviourFadeOut::Shutdown()
{
	onExit();
	UnSubscribeEvent();
}

