#pragma once
//------------------------------------------------------------------------------
//
// File Name:	BehaviourRadialForce.h
// Author(s):	Anthon Reid 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#include "stdafx.h"
#include "Core.h"
#include "Behaviour.h"


//REMEMBER TO ADD BEHAVIOUR TYPE TO BEHAVIOUR.H's ENUM

class BehaviourRadialForce : public Behaviour
{
public:

	BehaviourRadialForce(EntityID id);

	~BehaviourRadialForce();

	BehaviourRadialForce(const BehaviourRadialForce& other);

	BehaviourRadialForce Clone() const;
	BehaviourRadialForce& operator=(const BehaviourRadialForce& other);

	void Read(rapidjson::Value& component);

	void Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer);


	void onInit() override;

	void onUpdate(float dt) override;

	void onExit() override;


	void Shutdown() override;;

	auto operator==(BehaviourRadialForce const& other) const
	{
		if (TypeName() == other.TypeName())
		{
			if (mRadius == other.mRadius)
			{
				if (mMagnitude == other.mMagnitude)
				{
					return true;
				}
			}
		}

		return false;
	}

	void OnHurtBoxCollide(ColliderPtr obj2);

	static std::string_view TypeName() { return "BehaviourRadialForce"; }

private:
	std::string_view Name() const override { return TypeName(); }

	float mRadius;
	float mMagnitude;
	float mMaximumRange;
	float mTimer;
	float mRate;
	int mFrame;
};

