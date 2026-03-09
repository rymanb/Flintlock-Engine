//------------------------------------------------------------------------------
//
// File Name:	BehaviourParallax.cpp
// Author(s):	Anthon Ried
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "Behaviour.h"
#include "BehaviourParallax.h"
#include "FLEngine.h"
#include "FLGraphics.h"
#include "IComponentManager.h"
#define _USE_MATH_DEFINES
#include <math.h>
#include "FLOptions.h" // Toggling screen shake on/off
#include "Transform.h"
#include "FLCameraController.h"
//credits https://easings.net/#easeOutElastic

typedef enum States
{
	pInvalid = -1,

}States;



BehaviourParallax::BehaviourParallax(EntityID id)
	: Behaviour(id, BehaviourType::ScreenShake) // Type can be set only during construction.
	, mOriginalPosition({0,0})
	, mParallaxFactor(0)
{
}


BehaviourParallax::~BehaviourParallax()
{
}

BehaviourParallax::BehaviourParallax(const BehaviourParallax& other) : Behaviour(other)
{
	*this = other;
}

BehaviourParallax& BehaviourParallax::operator=(const BehaviourParallax& other)
{
	Behaviour::operator=(other);
	// Add specific variables
	mOriginalPosition = other.mOriginalPosition;
	mParallaxFactor = other.mParallaxFactor;
	mTrackingObject = other.mTrackingObject;

	return *this;
}

void BehaviourParallax::Read(rapidjson::Value& stream)
{
	Behaviour::Read(stream);
	/// Read specific variavles

	if (stream.HasMember("ParallaxFactor"))
		mParallaxFactor = GetMemberValue(stream, "ParallaxFactor").GetFloat();

	if (stream.HasMember("FollowPlayer") && stream["FollowPlayer"].GetBool() == true)
	{
		mTrackingObject = TrackingObject::PLAYER;
	}

	if (stream.HasMember("FollowCursor") && stream["FollowCursor"].GetBool() == true)
	{
		mTrackingObject = TrackingObject::CURSOR;
	}
}


void BehaviourParallax::Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer)
{
	BehaviourParallax& beh = *this;

	writer.StartObject();

	// Write variables
	// Key with name
	// Then write variable

	writer.Key("type");
	writer.String(beh.Name().data());

	writer.Key("ParallaxFactor");
	writer.Double(mParallaxFactor);

	if (mTrackingObject == TrackingObject::CURSOR)
	{
		writer.Key("FollowCursor");
		writer.Bool(true);
	}
	else if (mTrackingObject == TrackingObject::PLAYER)
	{
		writer.Key("FollowPlayer");
		writer.Bool(true);
	}

	writer.EndObject();
}

// Create a clone of the current component
ComponentPtr BehaviourParallax::Clone() const
{
	return new BehaviourParallax(*this);
}

void BehaviourParallax::Init()
{
	SubscribeEvent();
	if (ComponentExists<Transform>())
	{
		mOriginalPosition = ParentHas<Transform>().Translation().glm();
		mOriginalPosition = glm::vec2(0, 0);
	}

	if (mTrackingObject == TrackingObject::PLAYER)
	{
		EntityID playerID = ParentECS()->EManager().GetIDByName("PlayerParent");

		if (ComponentExists<Transform>(playerID))
		{
			Transform& transform = ParentHas<Transform>(playerID);
			mOriginalPosition = transform.Translation().glm();
		}
	}
}


void BehaviourParallax::onInit()
{

}

void BehaviourParallax::onUpdate(float dt)
{
	(dt);

	if (ComponentExists<Transform>())
	{
		glm::vec2 parentTranslation = ParentHas<Transform>().Translation().glm();

		glm::vec2 trackPos = { 0,0 };
		if (mTrackingObject == TrackingObject::CURSOR)
		{
			trackPos = Input::Instance().MouseTranslation();
			glm::vec2 parentToObject = { -parentTranslation.x + trackPos.x, -parentTranslation.y + trackPos.y };
			glm::vec2 result = mOriginalPosition + (parentToObject * mParallaxFactor);
			ParentHas<Transform>().Translation() = vector2D(result.x, result.y);
		}
		else if (mTrackingObject == TrackingObject::PLAYER)
		{
			EntityID playerID = ParentECS()->EManager().GetIDByName("PlayerParent");

			if (ComponentExists<Transform>(playerID))
			{
				Camera* camera = FLEngine::Instance().Get<FLCameraController>()->GetMainCamera();
				if (camera)
				{
					Transform& playerTransform = ParentHas<Transform>(playerID);
					Transform& objectTransform = ParentHas<Transform>();

					//glm::vec2 playerPos = playerTransform.Translation().glm();
					glm::vec2 playerPos = glm::vec2(camera->GetTranslationVec3().x , camera->GetTranslationVec3().y);
					glm::vec2 objectPos = objectTransform.Translation().glm();

					glm::vec2 objectOriginToPlayer = { -mOriginalPosition.x + playerPos.x, -mOriginalPosition.y + playerPos.y };
					glm::vec2 result = playerPos + ((-objectOriginToPlayer) * mParallaxFactor);
					ParentHas<Transform>().Translation() = vector2D(result.x, result.y);
				}
			}
		}
	}
}

void BehaviourParallax::onExit()
{
}

void BehaviourParallax::Shutdown()
{

}


void BehaviourParallax::OnHurtBoxCollide(ColliderPtr obj2)
{
	if (obj2)
	{
	}
}

void BehaviourParallax::OnEnvironmentCollide(ColliderPtr obj2)
{
	if (obj2)
	{
	}
}

void BehaviourParallax::OnCollide(ColliderPtr obj2)
{
	if (obj2)
	{
	}
}
