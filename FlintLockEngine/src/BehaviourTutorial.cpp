//------------------------------------------------------------------------------
//
// File Name:	BehaviourTutorial.cpp
// Author(s):	Anthon Ried
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "Behaviour.h"
#include "BehaviourTutorial.h"
#include "FLEngine.h"
#include "IComponentManager.h"
#include "FLControllerInput.h"
#include "FLTutorialManager.h"

typedef enum States
{
	pInvalid = -1,

}States;



BehaviourTutorial::BehaviourTutorial(EntityID id)
	: Behaviour(id, BehaviourType::stub) // Type can be set only during construction.
	, mKey()
	, mTimer(0.50f)
{
}


BehaviourTutorial::~BehaviourTutorial()
{
}

BehaviourTutorial::BehaviourTutorial(const BehaviourTutorial& other) : Behaviour(other)
{
	*this = other;
}

BehaviourTutorial& BehaviourTutorial::operator=(const BehaviourTutorial& other)
{
	Behaviour::operator=(other);
	// Add specific variables
	mKey = other.mKey;
	mTimer = other.mTimer;
	return *this;
}

void BehaviourTutorial::Read(rapidjson::Value& stream)
{
	Behaviour::Read(stream);
	/// Read specific variavles
	if (stream.HasMember("Key"))
	{
		mKey = GetMemberValue(stream, "Key").GetString();
	}
}


void BehaviourTutorial::Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer)
{
	BehaviourTutorial& beh = *this;

	writer.StartObject();

	// Write variables
	// Key with name
	// Then write variable

	writer.Key("Key");
	writer.String(mKey.c_str());

	writer.EndObject();
}

// Create a clone of the current component
ComponentPtr BehaviourTutorial::Clone() const
{
	return new BehaviourTutorial(*this);
}

void BehaviourTutorial::Init()
{
	SubscribeEvent();
}


void BehaviourTutorial::onInit()
{
	if (StateCurr() == pInvalid)
	{

	}
}

void BehaviourTutorial::onUpdate(float dt)
{
	(dt);
		switch (StateCurr())
		{
		case pInvalid:
			break;
		}

		glm::vec3 camPos(1.0f);
		Camera* camera = FLEngine::Instance().Get<FLCameraController>()->GetCamera("default");
		if (camera)
			camPos = camera->GetTranslationVec3();

		ParentHas<Transform>().Translation().Set(camPos.x, camPos.y);
		FLTutorialManager* tutorialManager = FLEngine::Instance().Get<FLTutorialManager>();


		if (mTimer > 0)
		{
			tutorialManager->SetTutorialFlag(true);
			mTimer -= Time::UnscaledDt();
			return;
		}
		tutorialManager->SetTutorialFlag(false);
		if (mKey == "ReloadTutorial")
		{
			if (Input::KeyPressed(GLFW_KEY_R) || Input::KeyPressed(GLFW_KEY_SPACE))
			{
				ParentHas<Sprite>().SetActiveFlag(false);
				if (Time::Slowed())
				{
					Time::HoldSlowdown() = false;
				}
				else
				{
					DestroyParentEntity(true);
				}
			}
		}
		if (mKey == "ShootingTutorial")
		{
			if (Input::MousePressed(GLFW_MOUSE_BUTTON_1))
			{
				ParentHas<Sprite>().SetActiveFlag(false);
				if (Time::Slowed())
				{
					Time::HoldSlowdown() = false;
				}
				else
				{
					DestroyParentEntity(true);
				}
			}
		}
		if (mKey == "PickupTutorial")
		{
			if (Input::MouseReleased(GLFW_MOUSE_BUTTON_RIGHT))
			{
				ParentHas<Sprite>().SetActiveFlag(false);
				if (Time::Slowed())
				{
					Time::HoldSlowdown() = false;
				}
				else
				{
					DestroyParentEntity(true);
				}
			}
		}
		if (mKey == "AbilityTutorial")
		{
			if (Input::MousePressed(GLFW_MOUSE_BUTTON_1))
			{
				ParentHas<Sprite>().SetActiveFlag(false);
				if (Time::Slowed())
				{
					Time::HoldSlowdown() = false;
				}
				else
				{
					DestroyParentEntity(true);
				}
			}
		}

}

void BehaviourTutorial::onExit()
{
}

void BehaviourTutorial::Shutdown()
{
	UnSubscribeEvent();
}


void BehaviourTutorial::OnHurtBoxCollide(ColliderPtr obj2)
{
	if (obj2)
	{
	}
}

void BehaviourTutorial::OnEnvironmentCollide(ColliderPtr obj2)
{
	if (obj2)
	{
	}
}

void BehaviourTutorial::OnCollide(ColliderPtr obj2)
{
	if (obj2)
	{
	}
}
