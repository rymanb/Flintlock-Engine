#pragma once
//------------------------------------------------------------------------------
//
// File Name:	Pool.cpp
// Author(s):	Anthon Reid 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#include "stdafx.h"
#include "Core.h"
#include "Component.h"

typedef enum class PoolType
{
	pInvalid = -1,
	pHealth,
	pShield,
	pAmmo,

}pType;

class FL_API Pool : public Component
{
public:
	Pool(EntityID parent, pType type);

	Pool(const Pool& other);

	Pool& operator=(const Pool& other);

	virtual bool operator==(Pool const& other) const
	{
		if (mPoolMax == other.mPoolMax)
		{
			return true;
		}

		return false;
	}

	~Pool();

	ComponentPtr Clone() const;

	virtual void onInit() {};
	virtual void onUpdate(float dt) { UNREFERENCED_PARAMETER(dt); };
	virtual void onExit() {};


	void Update(float dt) override;

	void Read(rapidjson::Value& stream);
	void Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer);

	
	static std::string_view TypeName() { return "Pool"; }

	int& PoolMax();

	int& PoolCurr();

	int PoolMax() const { return mPoolMax; } 

	int PoolCurr() const { return mPoolAmount; }

	pType PoolType();

private:
	std::string_view Name() const override { return TypeName(); }

	int mPoolAmount;
	int mPoolMax;

	pType mPoolType;
};

