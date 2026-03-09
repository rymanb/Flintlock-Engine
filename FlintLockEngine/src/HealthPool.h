#pragma once
//------------------------------------------------------------------------------
//
// File Name:	HealthPool.h
// Author(s):	Anthon Reid 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#include "stdafx.h"
#include "Core.h"
#include "Pool.h"

typedef class FL_API HealthPool* HealthPoolPtr;


class FL_API HealthPool : public Pool
{
public:
	HealthPool(EntityID parent);

	HealthPool(const HealthPool& other);

	HealthPool& operator=(const HealthPool& other);

	void Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer);

	~HealthPool();

	ComponentPtr Clone() const;

	void onInit() override;

	void onUpdate(float dt) override;

	void onExit() override;

	static std::string_view TypeName() { return "HealthPool"; }

	auto operator==(HealthPool const& other) const
	{
		return Pool::operator==(other);
	}

private:
	std::string_view Name() const override { return TypeName(); }
};

