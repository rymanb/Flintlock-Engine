//------------------------------------------------------------------------------
//
// File Name:	BehaviourButton.cpp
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
#include "BehaviourButton.h"
#include "FLEngine.h"
#include "IComponentManager.h"
#include "Sprite.h"
#include "Collider.h"
#include "ColliderHurt.h"
#include "Tag.h"
#include "FLInput.h"
#include "SoundEngine/Common/FLSound.h"
#include <../AK/SoundEngine/Common/AkSoundEngine.h>                // Sound engine
#include <../Win32/AkFilePackageLowLevelIOBlocking.h>                   // Sample low-level I/O implementation
#include "FLEventList.h" // Player win event
#include "FLSceneManager.h" // Switching to win screen
#include "FLEvent.h"

typedef enum States
{
	pInvalid = -1,
	pIdle = 0

}States;
// cursor state
// 

void BehaviourButton::Read(rapidjson::Value& component)
{
	if (component.HasMember("Curr"))
		StateCurr() = GetMemberValue(component, "Curr").GetInt();
	if (component.HasMember("Next"))
		StateNext() = GetMemberValue(component, "Next").GetInt();
}

BehaviourButton::BehaviourButton(EntityID id)
	: Behaviour(id, BehaviourType::Button) // Type can be set only during construction.
	, isColliding()
	, ogScale()
{
	ogScale.Set(0, 0);
}


BehaviourButton::~BehaviourButton()
{
}

BehaviourButton::BehaviourButton(const BehaviourButton& other) : Behaviour(other)
{
	*this = other;
}

// Create a clone of the current component
BehaviourButton BehaviourButton::Clone() const
{
	return BehaviourButton(*this);
}

void BehaviourButton::Init()
{

}
void BehaviourButton::onInit()
{
	if (ComponentExists<Collider>())
	{
		/* Old collider code
		Collider& collider = ParentHas<Collider>();
		collider.SetCollisionHandler(CollisionHandler);
		*/
		//ParentHas<Collider>().CollisionEvent().Subscribe([this](ColliderPtr obj2) {OnCollide(obj2); }, ActionType::onStart);
		ParentHas<Collider>().CollisionEvent().SubscribeMember(BehaviourButton, OnCollide, "Collider");
		
	}
	//EventList::Instance().PlayerWinEvent().Subscribe([this](int i = 0) {PlayerWin(i); }, ActionType::onStart);
	EventList::Instance().PlayerWinEvent().SubscribeMember(BehaviourButton, PlayerWin, "PlayerWin");

	if (ComponentExists<Transform>())
	{
		ogScale = ParentHas<Transform>().Scale();
	}
}

void BehaviourButton::onUpdate(float dt)
{
	(dt);
		switch (StateCurr())
		{
		case pInvalid:
			break;
		}

	//if (EventList::PlayerWinEvent().IsActive())
	//{
	//	EventList::PlayerWinEvent().Run();
	//}
}

void BehaviourButton::onExit()
{
	if (ComponentExists<Collider>())
	{
		ParentHas<Collider>().CollisionEvent().Unsubscribe([this](ColliderPtr obj2) {OnCollide(obj2); });
		EventList::Instance().PlayerWinEvent().Unsubscribe([this](int i = 0) {PlayerWin(i); });
	}
}

void BehaviourButton::Shutdown()
{
	onExit();
}

void BehaviourButton::OnCollide(ColliderPtr obj2)
{
	UNREFERENCED_PARAMETER(obj2);
	//ParentHas<Sprite>().SetTint(glm::vec4(2, 5, 2, 0));
	//printf("Deez");
	//AK::SoundEngine::PostEvent("PLAY_AMBIENCE", FLSound::UniversalGOID());
	if (obj2)
	{
		if (ComponentExists<Collider>())
		{
			if (obj2->ComponentExists<Tag>())
			{
				Tag& other = obj2->ParentHas<Tag>();

				if (other.ETag() == "Cursor")
				{
					// On click
					if (Input::MouseReleased(GLFW_MOUSE_BUTTON_LEFT))
					{
						//FLEngine::Instance().Get<FLSceneManager>()->activateScene("Glory Screen");
						EventList::PlayerWinEvent().Invoke(1);
					}
					else if (Input::MousePressed(GLFW_MOUSE_BUTTON_LEFT)) // On release
					{
						if (ComponentExists<Transform>())
						{
							vector2D& scale = ParentHas<Transform>().Scale();
							scale._x += 5 * Time::DeltaTime();
						}
					}
					else // On hover
					{
						if (ComponentExists<Transform>())
						{
							vector2D& scale = ParentHas<Transform>().Scale();
							scale._x -= 5 * Time::DeltaTime();
						}
					}
				}
			}
		}
	}
	
	if (obj2)
	{
		if (ComponentExists<Collider>() || ComponentExists<ColliderHurt>()) // checks if it has either collider
		{
			if (obj2->ComponentExists<Tag>())
			{
				Tag& other = obj2->ParentHas<Tag>();

				if (other.ETag() == "Player")
				{
					EventList::PlayerWinEvent().Invoke(1);
				}
			}
		}
	}
}

void BehaviourButton::PlayerWin(int dontNeed = 0)
{
	FLSceneManager* scManager = FLEngine::Instance().Get<FLSceneManager>();

	// Deactivates other scenes
	FLEngine::Instance().Get<FLSceneManager>()->deactivateScene("Main Game");
	FLEngine::Instance().Get<FLSceneManager>()->deactivateScene("Main Menu");
	FLEngine::Instance().Get<FLSceneManager>()->deactivateScene("InGame UI");
	FLEngine::Instance().Get<FLSceneManager>()->deactivateScene("Background");

	FLEngine::Instance().Get<FLCameraController>()->GetMainCamera()->SetTranslationXY(0, 0);

	// Activates win scene
	FLEngine::Instance().Get<FLSceneManager>()->activateScene("Glory Screen");

}

