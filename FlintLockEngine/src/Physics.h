//------------------------------------------------------------------------------
//
// File Name:	Physics.h
// Author(s):	Anthon Reid & David Porter
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#pragma once

#include "stdafx.h"
#include "Core.h"
#include "Component.h"
#include "Collider.h"

typedef class Physics* PhysicsPtr;


class FL_API Physics : public Component
{
public:
	Physics(EntityID parent);
	Physics(const Physics& other);
	~Physics();

	ComponentPtr Clone() const;

	Physics& operator=(const Physics& other);

	void Read(rapidjson::Value& component);
	void Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer);
	
	auto operator==(Physics const& other) const
	{
		if (TypeName() == other.TypeName())
		{
			return true;
		}

		return false;
	}

	static std::string_view TypeName() { return "Physics"; }

	vector2D& OldTranslation();

	vector2D& Acceleration();

	vector2D& Velocity();

	vector2D& NetForce();

	void WallBounce(ColliderPtr wall);

	float& RotationalVelocity();

	float& Mass();
	
	float& Drag();

	//void PushBack(float magnitude, vector2D dir);

	void Update(float dt) override;
	void Draw() const;

	EntityID ID() { return Component::ID(); };

	IComponentManagerPtr Manager() { return Component::Manager(); }

	//! This force is for bullets and directional specific interactions
	void Force(float power, float angle);

	//! This force is for walls and explosions that are indescriminate
	//! Transform = the source of the force
	void Force(float power, Transform source);

	void AddImpulse(const vector2D& externalForce);

	void AddBlastForce(Transform& origin, float blastRadius, float magnitude);

private:
	std::string_view Name() const override { return TypeName(); }


	vector2D	mOldTranslation;

	// Acceleration = inverseMass * (sum of forces)
	vector2D	mAcceleration;

	//External acceleration
	vector2D	mExtAccel;

	//External acceleration
	vector2D	mNetForce;

	//External acceleration
	vector2D	mDragForce;

	// Velocity may be stored as a direction vector and speed scalar, instead.
	vector2D	mVelocity;

	// Rotational velocity (in radians).
	float mRotationalVelocity;

	//'mass' of an entity
	float	mMass;

	// Drag to be applied to moving objects in order to slow them down.
	float mDrag;

	bool mDebugDraw;
};

