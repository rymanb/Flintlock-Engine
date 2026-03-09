//------------------------------------------------------------------------------
//
// File Name:	BehaviourRadialForce.cpp
// Author(s):	Anthon Reid 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#include "stdafx.h"
#include "Behaviour.h"
#include "BehaviourRadialForce.h"
#include "FLEngine.h"
#include "IComponentManager.h"
#include "ColliderHurt.h"
#include "Physics.h"
#include "Animation.h"

#include "Tag.h"

typedef enum States
{
	pInvalid = -1,

}States;



BehaviourRadialForce::BehaviourRadialForce(EntityID id)
	: Behaviour(id, BehaviourType::RadialForce) // Type can be set only during construction.
{
}


BehaviourRadialForce::~BehaviourRadialForce()
{
}

BehaviourRadialForce& BehaviourRadialForce::operator=(const BehaviourRadialForce& other)
{
	Behaviour::operator=(other);
	mRadius = other.mRadius;
	mMagnitude = other.mMagnitude;
	mMaximumRange = other.mMaximumRange;
	mTimer = other.mTimer;
	mFrame = other.mFrame;
	mRate = other.mRate;

	return *this;
}


BehaviourRadialForce::BehaviourRadialForce(const BehaviourRadialForce& other) : Behaviour(other)
{
	*this = other;
}

// Create a clone of the current component
BehaviourRadialForce BehaviourRadialForce::Clone() const
{
	return BehaviourRadialForce(*this);
}


void BehaviourRadialForce::Read(rapidjson::Value& component)
{
	Behaviour::Read(component);

	if (component.HasMember("MaxRange"))
	{
		mMaximumRange = GetMemberValue(component, "MaxRange").GetFloat();
	}
	if (component.HasMember("Magnitude"))
	{
		mMagnitude = GetMemberValue(component, "Magnitude").GetFloat();
	}
	if (component.HasMember("Radius"))
	{
		mRadius = GetMemberValue(component, "Radius").GetFloat();
	}
	if (component.HasMember("Time"))
	{
		mTimer = GetMemberValue(component, "Time").GetFloat();
	}
	if (component.HasMember("Frame"))
	{
		mFrame = GetMemberValue(component, "Frame").GetInt();
	}

	if (component.HasMember("Rate"))
	{
		mRate = GetMemberValue(component, "Rate").GetFloat();
	}
}

void BehaviourRadialForce::Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer)
{
	BehaviourRadialForce& radial = *this;

	writer.StartObject();
	writer.Key("type");
	writer.String(radial.TypeName().data());

	writer.Key("MaxRange");
	writer.Double(mMaximumRange);

	writer.Key("Magnitude");
	writer.Double(mMagnitude);

	writer.Key("Radius");
	writer.Double(mRadius);

	writer.Key("Time");
	writer.Double(mTimer);

	writer.Key("Frame");
	writer.Int(mFrame);

	writer.Key("Rate");
	writer.Double(mRate);


	writer.EndObject();


}

void BehaviourRadialForce::onInit()
{
	SubscribeEvent();
	if (StateCurr() == pInvalid)
	{

	}

	if (ComponentExists<Animation>())
	{
		Animation& animation = ParentHas<Animation>();
		animation.Play(mFrame, (float)(mTimer/ mFrame), false, 0, false);
	}
	// Applies screen shake
	FLEntityFactory::Build(ParentECS(), "ScreenShaker");
}

void BehaviourRadialForce::onUpdate(float dt)
{
	(dt);
	switch (StateCurr())
	{
	case pInvalid:
		break;
	}
	Animation& animation = ParentHas<Animation>();

	if (ComponentExists<ColliderHurt>())
	{
		ColliderHurt& bCol = ParentHas<ColliderHurt>();

		bCol.Type() = ColliderType::Circle;

		if (mRadius <= mMaximumRange)
		{
			mRadius += mMaximumRange * mRate * Time::DeltaTime();
		}
		vector2D scale(mRadius, mRadius);

		bCol.SetCollisionscale(scale);

		if (mRadius >= mMaximumRange && animation.IsDone())
		{
			DestroyParentEntity(true);
		}
	}
}

void BehaviourRadialForce::onExit()
{
	UnSubscribeEvent();
}

void BehaviourRadialForce::Shutdown()
{
	onExit();
}

void BehaviourRadialForce::OnHurtBoxCollide(ColliderPtr obj2)
{
	//if (ParentECS()->EManager().EntityExists(obj2->ID()))
	//{
	//	if (obj2->ComponentExists<Tag>())
	//	{
	//		Tag& other = obj2->ParentHas<Tag>();

	//		if (other.ETag() == "Enemy")
	//		{
	//			Physics& ephy = obj2->ParentHas<Physics>();

	//			Transform& bTransform = ParentHas<Transform>();

	//			if (obj2->ComponentExists<BehaviourEnemy>())
	//			{
	//				BehaviourEnemy& bEnemy = obj2->ParentHas<BehaviourEnemy>();
	//				if (!bEnemy.IsHurt())
	//				{
	//					ephy.NetForce().Zero();
	//					ephy.Acceleration().Zero();
	//					ephy.Velocity().Zero();

	//					ephy.AddBlastForce(bTransform, mMaximumRange, mMagnitude);

	//					bEnemy.IsHurt() = true;
	//				}
	//			}
	//		}
	//	}
	//}
}

