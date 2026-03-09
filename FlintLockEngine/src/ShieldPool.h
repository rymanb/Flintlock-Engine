//------------------------------------------------------------------------------
//
// File Name:	ShieldPool.h
// Author(s):	Anthon Reid 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#pragma once
#include "stdafx.h"
#include "Core.h"
#include "Pool.h"
#include "ModableStat.h"

typedef class FL_API ShieldPool* ShieldPoolPtr;


class FL_API ShieldPool : public Pool
{
public:
	enum class AudioNums
	{
		RTPC_ShieldChargeMax = 100
	};

	ShieldPool(EntityID parent);

	ShieldPool(const ShieldPool& other);

	ShieldPool& operator=(const ShieldPool& other);

	void Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer);

	void Read(rapidjson::Value& stream);

	~ShieldPool();

	ComponentPtr Clone() const;

	void onInit() override;

	void onUpdate(float dt) override;

	void onExit() override;

	float ShieldRegenTimer() { return mShieldRegenTimer; }
	float RechargeTime() { return mShieldRegenTime; }
	std::string ShieldBreakSFX() { return mShieldBreakSFX; }
	const char * ShieldReadySFX() { return mShieldReadySFX.c_str(); }
	const char * ShieldChargeLoop() { return mShieldChargeLoop.c_str(); }
	const char * StopShieldChargeLoop() { return mStopShieldChargeLoop.c_str(); }

	// Getters and setters
	void SetRegenTimer();

	ModableStat<float>& GetRegenTimeModifier() { return mRegenTimeModifier; }

	static std::string_view TypeName() { return "ShieldPool"; }

	auto operator==(ShieldPool const& other) const
	{
		return Pool::operator==(other);
	}


private:
	std::string_view Name() const override { return TypeName(); }

	float mShieldRegenTimer;
	float mShieldRegenTime;
	ModableStat<float> mRegenTimeModifier;

	std::string mShieldBreakSFX;
	std::string mShieldReadySFX;
	std::string mShieldChargeLoop;
	std::string mStopShieldChargeLoop;

};

