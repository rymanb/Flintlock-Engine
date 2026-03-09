//------------------------------------------------------------------------------
//
// File Name:	BehaviourSplashScreen.cpp
// Author(s):	Riley Durbin 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

//******************************************************************************//
// Includes																        //
//******************************************************************************//
#include "stdafx.h"
#include "Behaviour.h"
#include "BehaviourSplashScreen.h"
#include "FLEngine.h"
#include "IComponentManager.h"
#include "FLInput.h"
#include "BehaviourFadeOut.h"
#include "BehaviourFadeIn.h"

typedef enum States
{
	pInvalid = -1,
	pIdle = 0

}States;


BehaviourSplashScreen::BehaviourSplashScreen(EntityID id)
	: Behaviour(id, BehaviourType::SplashScreen) // Type can be set only during construction.
	, mScreenTimer(5.0)
	, mIsSkippable(false)
	, mSwitchScene(false)
	, mSkippablePastPercent(20.0)
{
}


BehaviourSplashScreen::~BehaviourSplashScreen()
{
}

BehaviourSplashScreen::BehaviourSplashScreen(const BehaviourSplashScreen& other) : Behaviour(other)
{
	*this = other;
}

// Create a clone of the current component
BehaviourSplashScreen BehaviourSplashScreen::Clone() const
{
	return BehaviourSplashScreen(*this);
}

bool BehaviourSplashScreen::operator==(BehaviourSplashScreen const& other) const
{
	if (mTotalScreenTime == other.mTotalScreenTime &&
		mParentScene == other.mParentScene &&
		mNextScene == other.mNextScene &&
		mIsSkippable == other.mIsSkippable &&
		mNextScenePKG == other.mNextScenePKG &&
		mSwitchScene == other.mSwitchScene
		)
	{
		return true;
	}
	else
	{
		return false;
	}
}

void BehaviourSplashScreen::Read(rapidjson::Value& component)
{
	Behaviour::Read(component);

	if (component.HasMember("ScreenTime"))
	{
		mTotalScreenTime = GetMemberValue(component, "ScreenTime").GetFloat();
		mScreenTimer = mTotalScreenTime;
	}
	if (component.HasMember("ParentScene"))
	{
		mParentScene = GetMemberValue(component, "ParentScene").GetString();
	}

	if (component.HasMember("NextScene"))
	{
		mNextScene = GetMemberValue(component, "NextScene").GetString();
	}
	
	if (component.HasMember("NextScenePKG"))
	{
		mNextScenePKG = GetMemberValue(component, "NextScenePKG").GetString();
	}

	if (component.HasMember("IsSkippable"))
	{
		mIsSkippable = GetMemberValue(component, "IsSkippable").GetBool();
	}
	
	if (component.HasMember("SwitchScenePKG"))
	{
		mSwitchScene = GetMemberValue(component, "SwitchScenePKG").GetBool();
	}

	if (component.HasMember("SkippablePastPercent"))
	{
		mSkippablePastPercent = GetMemberValue(component, "SkippablePastPercent").GetFloat();
	}
}

void BehaviourSplashScreen::onInit()
{

}

void BehaviourSplashScreen::onUpdate(float dt)
{
	if (!Time::IsFrozen() && ParentECS()->ParentScene()->active)
	{
		if (mScreenTimer > 0)
		{
			// If dt stacked, likely because of loading, skip this update loop
			if (Time::DeltaTime() > (float)Time::TimeNums::MaxExpectedDT)
				return;

			if (ComponentExists<BehaviourFadeIn>())
			{
				if (!ParentHas<BehaviourFadeIn>().IsDone())
				{
					return;
				}
			}

			mScreenTimer -= Time::DeltaTime();

			// Skips on skip key if skippable
			if (mIsSkippable && (mTotalScreenTime - mScreenTimer > (mTotalScreenTime * ((float)mSkippablePastPercent / 100))) && 
				(Input::KeyPressed(GLFW_KEY_F) || 
				 Input::KeyPressed(GLFW_KEY_SPACE) || 
				 Input::KeyPressed(GLFW_KEY_ENTER) ||
				 Input::MousePressed(GLFW_MOUSE_BUTTON_1)))
			{
				FLSceneManager* scManager = FLEngine::Instance().Get<FLSceneManager>();

				if (!mSwitchScene)
				{
					// Deactivates its scene
					FLEngine::Instance().Get<FLSceneManager>()->deactivateScene(mParentScene);

					// Transitions to next scene
					FLEngine::Instance().Get<FLSceneManager>()->activateScene(mNextScene);
				}
				else
				{
					// Deactivates its scene
					FLEngine::Instance().Get<FLSceneManager>()->deactivateScene(mParentScene);

					scManager->SwitchScene(mNextScenePKG); //
				}
			}
		}
		if (mScreenTimer < 0)
		{
			//mScreenTimer = 0;
			FLSceneManager* scManager = FLEngine::Instance().Get<FLSceneManager>();

			if (!mSwitchScene)
			{
				if (ComponentExists<BehaviourFadeOut>())
				{
					ParentHas<BehaviourFadeOut>().IsActive() = true;

					if (!ParentHas<BehaviourFadeOut>().IsDone())
					{
						return;
					}
				}
	
				// Deactivates its scene
				FLEngine::Instance().Get<FLSceneManager>()->deactivateScene(mParentScene);

				// Transitions to next scene
				FLEngine::Instance().Get<FLSceneManager>()->activateScene(mNextScene);


			}
			else
			{
				if (ComponentExists<BehaviourFadeOut>())
				{
					ParentHas<BehaviourFadeOut>().IsActive() = true;

					if (!ParentHas<BehaviourFadeOut>().IsDone())
					{
						return;
					}
				}
				// Deactivates its scene
				FLEngine::Instance().Get<FLSceneManager>()->deactivateScene(mParentScene);

				scManager->SwitchScene(mNextScenePKG); //
			}
		}
	}
}

void BehaviourSplashScreen::TriggerNextLayer()
{
	mScreenTimer = -1;
}


void BehaviourSplashScreen::onExit()
{
}

void BehaviourSplashScreen::Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer)
{
	BehaviourSplashScreen& beh = *this;

	writer.StartObject();
	writer.Key("type");
	writer.String(beh.Name().data());

	writer.Key("Curr");
	writer.Int(-1);

	writer.Key("Next");
	writer.Int(0);

	writer.Key("ScreenTime");
	writer.Double(mTotalScreenTime);

	writer.Key("ParentScene");
	writer.String(mParentScene.c_str());

	writer.Key("NextScene");
	writer.String(mNextScene.c_str());

	writer.Key("NextScenePKG");
	writer.String(mNextScenePKG.c_str());

	writer.Key("IsSkippable");
	writer.Bool(mIsSkippable);

	writer.Key("SkippablePastPercent");
	writer.Double(mSkippablePastPercent);

	writer.Key("SwitchScenePKG");
	writer.Bool(mSwitchScene);

	writer.EndObject();
}