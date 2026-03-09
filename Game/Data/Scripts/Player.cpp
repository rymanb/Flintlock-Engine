//------------------------------------------------------------------------------
//
// File Name:	Player.cpp
// Author(s):	Anthon Reid 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#include <FlintLock.h>
#include "Transform.h"
#include "FLEngine.h"
#include "FLCameraController.h"
#include "Camera.h"
#include <iostream>

#include "Collider.h"
#include "FLInput.h"
#include "Physics.h"
#include "Transform.h"
#include "Sprite.h"
#include "FLEngine.h"
#include "FLCameraController.h"
#include "IComponentManager.h"
#include "Camera.h"
#include "Vector.h"
#define _USE_MATH_DEFINES
#include <math.h>
#include "Animation.h"
#include "Script.h"

class __declspec(dllimport) EntityFactory;
static int timer = 0;

typedef enum Player
{
	pInvalid = -1,
	pIdle,
	pMove,

}playerStates;

enum class Bodyparts
{
	HEAD,
	TORSO,
	LEGS,
	INVALID = -1
};

int getFrameIndex(float degrees, Bodyparts type)
{
	int frameIndex = 0;
	if (degrees > 0)
	{
		degrees = abs(degrees - 180);
		if (type == Bodyparts::HEAD)
		{
			degrees += (180.0f / 16.0f);
			frameIndex = (int)(degrees / (180.0f / 8.0f));
		}
		else if (type == Bodyparts::TORSO)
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
		if (type == Bodyparts::HEAD)
		{
			degrees += (180.0f / 16.0f);
			frameIndex = (int)(degrees / (180.0f / 8));
			frameIndex += 8;
		}
		else if (type == Bodyparts::TORSO)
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
	if ()
	{

	}
	//printf("OOF OUCH MY BONES!");
}

void UpdateVelocity(Physics& physics)
{

	if (Input::KeyDown(GLFW_KEY_W))
	{
		physics.Velocity()._y = 100;
	}
	else if (Input::KeyDown(GLFW_KEY_S))
	{
		physics.Velocity()._y = -100.0f;
	}
	else
	{
		physics.Velocity()._y = 0.0f;
	}
	if (Input::KeyDown(GLFW_KEY_A))
	{
		physics.Velocity()._x = -100.0f;
	}
	else if (Input::KeyDown(GLFW_KEY_D))
	{
		physics.Velocity()._x = 100.0f;
	}
	else
	{
		physics.Velocity()._x = 0.0f;
	}
}

extern "C" __declspec(dllexport) void Init(Script& trans)
{

	if (trans.ComponentExists<Animation>())
	{
		Animation& animation = trans.ParentHas<Animation>();
		animation.Play(12, .1f, 1, 0, 0);
	}
	if (trans.ParentHas<Script>().StateCurr() == pIdle)
	{

	}

}

extern "C" __declspec(dllexport) void Update(Script& trans)
{
	timer+=2;
	std::cout << "timer: " << timer << std::endl;
	if(trans.ComponentExists<Sprite>() && trans.ComponentExists<Transform>() && trans.ComponentExists<Animation>())
	{

		Sprite& sprite = trans.ParentHas<Sprite>();
		Transform& transform = trans.ParentHas<Transform>();
		Animation& animation = trans.ParentHas<Animation>();

		glm::vec2 mousePos = Input::Instance().MouseTranslation();
		//printf("MOUSEPOS.X = %f -- MOUSEPOS.Y = %f\n", mousePos.x, mousePos.y);
		
		vector2D& transl = transform.Translation();
		glm::vec2 glmTranls = transl.glm();
		glmTranls = FLEngine::Instance().Get<FLCameraController>()->GetMainCamera()->TranslateVec2(glmTranls);
		glm::vec2 result = { -glmTranls.x + mousePos.x, glmTranls.y - mousePos.y};

		float radians = atan2f(result.x, result.y);
		float degrees = (radians * 180.0f / (float)M_PI);
		int frameIndex = getFrameIndex(degrees, Bodyparts::TORSO);
		frameIndex *= 12;

		animation.SetFrameOffset(frameIndex);
		//torsoFI = getFrameIndex(degrees1, bodytypes::TORSO);
		//torsoFI *= 12;
		//torsoFI += animationframe;
	}
	if (trans.ComponentExists<Animation>())
	{
		Animation& animation = trans.ParentHas<Animation>();
		switch (trans.ParentHas<Script>().StateCurr())
		{
		case pIdle:
			animation.Pause();
			if (Input::KeyDown(GLFW_KEY_W) ||
				Input::KeyDown(GLFW_KEY_A) ||
				Input::KeyDown(GLFW_KEY_S) ||
				Input::KeyDown(GLFW_KEY_D))
			{
				trans.ParentHas<Script>().StateNext() = pMove;
			}
			break;
		case pMove:
			animation.Start();
			UpdateVelocity(trans.ParentHas<Physics>());
			if (!Input::KeyDown(GLFW_KEY_W) &&
				!Input::KeyDown(GLFW_KEY_A) &&
				!Input::KeyDown(GLFW_KEY_S) &&
				!Input::KeyDown(GLFW_KEY_D))
			{
				trans.ParentHas<Script>().StateNext() = pIdle;
			}
			break;
		}
	}

	if (Input::MouseTriggered(GLFW_MOUSE_BUTTON_1))
	{
		Entity bullet = trans.ParentHas<Script>().SpawnEntity(trans.Manager()->ParentECS(), "Bullet");

		ECS* parentEcs = trans.Manager()->ParentECS();

		ECSArchetype* archetypeEcs = trans.Manager()->ParentECS()->ParentScene()->GetArchetypeECS();

		bullet.Read(parentEcs, archetypeEcs, "Bullet");

		Transform& trans2 = bullet.Get<Transform>();
		trans2.Translation() = trans.ParentHas<Transform>().Translation();
	}

}

extern "C" __declspec(dllexport) void Shutdown(Transform& trans)
{


}
