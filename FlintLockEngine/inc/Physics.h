#pragma once


#include "stdafx.h"
#include "Core.h"
#include "FlintLock.h"
#include "Component.h"

typedef class Physics* PhysicsPtr;


class FL_API Physics : public Component
{
public:
	Physics(EntityID parent);
	Physics(const Physics& other);
	~Physics();

	Physics& Clone() const;

	void Read(rapidjson::Value& component);

	static std::string TypeName() { return "Physics"; }

	vector2D& OldTranslation();

	vector2D& Acceleration();

	vector2D& Velocity();

	float& RotationalVelocity();

	void Update(float dt) override;

	EntityID ID() { return Component::ID(); };

	IComponentManagerPtr Manager() { return Component::Manager(); }

	void Force(float power, float angle = -361);

private:
	std::string Name() const override { return TypeName(); }


	vector2D	mOldTranslation;

	// Acceleration = inverseMass * (sum of forces)
	vector2D	mAcceleration;

	// Velocity may be stored as a direction vector and speed scalar, instead.
	vector2D	mVelocity;

	// Rotational velocity (in radians).
	float mRotationalVelocity;

	// Drag to be applied to moving objects in order to slow them down.
	float mDrag;

};

