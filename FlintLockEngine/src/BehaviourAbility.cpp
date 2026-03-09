//------------------------------------------------------------------------------
//
// File Name:	BehaviorBlock.cpp
// Author(s):	Anthon Reid & David Porter
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#include "stdafx.h"
#include "Collider.h"
#include "Component.h"
#include "BehaviourAbility.h"
#include "AbilityManager.h"
#include "FLSound.h"                            // Universal GOID
#include "ColliderHurt.h"
#include "Tag.h"




BehaviourAbility::BehaviourAbility(EntityID parent)
	: Behaviour(parent, BehaviourType::Ability)
{
}

BehaviourAbility::BehaviourAbility(const BehaviourAbility& other) : Behaviour(other)
{
	*this = other;
}

void BehaviourAbility::Read(rapidjson::Value& stream)
{
}

void BehaviourAbility::Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer)
{
}

BehaviourAbility BehaviourAbility::Clone() const
{
	return BehaviourAbility(*this);
}


void BehaviourAbility::Init()
{
	SubscribeEvent();
}


void BehaviourAbility::onInit()
{
	
}

void BehaviourAbility::onUpdate(float dt)
{
	ParentHas<AbilityManager>().Action();
}

void BehaviourAbility::onExit()
{
	
}

void BehaviourAbility::Shutdown()
{
	UnSubscribeEvent();
}


//Private Function:
void BehaviourAbility::OnEnvironmentCollide(ColliderPtr obj2)
{
}

void BehaviourAbility::OnHurtBoxCollide(ColliderPtr obj2)
{
	if (obj2)
	{
		if (ParentECS()->EManager().EntityExists(obj2->ID()))
		{
			ColliderPtr obj1 = &ParentHas<ColliderHurt>();

			if (obj1)
			{

				if (obj2->ComponentExists<Tag>())
				{
					Tag& other = obj2->ParentHas<Tag>();

					if (ComponentExists<AbilityManager>())
					{
						AbilityManager& ab = ParentHas<AbilityManager>();
						
						// SFX, and any logic, for slash,jh
						// Note that this plays a ton right now
						if (ab.Type() == AbilityManager::AbilityType::Slash && other.ETag() == "Enemy Bullet")
						{
							if (ComponentExists<AbilityManager>())
							{
								AK::SoundEngine::PostEvent(ab.OnHitSFX().c_str(), FLSound::UniversalGOID());
							}
						}
					}

				}
			}
		}
	}

}

