//------------------------------------------------------------------------------
//
// File Name:	ShieldPool.cpp
// Author(s):	Anthon Reid 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#include "stdafx.h"
#include "Component.h"
#include "ShieldPool.h"
#include "FLTime.h"
#include "HealthPool.h"

//Sound includes
#include <../AK/SoundEngine/Common/AkSoundEngine.h>                // Sound engine, type blocking
#include "../../Editor/Data/Audio/Wwise_IDs.h"    // IDs for events and such
#include "FLSound.h"                            // Universal GOID
#include <../Win32/AkFilePackageLowLevelIOBlocking.h>              // Sample low-level I/O implementation
#include "Audio.h"
#include <../AK/SoundEngine/Common/AkTypes.h>

ShieldPool::ShieldPool(EntityID parent)
	: Pool(parent, pType::pShield)// Type can be set only during construction.
	, mShieldRegenTimer()
	, mShieldRegenTime()
	, mRegenTimeModifier(1)
{
}


ShieldPool::ShieldPool(const ShieldPool& other) : Pool(other)
{
	*this = other;
}

ShieldPool& ShieldPool::operator=(const ShieldPool& other)
{
	Pool::operator=(other);
	mShieldRegenTime = other.mShieldRegenTime;
	mShieldRegenTimer = other.mShieldRegenTimer;
	mRegenTimeModifier = other.mRegenTimeModifier;
	mShieldBreakSFX = other.mShieldBreakSFX;
	mShieldReadySFX = other.mShieldReadySFX;
	mShieldChargeLoop = other.mShieldChargeLoop;
	mStopShieldChargeLoop = other.mStopShieldChargeLoop;
	return *this;
}

void ShieldPool::Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer)
{
	ShieldPool& pool = *this;

	writer.StartObject();
	writer.Key("type");
	writer.String(pool.TypeName().data());

	writer.Key("Max");
	writer.Int(pool.PoolMax());

	writer.Key("regenTime");
	writer.Double(mShieldRegenTime);

	writer.Key("SFX_ShieldBreak");
	writer.String(mShieldBreakSFX.data());

	writer.Key("SFX_ShieldReady");
	writer.String(mShieldReadySFX.data());


	writer.Key("SFX_ShieldChargeLoop");
	writer.String(mShieldChargeLoop.data());

	writer.Key("SFX_StopShieldChargeLoop");
	writer.String(mStopShieldChargeLoop.data());

	writer.EndObject();
}

void ShieldPool::Read(rapidjson::Value& stream)
{
	Pool::Read(stream);
	if (stream.HasMember("regenTime"))
		mShieldRegenTime = GetMemberValue(stream, "regenTime").GetFloat();
	if (stream.HasMember("SFX_ShieldBreak"))
		mShieldBreakSFX = GetMemberValue(stream, "SFX_ShieldBreak").GetString();
	if (stream.HasMember("SFX_ShieldReady"))
		mShieldReadySFX= GetMemberValue(stream, "SFX_ShieldReady").GetString();
	if (stream.HasMember("SFX_ShieldChargeLoop"))
		mShieldChargeLoop = GetMemberValue(stream, "SFX_ShieldChargeLoop").GetString();
	if (stream.HasMember("SFX_StopShieldChargeLoop"))
		mStopShieldChargeLoop = GetMemberValue(stream, "SFX_StopShieldChargeLoop").GetString();
}

ShieldPool::~ShieldPool()
{
}

// Create a clone of the current component
ComponentPtr ShieldPool::Clone() const
{
	ShieldPool* newShieldPool = new ShieldPool(*this);

	return newShieldPool;
}

void ShieldPool::onInit()
{
	PoolCurr() = 1;
}

void ShieldPool::onUpdate(float dt)
{
	// updates shield regen timer, and applies logic on time up
	if (PoolCurr() <= 0)
	{
		// Update shield regen timer
		mShieldRegenTimer -= Time::DeltaTime();

		// Update shield charge RTPC to scale to its max when timer hits 0
		AK::SoundEngine::SetRTPCValue(L"SHIELD_CHARGE",
			static_cast<AkRtpcValue>(((mShieldRegenTime * mRegenTimeModifier.Value()) - mShieldRegenTimer) 
			/ (mShieldRegenTime * mRegenTimeModifier.Value()))
			* (float)AudioNums::RTPC_ShieldChargeMax);

		// Only ends charge if parent has health
		bool hasHealth = true;
		if (ComponentExists<HealthPool>())
		{
			ParentHas<HealthPool>().PoolCurr() <= 0 ? hasHealth = false : hasHealth = true;
		}


		if (mShieldRegenTimer <= 0 && hasHealth) // Ends shield recharge
		{
			// Audio: Shield charge loop SFX (stop it here)
			AK::SoundEngine::PostEvent(mStopShieldChargeLoop.c_str(), FLSound::UniversalGOID());
			// Audio: Shield ready SFX
			AK::SoundEngine::PostEvent(mShieldReadySFX.c_str(), FLSound::UniversalGOID());

			mShieldRegenTimer = 0;
			++PoolCurr();
		}
	}
	else
	{
		//Resets shield RTPC to 0
		AK::SoundEngine::SetRTPCValue(L"SHIELD_CHARGE",
			static_cast<AkRtpcValue>(AudioNums::RTPC_ShieldChargeMax));
		// Audio: Shield charge loop SFX (stop it here) RILEY NOTE: Make this only stop once
		AK::SoundEngine::PostEvent(mStopShieldChargeLoop.c_str(), FLSound::UniversalGOID());
	}
}

void ShieldPool::onExit()
{
	AK::SoundEngine::PostEvent(mStopShieldChargeLoop.c_str(), FLSound::UniversalGOID());
}

void ShieldPool::SetRegenTimer()
{
	mShieldRegenTimer = (mShieldRegenTime * mRegenTimeModifier.Value());
}
