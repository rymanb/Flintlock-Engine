//------------------------------------------------------------------------------
//
// File Name:	BehaviourExitDoor.cpp
// Author(s):	Anthon Reid 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#include "stdafx.h"
#include "Behaviour.h"
#include "BehaviourExitDoor.h"
#include "FLEngine.h"
#include "IComponentManager.h"
#include "Sprite.h"
#include "FLEngine.h"
#include "FLCameraController.h"
#include "IComponentManager.h"
#include "Camera.h"
#include "Tag.h"
#include "FrameIndex.h"
#include "ColliderEnvironment.h"
#include "ColliderHurt.h"


#include "Random.h"
#include "FLEventList.h"
#include "FLSceneManager.h"

typedef enum States
{
	pInvalid = -1,

}States;



BehaviourExitDoor::BehaviourExitDoor(EntityID id)
	: Behaviour(id, BehaviourType::Door) // Type can be set only during construction.
	, mHasExited(false)
{
}


BehaviourExitDoor::~BehaviourExitDoor()
{
}

BehaviourExitDoor::BehaviourExitDoor(const BehaviourExitDoor& other) : Behaviour(other)
{
	*this = other;
}

// Create a clone of the current component
ComponentPtr BehaviourExitDoor::Clone() const
{
	return new BehaviourExitDoor(*this);
}

void BehaviourExitDoor::Init()
{
	SubscribeEvent();
}

void BehaviourExitDoor::onInit()
{

	if (StateCurr() == pInvalid)
	{

	}
}

void BehaviourExitDoor::onUpdate(float dt)
{
	(dt);
		switch (StateCurr())
		{
		case pInvalid:
			break;
		}
}

void BehaviourExitDoor::onExit()
{

}


void BehaviourExitDoor::Shutdown()
{
	UnSubscribeEvent();
}


void BehaviourExitDoor::OnCollide(ColliderPtr obj2)
{
	if (obj2)
	{
		if (ParentECS()->EManager().EntityExists(obj2->ID()))
		{
			ColliderPtr obj1 = &ParentHas<Collider>();

			if (obj1)
			{
				ECSPtr ecs = obj1->Manager()->ParentECS();

				if (obj2->ComponentExists<Tag>())
				{
					Tag& other = obj2->ParentHas<Tag>();

					if (other.ETag() == "Player")
					{
						if (mHasExited == false)
						{
							EventList::LevelFinishEvent().Invoke(1);
							mHasExited = true;
						}
					}
				}
			}
		}
	}
}

void BehaviourExitDoor::OnEnvironmentCollide(ColliderPtr obj2)
{

}


void PlayerWin(int i);
