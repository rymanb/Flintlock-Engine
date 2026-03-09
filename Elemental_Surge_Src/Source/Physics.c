//------------------------------------------------------------------------------
//
// Filename: Physics.c
// Authors : Cyrus Bozorgzad
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "Physics.h"
#include "Vector2D.h"
#include "Stream.h"
#include "Transform.h"
#include "AEEngine.h"
//------------------------------------------------------------------------------
// Private Constants:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Private Structures:
typedef struct Physics
{
	// Previous position.  May be used for resolving collisions.
	Vector2D	oldTranslation;

	// Acceleration = inverseMass * (sum of forces)
	Vector2D	acceleration;

	// Velocity may be stored as a direction vector and speed scalar, instead.
	Vector2D	velocity;

	// Used when calculating acceleration due to forces.
	// Used when resolving collision between two dynamic objects.
	//float		inverseMass;

	bool hasGravity;

} Physics;
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Variables:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Private Variables:
//------------------------------------------------------------------------------

static const Vector2D gravityNormal = { 0.0f, -3000.0F };
static const Vector2D gravityNone = { 0.0f, 0.0f };

//------------------------------------------------------------------------------
// Private Function Declarations:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------

// Dynamically allocate a new Physics component.
// (Hint: Use calloc() to ensure that all member variables are initialized to 0.)
// Returns:
//	 If the memory allocation was successful,
//	   then return a pointer to the allocated memory,
//	   else return NULL.
PhysicsPtr PhysicsCreate(void)
{
	PhysicsPtr newPhysics = calloc(1, sizeof(Physics));

	if (newPhysics)
	{
		return newPhysics;
	}
	else
	{
		return NULL;
	}
}

// Free the memory associated with a Physics component.
// (Also, set the physics pointer to NULL.)
// Params:
//	 physics = Pointer to the Physics component pointer.
void PhysicsFree(PhysicsPtr* physics)
{
	if (physics && *physics)
	{
		free(*physics);
		*physics = NULL;
	}
}

// Read the properties of a Physics component from a file.
// [NOTE: Read the acceleration and velocity values using StreamReadVector2D.]
// Params:
//	 physics = Pointer to the Physics component.
//	 stream = Pointer to the data stream used for reading.
void PhysicsRead(PhysicsPtr physics, Stream stream)
{
	if (physics && stream)
	{
		StreamReadVector2D(stream, &physics->acceleration);
		StreamReadVector2D(stream, &physics->velocity);
	}
}

// Get the acceleration of a Physics component.
// Params:
//	 physics = Pointer to the Physics component.
// Returns:
//	 If the physics pointer is valid,
//		then return a pointer to the component's acceleration structure,
//		else return a NULL pointer.
const Vector2D* PhysicsGetAcceleration(const PhysicsPtr physics)
{
	if (physics)
	{
		return &physics->acceleration;
	}
	else
		return NULL;
}

// Get the velocity of a Physics component.
// Params:
//	 physics = Pointer to the Physics component.
// Returns:
//	 If the physics pointer is valid,
//		then return a pointer to the component's velocity structure,
//		else return a NULL pointer.
const Vector2D* PhysicsGetVelocity(const PhysicsPtr physics)
{
	if (physics)
	{
		return &physics->velocity;
	}
	else
		return NULL;
}

// Get the old translation (position) of a Physics component.
// Params:
//	 physics = Pointer to the Physics component.
// Returns:
//	 If the physics pointer is valid,
//		then return a pointer to the component's oldTranslation structure,
//		else return a NULL pointer.
const Vector2D* PhysicsGetOldTranslation(PhysicsPtr physics)
{
	if (physics)
	{
		return &physics->oldTranslation;
	}
	else
		return NULL;
}

// Set the acceleration of a Physics component.
// Params:
//	 physics = Pointer to the Physics component.
//	 acceleration = Pointer to an acceleration vector.
void PhysicsSetAcceleration(PhysicsPtr physics, const Vector2D* acceleration)
{
	if(physics)
		Vector2DSet(&physics->acceleration, acceleration->x, acceleration->y);
}

void PhysicsSetAccelerationY(PhysicsPtr physics, float acceleration)
{
	if (physics)
		physics->acceleration.y = acceleration;
}

void PhysicsSetAccelerationX(PhysicsPtr physics, float acceleration)
{
	if (physics)
		physics->acceleration.x = acceleration;
}

// Set the velocity of a Physics component.
// Params:
//	 physics = Pointer to the Physics component.
//	 velocity = Pointer to a velocity vector.
void PhysicsSetVelocity(PhysicsPtr physics, const Vector2D* velocity)
{
	if(physics)
		Vector2DSet(&physics->velocity, velocity->x, velocity->y);
}

// Update the state of a Physics component using the Semi-Implicit Euler method,
//	 as outlined in the "Dynamics" lecture slides and the project instructions.
// (NOTE: This function must verify that the physics and transform pointers are valid.)
// Params:
//	 physics = Pointer to the physics component.
//	 transform = Pointer to the associated transform component.
//	 dt = Change in time (in seconds) since the last game loop.
void PhysicsUpdate(PhysicsPtr physics, TransformPtr transform, float dt)
{
	if (physics && transform)
	{
		Vector2D translation = *TransformGetTranslation(transform);
		physics->oldTranslation = translation;

		Vector2DScaleAdd(&physics->velocity, &physics->acceleration, &physics->velocity, dt);
		physics->velocity.x = AEClamp(physics->velocity.x, -4000, 4000);
		physics->velocity.y = AEClamp(physics->velocity.y, -2000, 2000);
		Vector2DScaleAdd(&translation, &physics->velocity, &translation, dt);


		TransformSetTranslation(transform, &translation);
	}
}

Vector2D PhysicsTestUpdate(PhysicsPtr physics, TransformPtr transform, float dt)
{
	if (physics && transform)
	{
		Vector2D translation = *TransformGetTranslation(transform);
		Vector2D velocity = physics->velocity;
		Vector2D acceleration = physics->acceleration;

		Vector2DScaleAdd(&velocity, &acceleration, &velocity, dt);
		Vector2DScaleAdd(&translation, &velocity, &translation, dt);

		return translation;
	}
	Vector2D vec = { 0,0 };
	return vec;
}

const Vector2D* PhysicsGetGravity() {

	return &gravityNormal;
}

void PhysicsSetZeroVelocity(PhysicsPtr physics)
{
	if (physics)
	{
		Vector2DZero(&physics->velocity);
	}
}
//------------------------------------------------------------------------------
// Private Functions:
//------------------------------------------------------------------------------

