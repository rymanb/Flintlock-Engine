//------------------------------------------------------------------------------
//
// File Name:	BehaviourAudioTrigger.cpp
// Author(s):	Riley Durbin
// Class: GAM 250
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "Behaviour.h"
#include "BehaviourAudioTrigger.h"
#include "FLEngine.h"
#include "IComponentManager.h"
#include "Collider.h"
#include "Component.h"
#include "Tag.h"
#include "FLSound.h"
#include "Audio.h"

typedef enum States
{
	pInvalid = -1,

}States;

// RILEY NOTE: This behaviour is set up specifically to switch track d's music segments


BehaviourAudioTrigger::BehaviourAudioTrigger(EntityID id)
	: Behaviour(id, BehaviourType::AudioTrigger) // Type can be set only during construction.
	, mTriggered(false)
{
}


BehaviourAudioTrigger::~BehaviourAudioTrigger()
{
}

BehaviourAudioTrigger::BehaviourAudioTrigger(const BehaviourAudioTrigger& other) : Behaviour(other)
{
	*this = other;
}



BehaviourAudioTrigger& BehaviourAudioTrigger::operator=(const BehaviourAudioTrigger& other)
{
	Behaviour::operator=(other);
	mStateGroupName = other.mStateGroupName;
	mTriggered = other.mTriggered;
	mEntityToEffectName = other.mEntityToEffectName;
	mSwitchToStateName = other.mSwitchToStateName;
	mTriggerType = other.mTriggerType;
	mEventName = other.mEventName;

	return *this;
}

bool BehaviourAudioTrigger::operator==(BehaviourAudioTrigger const& other) const
{
	if (mStateGroupName == other.mStateGroupName &&
		mTriggered == other.mTriggered &&
		mEntityToEffectName == other.mEntityToEffectName &&
		mSwitchToStateName == other.mSwitchToStateName &&
		mTriggerType == other.mTriggerType &&
		mEventName == other.mEventName)
	{
		return true;
	}
	else
	{
		return false;
	}
}

void BehaviourAudioTrigger::Read(rapidjson::Value& stream)
{
	Behaviour::Read(stream);

	/// Read specific variavles
	if (stream.HasMember("StateGroupName"))
	{
		mStateGroupName = GetMemberValue(stream, "StateGroupName").GetString();
	}

	if (stream.HasMember("SwitchToStateName"))
	{
		mSwitchToStateName = GetMemberValue(stream, "SwitchToStateName").GetString();
	}

	if (stream.HasMember("EntityToEffectName"))
	{
		mEntityToEffectName = GetMemberValue(stream, "EntityToEffectName").GetString();
	}

	if (stream.HasMember("TriggerType"))
	{
		mTriggerType = GetMemberValue(stream, "TriggerType").GetString();
	}

	if (stream.HasMember("EventName"))
	{
		mEventName = GetMemberValue(stream, "EventName").GetString();
	}
}


void BehaviourAudioTrigger::Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer)
{
	BehaviourAudioTrigger& beh = *this;

	writer.StartObject();

	writer.Key("type");
	writer.String(beh.Name().data());

	writer.Key("StateGroupName");
	writer.String(mStateGroupName.c_str());

	writer.Key("SwitchToStateName");
	writer.String(mSwitchToStateName.c_str());

	writer.Key("EntityToEffectName");
	writer.String(mEntityToEffectName.c_str());

	writer.Key("TriggerType");
	writer.String(mTriggerType.c_str());

	writer.Key("EventName");
	writer.String(mEventName.c_str());

	writer.EndObject();
}

// Create a clone of the current component
ComponentPtr BehaviourAudioTrigger::Clone() const
{
	return new BehaviourAudioTrigger(*this);
}

void BehaviourAudioTrigger::Init()
{
	SubscribeEvent();
}


void BehaviourAudioTrigger::onInit()
{
	if (StateCurr() == pInvalid)
	{

	}
}

void BehaviourAudioTrigger::onUpdate(float dt)
{
	(dt);
		switch (StateCurr())
		{
		case pInvalid:
			break;
		}


}

void BehaviourAudioTrigger::onExit()
{
}

void BehaviourAudioTrigger::Shutdown()
{
	UnSubscribeEvent();
}



void BehaviourAudioTrigger::OnHurtBoxCollide(ColliderPtr obj2)
{
	if (obj2)
	{
	}
}

void BehaviourAudioTrigger::OnEnvironmentCollide(ColliderPtr obj2)
{
	if (obj2)
	{
	}
}

void BehaviourAudioTrigger::OnCollide(ColliderPtr obj2)
{
	if (obj2)
	{
		if (obj2->ComponentExists<Tag>())
		{
			Tag& otherTag = obj2->ParentHas<Tag>();
			if (otherTag.HasTag("Player")) //  Colliding with the player (only player triggers it)
			{
				if (mTriggered == false) // Only triggers once
				{
					if ((mEntityToEffectName.empty() == false)) // Prevents getting an entity with no name
					{
						// gets the entity to use the trigger with
						ECS* parentEcs = Manager()->ParentECS();

						EntityID entityToEffectID = parentEcs->EManager().GetIDByName(mEntityToEffectName.c_str());

						if (parentEcs->HasComponent<Audio>(entityToEffectID))
						{
							Audio& au = parentEcs->GetComponentFrommanager<Audio>(entityToEffectID); // gets audio component

							if (mTriggerType == "State")
							{
								AK::SoundEngine::SetState(mStateGroupName.c_str(), mSwitchToStateName.c_str());    // Triggers event on the entity's wwise GOID
							}
							else if (mTriggerType == "Event")
							{
								AK::SoundEngine::PostEvent(mEventName.c_str(), au.GO_ID());    // Triggers event on the entity's wwise GOID
							}
						}
					}

					mTriggered = true; // Sets bool to ensure only triggering once
				}
			}
		}
	}
}
