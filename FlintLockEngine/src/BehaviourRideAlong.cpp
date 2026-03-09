//------------------------------------------------------------------------------
//
// File Name:	BehaviourRideAlong.cpp
// Author(s):	Riley Durbin
// Class: GAM 250
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "Behaviour.h"
#include "StubBehaviour.h"
#include "FLEngine.h"
#include "IComponentManager.h"
#include "BehaviourRideAlong.h"


typedef enum States
{
	pInvalid = -1,

}States;



BehaviourRideAlong::BehaviourRideAlong(EntityID id)
	: Behaviour(id, BehaviourType::RideAlong) // Type can be set only during construction.
	, mDriverID(-1)
	, mLifeTime(0)
	, mCurrLifeTimer(0)
	, mIsPersistent(false)
{
}


BehaviourRideAlong::~BehaviourRideAlong()
{
}

BehaviourRideAlong::BehaviourRideAlong(const BehaviourRideAlong& other) : Behaviour(other)
{
	*this = other;
}

BehaviourRideAlong& BehaviourRideAlong::operator=(const BehaviourRideAlong& other)
{
	Behaviour::operator=(other);
	// Add specific variables
	mDriverID = other.mDriverID;
	mLifeTime = other.mLifeTime;
	mCurrLifeTimer = other.mCurrLifeTimer;
	mIsPersistent = other.mIsPersistent;

	return *this;
}

bool BehaviourRideAlong::operator==(BehaviourRideAlong const& other) const
{
	if (mDriverID == other.mDriverID &&
		mLifeTime == other.mLifeTime &&
		mCurrLifeTimer == other.mCurrLifeTimer &&
		mIsPersistent == other.mIsPersistent)
	{
		return true;
	}
	else
	{
		return false;
	}
}

void BehaviourRideAlong::SetDriver(EntityID driverID)
{
	mDriverID = driverID;
	EntityNames name = ParentECS()->EManager().GetNameByID(driverID);

	if (!name.empty())
	{
		mOriginalDriverName = name;
	}

	if (!ParentECS()->EManager().EntityExists(mDriverID)) // If driver ID is invalid, logs a trace message
	{
		Trace::log("Tried to set the driver of the ride along behaviour for entity " + std::to_string(static_cast<int>(ID())) + " to invalid ID " + std::to_string(static_cast<int>(driverID)));
	}
}

void BehaviourRideAlong::Read(rapidjson::Value& stream)
{
	Behaviour::Read(stream);
	/// Read specific variavles
	if (stream.HasMember("LifeTime"))
	{
		mLifeTime = GetMemberValue(stream, "LifeTime").GetFloat();
	}
	if (stream.HasMember("IsPersistent"))
	{
		mIsPersistent = GetMemberValue(stream, "IsPersistent").GetBool();
	}
}


void BehaviourRideAlong::Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer)
{
	BehaviourRideAlong& beh = *this;

	writer.StartObject();

	writer.StartObject();
	writer.Key("type");
	writer.String(beh.Name().data());


	writer.Key("LifeTime");
	writer.Double(mLifeTime);

	writer.Key("IsPersistent");
	writer.Bool(mIsPersistent);

	writer.EndObject();
}

// Create a clone of the current component
ComponentPtr BehaviourRideAlong::Clone() const
{
	return new BehaviourRideAlong(*this);
}

void BehaviourRideAlong::Init()
{
	SubscribeEvent();

	mCurrLifeTimer = mLifeTime; // Sets life timer to full, for counting down
}


void BehaviourRideAlong::onInit()
{
	if (StateCurr() == pInvalid)
	{

	}
}

void BehaviourRideAlong::onUpdate(float dt)
{
	// If driver entity exists
	if (ParentECS()->EManager().EntityExists(mDriverID))
	{
		// Gets parent transform, and the transform of the entity (driver) it follows
		Transform& parentTransform = ParentHas<Transform>();
		if (ComponentExists<Transform>(mDriverID)) // Does this compenent exist? Or is Driver dead?
		{
			Transform& driverTransform = ParentHas<Transform>(mDriverID);
			parentTransform.Translation() = driverTransform.Translation();
		}
	}
	EntityNames name = ParentECS()->EManager().GetNameByID(mDriverID);


	if (!name.empty())
	{
		if (name != mOriginalDriverName)
		{
			DestroyParentEntity(true);
		}
	}

	if (mIsPersistent == false)
	{
		mCurrLifeTimer -= Time::DeltaTime();
		if (mCurrLifeTimer < 0)
		{
			DestroyParentEntity(true);
		}
	}

}

void BehaviourRideAlong::onExit()
{
}

void BehaviourRideAlong::Shutdown()
{
	UnSubscribeEvent();
}




void BehaviourRideAlong::OnHurtBoxCollide(ColliderPtr obj2)
{
	if (obj2)
	{
	}
}

void BehaviourRideAlong::OnEnvironmentCollide(ColliderPtr obj2)
{
	if (obj2)
	{
	}
}

void BehaviourRideAlong::OnCollide(ColliderPtr obj2)
{
	if (obj2)
	{
	}
}

