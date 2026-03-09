//------------------------------------------------------------------------------
//
// File Name:	Behaviour.h
// Author(s):	Anthon Reid 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------


#include "stdafx.h"
#include "Component.h"
#include "Behaviour.h"
#include <vector>
#include <algorithm>
#include "Collider.h"
#include "Physics.h"
#include "ColliderHurt.h"
#include "ColliderEnvironment.h"

Behaviour::Behaviour(EntityID parent, BehaviourType type):
	  Component(parent) // Type can be set only during construction.
	, mType(type)
	, mStateCurr(0)
	, mStateNext(0)
{
}

void Behaviour::Read(rapidjson::Value& component)
{
	if (component.HasMember("Curr"))
		mStateCurr = GetMemberValue(component, "Curr").GetInt();
	if (component.HasMember("Next"))
		mStateNext = GetMemberValue(component, "Next").GetInt();
}

void Behaviour::Shutdown()
{
}


Behaviour::Behaviour(const Behaviour& other) : Component(other)
{
	*this = other;
}


Behaviour& Behaviour::operator=(const Behaviour& other)
{
	Component::operator=(other);
	this->mStateCurr = other.mStateCurr;
	this->mStateNext = other.mStateNext;
	this->mType = other.mType;

	return *this;
}

void Behaviour::Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer)
{
	Behaviour& beh = *this;

	writer.StartObject();
	writer.Key("type");
	writer.String(beh.Name().data());

	writer.Key("Curr");
	writer.Int(-1);

	writer.Key("Next");
	writer.Int(0);

	writer.EndObject();
}

void Behaviour::Init()
{
}



Behaviour Behaviour::Clone() const
{
	return Behaviour(*this);
}

Behaviour::~Behaviour()
{
}

void Behaviour::SubscribeEvent()
{
	if (ComponentExists<Collider>())
	{
		Collider& collider = ParentHas<Collider>();
		collider.CollisionEvent().SubscribeMember(Behaviour, OnCollide, "Collider");
	}

	if (ComponentExists<ColliderHurt>())
	{
		ColliderHurt& collider = ParentHas<ColliderHurt>();
		collider.CollisionEvent().SubscribeMember(Behaviour, OnHurtBoxCollide, "HurtboxCollider");
	}
	if (ComponentExists<ColliderEnvironment>())
	{
		ColliderEnvironment& collider = ParentHas<ColliderEnvironment>();
		//collider.CollisionEvent().Subscribe([this](ColliderPtr obj2) {this->OnEnvironmentCollide(obj2); }, ActionType::onStart);
		collider.CollisionEvent().SubscribeMember(Behaviour, OnEnvironmentCollide, "EnvironmentCollider");
	}

}

void Behaviour::UnSubscribeEvent()
{
	if (ComponentExists<Collider>())
	{
		ParentHas<Collider>().CollisionEvent().Unsubscribe("Collider");
	}
	if (ComponentExists<ColliderHurt>())
	{
		ParentHas<ColliderHurt>().CollisionEvent().Unsubscribe("HurtboxCollider");
	}	
	if (ComponentExists<ColliderEnvironment>())
	{
		ParentHas<ColliderEnvironment>().CollisionEvent().Unsubscribe("EnvironmentCollider");
	}
}


void Behaviour::Update(float dt)
{
	if (mStateCurr != mStateNext)
	{
		onExit();

		mStateCurr = mStateNext;


		onInit();

	}

	onUpdate(dt);
}

int& Behaviour::StateCurr()
{
	return mStateCurr;
}

int& Behaviour::StateNext()
{
	return mStateNext;
}

void Behaviour::OnCollide(ColliderPtr obj2)
{

}
void Behaviour::OnHurtBoxCollide(ColliderPtr obj2)
{

}
void Behaviour::OnEnvironmentCollide(ColliderPtr obj2)
{
	ColliderPtr collider = &ParentHas<ColliderEnvironment>();
	ColliderEnvironment* env = ((ColliderEnvironment*)obj2);
	if (obj2->ID() == collider->ID())
	{
		vector2D pos = collider->Translation();
		vector2D scale = collider->Scale();

		vector2D& translation = ParentHas<Transform>().Translation();
		vector2D& velocity = ParentHas<Physics>().Velocity();
		vector2D& accel = ParentHas<Physics>().Acceleration();
		vector2D& force = ParentHas<Physics>().NetForce();

		// stop all motion
		accel.Zero();
		velocity.Zero();
		force.Zero();



		vector2D offset = pos - env->ClosestPoint();

		float length = offset.Length();

		float overlap = (scale._x - length);

		vector2D sep = offset.Normalize().Scale(overlap / 2);

		translation = translation + sep;

		//if (std::fabs(offset._x) > std::fabs(offset._y))
		//{
		//	velocity._x = 0;
		//}
		//else
		//{
		//	velocity._y = 0;
		//}

		env->isCollidingWithMap() = false;
	}
}
