#include <FlintLock.h>
#include "Script.h"
#include "Collider.h"
#define _USE_MATH_DEFINES
#include <math.h>
#include "Transform.h"
#include "Physics.h"
#include "Random.h"
#include "BehaviourBullet.h"
#include "FLTime.h"
#include "Camera.h"
#include "Vector.h"
#include "Animation.h"
#include "Sprite.h"
#include "Tag.h"

// vars
static float mActionTimer = 0.0f;
static float mHitTimer = 0.0f;
static float mShootingTimer = 0.0f;
static float mAngle = 0.0f;
static float mMovementAngle = 0.0f;
static float mEnemySpeed = 0.0f;
static int mNextAction = 0;

vector2D mDirection;

// private function declarations


typedef enum Enemy
{
	eInvalid = -1,
	eIdle,
	eMoveLeft,
	eMoveRight,
	eMoveTowards,
	eMoveAway,
	eIsHurt,
	eShooting,

}EnemyStates;

enum class eBodyparts
{
	HEAD,
	TORSO,
	LEGS,
	INVALID = -1
};

// public funcitons
int getFrameIndex(float degrees, eBodyparts type)
{
	int frameIndex = 0;
	if (degrees > 0)
	{
		degrees = abs(degrees - 180);
		if (type == eBodyparts::HEAD)
		{
			degrees += (180.0f / 16.0f);
			frameIndex = (int)(degrees / (180.0f / 8.0f));
		}
		else if (type == eBodyparts::TORSO)
		{
			degrees += (180.0f / 8.0f);
			frameIndex = (int)(degrees / (180.0f / 4));
		}
		else
		{
			degrees += (180.0f / 4.0f);
			frameIndex = (int)(degrees / (180.0f / 2));
		}
	}
	else
	{
		degrees = abs(degrees);
		if (type == eBodyparts::HEAD)
		{
			degrees += (180.0f / 16.0f);
			frameIndex = (int)(degrees / (180.0f / 8));
			frameIndex += 8;
		}
		else if (type == eBodyparts::TORSO)
		{
			degrees += (180.0f / 8.0f);
			frameIndex = (int)(degrees / (180.0f / 4));
			frameIndex += 4;
		}
		else
		{
			degrees += (180.0f / 4.0f);
			frameIndex = (int)(degrees / (180.0f / 2));
			frameIndex += 2;
		}
	}
	return frameIndex;
}


extern "C" __declspec(dllexport) void CollisionHandler(ColliderPtr obj1, ColliderPtr obj2)
{
	// add code here
	ECSPtr ecs = obj1->Manager()->ParentECS();

	if (obj2->ComponentExists<Tag>())
	{
		Tag& other = obj2->ParentHas<Tag>();

		if (other.ETag() == "Player Bullet")
		{
			ecs->SetToDestroyEntity(obj1->ID(), true);
		}
	}

}

// private function implementation
void SetAction(Script& script)
{
	mActionTimer = Random::RandomRangeFloat(1, 5);

	mNextAction = Random::RandomRange(0, 150);


	if (mNextAction > 0 && mNextAction < 10)
	{
		script.StateNext() = eIdle;
	}

	if (mNextAction > 10 && mNextAction < 30)
	{
		script.StateNext() = eMoveAway;
	}

	if (mNextAction > 30 && mNextAction < 80)
	{
		script.StateNext() = eMoveTowards;
	}

	if (mNextAction > 80 && mNextAction < 90)
	{
		script.StateNext() = eMoveLeft;
	}

	if (mNextAction > 90 && mNextAction < 100)
	{
		script.StateNext() = eMoveRight;
	}
	if (mNextAction > 100 && mNextAction < 150)
	{
		script.StateNext() = eShooting;
	}

}

void SetAngle(Script& script)
{
	float dx, dy = 0;
	EntityID playerID = script.Manager()->ParentECS()->EManager().GetIDByName("PlayerParent");


	if (playerID)
	{
		if (script.ComponentExists<Transform>(playerID) && script.ComponentExists<Transform>())
		{
			Transform& playerTransform = script.ParentHas<Transform>(playerID);
			Transform& enemyTransform = script.ParentHas<Transform>();


			dx = -enemyTransform.Translation()._x + playerTransform.Translation()._x;
			dy = -enemyTransform.Translation()._y + playerTransform.Translation()._y;

			mDirection.Set(dx, dy);

			float radians = atan2f(dx, -dy);

			mAngle = radians * (180.0f / (float)M_PI);
		}
	}
}


