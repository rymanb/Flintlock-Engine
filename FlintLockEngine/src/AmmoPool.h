#pragma once
//------------------------------------------------------------------------------
//
// File Name:	AmmoPool.h
// Author(s):	Anthon Reid 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#include "stdafx.h"
#include "Core.h"
#include "Pool.h"
#include <map>

typedef class FL_API AmmoPool* AmmoPoolPtr;

typedef enum class FL_API AmmoType
{
	aInvalid = -1,
	aNormal,
	aExplosive,
	aSlow,
	aShield,
	aType // Total amount of ammo types

}AmmoType;

class FL_API AmmoPool : public Pool
{
public:
	AmmoPool(EntityID parent);

	AmmoPool(const AmmoPool& other);

	AmmoPool& operator=(const AmmoPool& other);

	void Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer);

	~AmmoPool();

	AmmoPool& Clone() const;

	void onInit() override;

	void onUpdate(float dt) override;

	void onExit() override;

	AmmoType& Type() { return mType; }

	int& MaxCharge() { return mMaxCharge; }
	int& CurrCharge() { return mCurrCharge; }


	void Read(rapidjson::Value& stream);

	void UpdateAmmoType(AmmoType type);

	void EquipAmmoType(AmmoType type);

	void RemoveAmmoType(AmmoType type);

	void AddAmmoType(AmmoType type);

	bool HasAmmoType(AmmoType type);

	bool ClipIsEmpty(AmmoType type);

	int AmmoTypeCount();

	std::map<AmmoType, int> Ammo() { return mAmmo; };

	std::map<AmmoType, bool> EquipStatus() { return mIsEquipped; }
	
	static std::string_view TypeName() { return "AmmoPool"; }

	auto operator==(AmmoPool const& other) const
	{
		return Pool::operator==(other);
	}

private:
	std::string_view Name() const override { return TypeName(); }

	AmmoType mType;

	std::map<AmmoType, int> mAmmo;

	std::map<AmmoType, bool> mIsEquipped;


	int mMaxCharge;
	int mCurrCharge;

	void RecordAmmoType(AmmoType type);


};

