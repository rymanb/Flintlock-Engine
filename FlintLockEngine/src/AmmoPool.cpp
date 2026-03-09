#//------------------------------------------------------------------------------
//
// File Name:	AmmoPool.cpp
// Author(s):	Anthon Reid 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#include "stdafx.h"
#include "Component.h"
#include "AmmoPool.h"
#include "FLPlayerAnalytics.h"
#include "FLEngine.h"
 // Check if it's on player
#include <../AK/SoundEngine/Common/AkTypes.h>
#include "Audio.h"
#include "FLSound.h"


AmmoPool::AmmoPool(EntityID parent)
	: Pool(parent, pType::pAmmo) // Type can be set only during construction.
	, mType(AmmoType::aNormal)
	, mMaxCharge(0)
	, mCurrCharge(-1)
{
}


AmmoPool::AmmoPool(const AmmoPool& other) : Pool(other)
{
	*this = other;
}

AmmoPool& AmmoPool::operator=(const AmmoPool& other)
{
	// Copy data from other to this.
	// this->member = other.member;
	Pool::operator=(other);
	PoolCurr() = other.PoolCurr();
	PoolMax() = other.PoolMax();
	mMaxCharge = other.mMaxCharge;
	mCurrCharge = other.mCurrCharge;
	mType = other.mType;
	return *this;
}

void AmmoPool::Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer)
{
	AmmoPool& pool = *this;

	writer.StartObject();
	writer.Key("type");
	writer.String(pool.TypeName().data());

	writer.Key("Max");
	writer.Int(pool.PoolMax());

	writer.EndObject();
}

AmmoPool::~AmmoPool()
{
}

void AmmoPool::Read(rapidjson::Value& component)
{
	if (component.HasMember("Max"))
		PoolMax() = GetMemberValue(component, "Max").GetInt();

	if (component.HasMember("Curr"))
		PoolCurr() = GetMemberValue(component, "Curr").GetInt();

	if (component.HasMember("MaxCharge"))
		mMaxCharge = GetMemberValue(component, "MaxCharge").GetInt();

	if (component.HasMember("CurrCharge"))
		mCurrCharge = GetMemberValue(component, "CurrCharge").GetInt();

	mType = AmmoType::aNormal;
}

void AmmoPool::UpdateAmmoType(AmmoType type)
{
	if (!mAmmo.count(type))
	{
		// SFX Ammo charge drop (looses current ammo charge, plays a sound based on charge level lost, then resets RTPC for charge)
		AK::SoundEngine::PostEvent("WEPCHRG_PLAY_DROPCHARGE", FLSound::UniversalGOID());

		EquipAmmoType(AmmoType::aNormal);
	}
}

void AmmoPool::EquipAmmoType(AmmoType type)
{
	if (mAmmo.count(type))
	{
		mIsEquipped.at(mType) = false;
		mIsEquipped.at(type) = true;
		mCurrCharge = 0;
		PoolCurr() = 0;
		mType = type;
		RecordAmmoType(type);
	}
}

void AmmoPool::RemoveAmmoType(AmmoType type)
{
	if (mAmmo.count(type))
	{
		mAmmo.erase(type);
	}
}

void AmmoPool::AddAmmoType(AmmoType type)
{
	if (!mAmmo.count(type))
	{
		mAmmo.emplace(type, 1);
		mIsEquipped.emplace(type, false);
	}
	else
	{
		mAmmo.at(type) = 2;
	}
}

bool AmmoPool::HasAmmoType(AmmoType type)
{
	auto ammoT = mAmmo.find(type);
	if (ammoT != mAmmo.end())
	{
		return true;
	}

	return false;
}

bool AmmoPool::ClipIsEmpty(AmmoType type)
{
	if (mAmmo.count(type))
	{
		if (mAmmo.at(type) == 0)
		{
			return true;
		}
	}

	return false;
}

int AmmoPool::AmmoTypeCount()
{
	return mAmmo.size();
}

void AmmoPool::RecordAmmoType(AmmoType type)
{
	FLPlayerAnalytics* playerAnalytics = FLEngine::Instance().Get<FLPlayerAnalytics>();

	switch (type)
	{
	case AmmoType::aNormal:
		playerAnalytics->IncreaseActionCount("Switched to Regular Ammo");
		break;
	case AmmoType::aExplosive:
		playerAnalytics->IncreaseActionCount("Switched to Explosive Ammo");
		break;
	case AmmoType::aSlow:
		playerAnalytics->IncreaseActionCount("Switched to Slow Ammo");
		break;
	case AmmoType::aShield:
		playerAnalytics->IncreaseActionCount("Switched to Shield Ammo");
		break;
	default:
		break;
	}
}

// Create a clone of the current component
AmmoPool& AmmoPool::Clone() const
{
	AmmoPool* newAmmoPool = new AmmoPool(*this);

	return *newAmmoPool;
}

void AmmoPool::onInit()
{
	AddAmmoType(mType);
	PoolCurr() = 10;

	int max = this->PoolMax();
}

void AmmoPool::onUpdate(float dt)
{
	// RILEY NOTE: Update Wwise rtpc when I have it

}

void AmmoPool::onExit()
{
}

