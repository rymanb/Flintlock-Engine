//------------------------------------------------------------------------------
//
// File Name:	BehaviorBullet.h
// Author(s):	Doug Schilling (dschilling)
// Project:		Project 4
// Course:		CS230S22
//
// Copyright © 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#pragma once

//------------------------------------------------------------------------------
// Include Files:
//------------------------------------------------------------------------------
#include "Behaviour.h"
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Forward References:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Consts:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Structures:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Variables:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------

class BehaviourBullet : public Behaviour
{
public:
	BehaviourBullet(EntityID id);
	~BehaviourBullet();

	BehaviourBullet(const BehaviourBullet& other);

	BehaviourBullet& Clone() const;

	static std::string TypeName() { return "BehaviourBullet"; }

	void onInit() override;

	void onUpdate(float dt) override;

	void onExit() override;

	float Angle() { return mAngle; }

	vector2D Direction() { return mDir; }

private:
	std::string Name() const override { return TypeName(); }
	float mTimer;
	float mAngle;
	float mSpeed;

	vector2D mDir;

	void UpdateLifeTimer(float dt);
	void UpdateVelocity();

	static void CollisionHandler(ColliderPtr obj1, ColliderPtr obj2);
};

	

//------------------------------------------------------------------------------