void UpdateVelocity(Script& script, float x_direction, float y_direction)
{
	mMovementAngle = (float)atan2(y_direction, x_direction) * (float)(180 / M_PI);

	if (script.ComponentExists<Physics>())
	{
		Physics& physics = script.ParentHas<Physics>();

		vector2D& vel = physics.Velocity();

		vel.Set(x_direction, y_direction);
	}

	if (script.ComponentExists<Transform>())
	{
		Transform& transform = script.ParentHas<Transform>();

		vector2D& trans = transform.Translation();

		float current_x_position = trans._x;
		float current_y_position = trans._y;

		//GLFWwindow* window = glfwGetCurrentContext();
		//int winWidth, winHeight;
		//glfwGetWindowSize(window, &winWidth, &winHeight);

		//if (trans._x <= -winWidth || trans._x >= winWidth)
		//{
		//	trans._x = current_x_position;
		//	SetAction();
		//}

		//if (trans._y <= -winHeight || trans._y >= winHeight)
		//{
		//	trans._y = current_y_position;
		//	SetAction();
		//}
	}

}
void SetEnemyShooting(Script& script, float dt)
{
	Entity bullet = script.SpawnEntity(script.Manager()->ParentECS(), "eBullet");

	bullet.Name() = bullet.Name() + std::to_string((int)bullet.ID());

	ECS* parentEcs = script.Manager()->ParentECS();

	ECSArchetype* archetypeEcs = script.Manager()->ParentECS()->ParentScene()->GetArchetypeECS();

	bullet.Read(parentEcs, archetypeEcs, "EnemyBullet");

	Transform& trans2 = bullet.Get<Transform>();
	trans2.Translation() = script.ParentHas<Transform>().Translation();
}

void UpdateTimers(float dt)
{
	if (mHitTimer > 0)
	{
		mHitTimer -= dt;
	}

	if (mShootingTimer < 0)
	{
		if (mActionTimer > 0)
		{
			mShootingTimer = 1.0f;
		}
		else
		{
			mShootingTimer = 0;
		}
	}

	if (mShootingTimer > 0)
	{
		mShootingTimer -= dt;
	}

	mActionTimer -= dt;
}

void SetState(Script& script, float dt)
{

	if (script.ComponentExists<Physics>() && script.ComponentExists<Animation>())
	{
		Physics& physics = script.ParentHas<Physics>();

		Animation& animation = script.ParentHas<Animation>();

		vector2D& vel = physics.Velocity();

		mDirection.Normalize();

		mDirection *= mEnemySpeed;

		if (mHitTimer < 0)
		{
			mHitTimer = 0;
			mActionTimer = 0;
			script.StateCurr() = eIdle;
			//SetAction();
		}



		if ((mActionTimer > 0 && mHitTimer <= 0) || mShootingTimer > 0)
		{
			if (script.StateCurr() == eIdle)
			{
				animation.Pause();
				UpdateVelocity(script, 0, 0);
				SetAngle(script);
			}
			if (script.StateCurr() == eMoveAway)
			{
				animation.Start();
				UpdateVelocity(script, -mDirection._x, -mDirection._y);
				mAngle = mMovementAngle;
			}
			if (script.StateCurr() == eMoveTowards)
			{
				animation.Start();
				UpdateVelocity(script, mDirection._x, mDirection._y);
				SetAngle(script);

			}
			if (script.StateCurr() == eMoveLeft)
			{
				animation.Start();
				UpdateVelocity(script, -mDirection._y, mDirection._x);
				mAngle = mMovementAngle;
			}
			if (script.StateCurr() == eMoveRight)
			{
				animation.Start();
				UpdateVelocity(script, mDirection._y, -mDirection._x);
				mAngle = mMovementAngle;
			}
			if (script.StateCurr() == eShooting)
			{
				animation.Start();
				if (mShootingTimer == 0)
				{
					mShootingTimer = 1.0f;
					SetEnemyShooting(script, dt);
				}
				UpdateVelocity(script, 0, 0);
				SetAngle(script);
			}
		}

		if (script.StateNext() == script.StateCurr())
		{
			if (script.StateCurr() == eIsHurt)
			{
				if (mHitTimer == 0)
				{
					mHitTimer = 0.050f;
					animation.Pause();
				}
			}
		}
	}
	if (mActionTimer <= 0 && mShootingTimer == 0)
	{
		mActionTimer = 0;
		SetAngle(script);
		SetAction(script);
	}

	UpdateTimers(dt);
}

extern "C" __declspec(dllexport) void Init(Script& script)
{
	// init
	if (script.ComponentExists<Animation>())
	{
		Animation& animation = script.ParentHas<Animation>();
		animation.Play(12, .1f, 1, 0, false);
	}
	if (script.ComponentExists<Collider>())
	{
		Collider& collider = script.ParentHas<Collider>();
		collider.SetCollisionHandler(CollisionHandler);
	}

	mEnemySpeed = 50.0f;
}

extern "C" __declspec(dllexport) void Update(Script& script)
{
	// update
	if (script.ComponentExists<Sprite>() && script.ComponentExists<Transform>() && script.ComponentExists<Animation>())
	{
		Sprite& sprite = script.ParentHas<Sprite>();
		Transform& transform = script.ParentHas<Transform>();
		Animation& animation = script.ParentHas<Animation>();

		int frameIndex = getFrameIndex(mAngle, eBodyparts::TORSO);
		frameIndex *= 12;

		animation.SetFrameOffset(frameIndex);

		SetState(script, Time::DeltaTime());


		//SetAngle();
	}
}

extern "C" __declspec(dllexport) void Shutdown(Transform& script)
{
	// shutdown

}

