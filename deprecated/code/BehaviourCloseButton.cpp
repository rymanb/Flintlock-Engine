//------------------------------------------------------------------------------
//
// File Name:	BehaviourCloseButton.cpp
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
#include "BehaviourCloseButton.h"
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


BehaviourCloseButton::BehaviourCloseButton(EntityID id)
	: Behaviour(id, BehaviourType::CloseButton) // Type can be set only during construction.
{

}


BehaviourCloseButton::~BehaviourCloseButton()
{
}

BehaviourCloseButton::BehaviourCloseButton(const BehaviourCloseButton& other) : Behaviour(other)
{
	*this = other;
}

// Create a clone of the current component
BehaviourCloseButton BehaviourCloseButton::Clone() const
{
	return BehaviourCloseButton(*this);
}

void BehaviourCloseButton::Init()
{

}
void BehaviourCloseButton::onInit()
{
	if (ComponentExists<Collider>())
	{
		//ParentHas<Collider>().CollisionEvent().Subscribe([this](ColliderPtr obj2) {OnCollide(obj2); }, ActionType::onStart);	
		ParentHas<Collider>().CollisionEvent().SubscribeMember(BehaviourCloseButton, OnCollide, "Collider");
	}

}

void BehaviourCloseButton::onUpdate(float dt)
{
	(dt);
		switch (StateCurr())
		{
		case pInvalid:
			break;
		}
}

void BehaviourCloseButton::onExit()
{
	if (ComponentExists<Collider>())
	{
		ParentHas<Collider>().CollisionEvent().Unsubscribe([this](ColliderPtr obj2) {OnCollide(obj2); });
	}
}

void BehaviourCloseButton::Shutdown()
{
	onExit();
}

void BehaviourCloseButton::OnCollide(ColliderPtr obj2)
{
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
						FLSceneManager* manager = FLEngine::Instance().Get<FLSceneManager>();
						manager->Restart() = true;
						manager->Stop() = true;
					}
					else if (Input::MousePressed(GLFW_MOUSE_BUTTON_LEFT)) // On release
					{
						
					}
					else // On hover
					{
						
					}
				}
			}
		}
	}
}

