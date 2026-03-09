#pragma once
//------------------------------------------------------------------------------
//
// File Name:	filename.h
// Author(s):	First Name 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

//******************************************************************************//
// Includes																        //
//******************************************************************************//
#include "stdafx.h"
#include "Core.h"
#include "Module.h"
#include "Behaviour.h"
#include "Component.h"

//******************************************************************************//
// Definitions  														        //
//******************************************************************************//



//******************************************************************************//
// Public constants														        //
//******************************************************************************//

//******************************************************************************//
// Public structures													        //
//******************************************************************************//


class BehaviourEnemy : public Behaviour
{
public:
	BehaviourEnemy(EntityID id);

	~BehaviourEnemy();

	BehaviourEnemy(const BehaviourEnemy& other);

	BehaviourEnemy& Clone() const;


	void onInit() override;

	void onUpdate(float dt) override;

	void onExit() override;



private:
	static void CollisionHandler(ColliderPtr obj1, ColliderPtr obj2);

	float mActionTimer;
	float mAngle;
	float mMovementAngle;
	float mEnemySpeed;
	int mNextAction;

	vector2D mDirection;

	void SetAction();
	void SetAngle();
	void UpdateVelocity(float x_direction, float y_direction);
	void SetState(float dt);
};

