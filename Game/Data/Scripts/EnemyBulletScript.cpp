#include <FlintLock.h>
#include "Script.h"
#include "Collider.h" 
#include "Behaviour.h"
#include "Component.h"
#include "FLInput.h"
#include "Physics.h"
#define _USE_MATH_DEFINES
#include <math.h>
#include "Transform.h"
#include "Sprite.h"
#include "FLEngine.h"
#include "FLCameraController.h"
#include "IComponentManager.h"
#include "Camera.h"
#include "FLTime.h"
#include "Tag.h"

// vars

static float mTimer;
static float mAngle;
static float mSpeed;
static vector2D mDir;

// private function declarations

enum
{
	cBulletInvalid = -1,
	cBulletIdle,

};
// public funcitons

extern "C" __declspec(dllexport) void CollisionHandler(ColliderPtr obj1, ColliderPtr obj2)
{
	// add code here
	ECSPtr ecs = obj1->Manager()->ParentECS();

	if (ecs->EManager().Names(obj2->ID()) == "WallSeg") //bounce off of walls
	{
		Physics& bPhy = obj1->ParentHas<Physics>();

		//bPhy.WallBounce(obj2);

		//return;
	}

	if (obj2->ComponentExists<Tag>())
	{
		Tag& other = obj2->ParentHas<Tag>();

		if (other.ETag() != "Enemy")
		{
			ecs->SetToDestroyEntity(obj1->ID(), true); //Destroy the bullet
		}
	}
}

void UpdateVelocity(Script& script)
{
	if (script.ComponentExists<Physics>() && script.ComponentExists<Transform>())
	{
		Transform& transform = script.ParentHas<Transform>();
		vector2D& transl = transform.Translation();
		EntityID playerID = script.Manager()->ParentECS()->EManager().GetIDByName("PlayerParent");


		if (playerID)
		{
			if (script.ComponentExists<Transform>(playerID))
			{
				Transform& playerTransform = script.ParentHas<Transform>(playerID);
				vector2D playerTransl = playerTransform.Translation();

				float dx = -transl._x + playerTransl._x;
				float dy = -transl._y + playerTransl._y;

				mDir.Set(dx, dy);

				float radians = atan2f(dy, dx);

				mAngle = radians * (180.0f / (float)M_PI);

				mDir.Normalize();

				mDir *= mSpeed;

				Physics& physics = script.ParentHas<Physics>();

				vector2D& vel = physics.Velocity();

				vel.Set(mDir._x, mDir._y);
			}
		}
	}
}

extern "C" __declspec(dllexport) void Init(Script & script)
{
	// init
	mTimer = 5.0f;
	mSpeed = 500.0f;

	UpdateVelocity(script);

	if (script.ComponentExists<Collider>())
	{
		Collider& collider = script.ParentHas<Collider>();
		collider.SetCollisionHandler(CollisionHandler);
	}
}


void UpdateLifeTimer(Script& script, float dt)
{
	if (mTimer > 0)
	{
		mTimer -= dt;
	}
	if (mTimer <= 0)
	{
		ECSPtr ecs = script.Manager()->ParentECS();
		ecs->SetToDestroyEntity(script.ID(), true);
	}
}

extern "C" __declspec(dllexport) void Update(Script & script)
{
	// update
	if (script.ComponentExists<Transform>())
	{

		switch (script.StateCurr())
		{
		case cBulletIdle:
			UpdateLifeTimer(script, Time::DeltaTime());
			break;
		default:
			break;
		}
	}
}

extern "C" __declspec(dllexport) void Shutdown(Script & script)
{
	// shutdown

}

// private function implementation