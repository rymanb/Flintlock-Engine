//------------------------------------------------------------------------------
//
// File Name:	BehaviourCursor.cpp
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
#include "BehaviourCursor.h"
#include "FLEngine.h"
#include "IComponentManager.h"
#include "Collider.h"
#include "FLInput.h"

#include "AmmoPool.h"

enum class States
{
	pInvalid = -1,
	pIdle = 0

}States;



BehaviourCursor::BehaviourCursor(EntityID id)
	: Behaviour(id, BehaviourType::Cursor) // Type can be set only during construction.
{
}


BehaviourCursor::~BehaviourCursor()
{
}

BehaviourCursor::BehaviourCursor(const BehaviourCursor& other) : Behaviour(other)
{
	*this = other;
}

// Create a clone of the current component
ComponentPtr BehaviourCursor::Clone() const
{
	return new BehaviourCursor(*this);
}

void BehaviourCursor::onInit()
{
	if (StateCurr() == int(States::pInvalid))
	{

	}
	if (ComponentExists<Collider>())
	{

	}
}

void BehaviourCursor::onUpdate(float dt)
{
	//(dt);
	//switch (StateCurr())
	//{
	//	case int(States::pInvalid) :
	//		break;
	//	case int(States::pIdle) :



	//}

	if (ComponentExists<Transform>())
	{
		// Sets position to mouse position
		glm::vec2 mousePos = Input::MouseTranslationInWorld();
		vector2D& parentPos = ParentHas<Transform>().Translation();
		parentPos.Set(mousePos.x, mousePos.y);
	}

	
}

void BehaviourCursor::onExit()
{
}
