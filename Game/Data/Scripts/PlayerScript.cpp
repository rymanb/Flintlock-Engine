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
#include "Tag.h"
#include "AmmoPool.h"
#include "ShieldPool.h"
#include "HealthPool.h"
#include "Pool.h"
#include "Children.h"
#include "BehaviourReload.h"
#include "Collider.h"
#include "ColliderHurt.h"
#include "ColliderEnvironment.h"


static int mAction = 0;
static int speed = 200;

class __declspec(dllimport) EntityFactory;

typedef enum Player
{
	pInvalid = -1,
	pIdle,
	pMove,

}playerStates;

enum PlayerActions
{
	pNone,
	pReloading,
	pShooting,
};

enum class Bodyparts
{
	HEAD,
	TORSO,
	LEGS,
	INVALID = -1
};

void SetPlayerShooting(Script& script);

void UpdatePlayerState(Script& script);

void UpdatePlayerReload(Script& script);

void SpawnPlayerReload(Script& script);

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
	ECSPtr ecs = obj1->Manager()->ParentECS();
	if (obj2->ComponentExists<Tag>())
	{
		Tag& other = obj2->ParentHas<Tag>();

		if (other.ETag() == "Enemy Bullet")
		{
			//printf("OOF OUCH MY BONES!\n");
		}
	}
}

void OnEnvironmentCollide(ColliderPtr obj2)
{
	if (obj2)
	{

	}
}

void OnHurtBoxCollide(ColliderPtr obj2)
{
	if (obj2)
	{

		ColliderPtr obj1 = &ParentHas<ColliderHurt>();
		if (obj1)
		{
			if (obj2->ComponentExists<Tag>())
			{
				Tag& other = obj2->ParentHas<Tag>();

				if (other.ETag() == "Enemy Bullet")
				{
					printf("OOF OUCH MY BONES!\n");
				}
				if (other.ETag() == "Drop") //allow bullet bounce off of walls
				{
					//other.DestroyParentEntity(true);
					//other.Manager()->ParentECS()->SetToDestroyEntity(other.ID(), true);
				}
			}
		}
	}
}
void UpdateVelocity(float dt, Script& script)
{
	UNREFERENCED_PARAMETER(dt);
	if (script.ComponentExists<Physics>())
	{
		Physics& physics = script.ParentHas<Physics>();


		if (Input::KeyDown(GLFW_KEY_W))
		{
			physics.Velocity()._y = speed;
		}
		else if (Input::KeyDown(GLFW_KEY_S))
		{
			physics.Velocity()._y = -speed;
		}
		else
		{
			physics.Velocity()._y = 0.0f;
		}
		if (Input::KeyDown(GLFW_KEY_A))
		{
			physics.Velocity()._x = -speed;
		}
		else if (Input::KeyDown(GLFW_KEY_D))
		{
			physics.Velocity()._x = speed;
		}
		else
		{
			physics.Velocity()._x = 0.0f;
		}
	}
}

extern "C" __declspec(dllexport) void Init(Script & script)
{
	if (script.ComponentExists<Collider>())
	{
		//std::function bind = std::bind(&BehaviourPlayer::OnCollide, this, std::placeholders::_1);
		//ParentHas<Collider>().Subscribe(bind);
		//script.ParentHas<Collider>().mCollision.SubscribeScriptFunc(OnCollide, [script]()->bool {return script.isValid(); }); // may be a bad idea
	}
	/*
	if (script.ComponentExists<Collider>())
	{
		Collider& collider = script.ParentHas<Collider>();
		collider.SetCollisionHandler(CollisionHandler);
	}
	*/
	if (script.StateCurr() == pIdle)
	{

	}

	if (script.ComponentExists<Collider>())
	{
		Collider& collider = script.ParentHas<Collider>();
		collider.CollisionEvent().Subscribe([script](ColliderPtr obj2) {OnCollide(obj2); }, ActionType::onUpdate);
	}

	if (script.ComponentExists<ColliderHurt>())
	{
		ColliderHurt& collider = script.ParentHas<ColliderHurt>();
		collider.CollisionEvent().Subscribe([script](ColliderPtr obj2) {OnCollide(obj2); }, ActionType::onUpdate);
	}
	if (script.ComponentExists<ColliderEnvironment>())
	{
		ColliderEnvironment& collider = script.ParentHas<ColliderEnvironment>();
		collider.CollisionEvent().Subscribe([script](ColliderPtr obj2) {OnCollide(obj2); }, ActionType::onUpdate);
	}
}


extern "C" __declspec(dllexport) void Update(Script & script)
{
	speed = script.ints["speed"];

	UpdatePlayerState(script);

	SetPlayerShooting(script);


	if (script.ComponentExists<Collider>())
	{
		Collider& collider = script.ParentHas<Collider>();
		if (collider.CollisionEvent().IsActive())
		{
			collider.CollisionEvent().InvokeEvent();
		}
	}

	if (script.ComponentExists<ColliderHurt>())
	{
		ColliderHurt& collider = script.ParentHas<ColliderHurt>();
		if (collider.CollisionEvent().IsActive())
		{
			collider.CollisionEvent().InvokeEvent();
		}
	}
	if (script.ComponentExists<ColliderEnvironment>())
	{
		ColliderEnvironment& collider = script.ParentHas<ColliderEnvironment>();
		if (collider.CollisionEvent().IsActive())
		{
			collider.CollisionEvent().InvokeEvent();
		}
	}
}

void UpdatePlayerState(Script& script)
{
	if (script.ComponentExists<Sprite>() && script.ComponentExists<Transform>() && script.ComponentExists<Animation>())
	{

		Sprite& sprite = script.ParentHas<Sprite>();
		Transform& transform = script.ParentHas<Transform>();
		Animation& animation = script.ParentHas<Animation>();

		glm::vec2 mousePos = Input::Instance().MouseTranslation();
		//printf("MOUSEPOS.X = %f -- MOUSEPOS.Y = %f\n", mousePos.x, mousePos.y);
		
		vector2D& transl = transform.Translation();
		glm::vec2 glmTranls = transl.glm();
		glmTranls = FLEngine::Instance().Get<FLCameraController>()->GetCamera("default")->TranslateVec2(glmTranls);
		glm::vec2 result = { -glmTranls.x + mousePos.x, glmTranls.y - mousePos.y };

		float radians = atan2f(result.x, result.y);
		float degrees = (radians * 180.0f / (float)M_PI);
		int frameIndex = getFrameIndex(degrees, Bodyparts::TORSO);
		frameIndex *= 12;

		animation.SetFrameOffset(frameIndex);
		//torsoFI = getFrameIndex(degrees1, bodytypes::TORSO);
		//torsoFI *= 12;
		//torsoFI += animationframe;
	}
	if (script.ComponentExists<Animation>())
	{
		Animation& animation = script.ParentHas<Animation>();
		switch (script.StateCurr())
		{
		case pIdle:
			animation.Pause();
			if (Input::KeyDown(GLFW_KEY_W) ||
				Input::KeyDown(GLFW_KEY_A) ||
				Input::KeyDown(GLFW_KEY_S) ||
				Input::KeyDown(GLFW_KEY_D))
			{
				script.StateNext() = pMove;
			}
			break;
		case pMove:
			animation.Start();
			UpdateVelocity(Time::DeltaTime(), script);
			if (!Input::KeyDown(GLFW_KEY_W) &&
				!Input::KeyDown(GLFW_KEY_A) &&
				!Input::KeyDown(GLFW_KEY_S) &&
				!Input::KeyDown(GLFW_KEY_D))
			{
				script.StateNext() = pIdle;
			}
			break;
		}
	}
}

void SetPlayerShooting(Script& script)
{
	if (script.ComponentExists<AmmoPool>())
	{
		AmmoPool& ammoP = script.ParentHas<AmmoPool>();
		int& ammo = ammoP.PoolCurr();

		if (ammo > 0)
		{
			if (Input::MouseTriggered(GLFW_MOUSE_BUTTON_1))
			{
				mAction = pShooting;

				Entity bullet = script.SpawnEntity(script.Manager()->ParentECS(), "Bullet");

				bullet.Name() = bullet.Name() + std::to_string((int)bullet.ID());

				ECS* parentEcs = script.Manager()->ParentECS();

				ECSArchetype* archetypeEcs = script.Manager()->ParentECS()->ParentScene()->GetArchetypeECS();

				bullet.Read(parentEcs, archetypeEcs, "PlayerBullet");

				Transform& trans2 = bullet.Get<Transform>();
				trans2.Translation() = script.ParentHas<Transform>().Translation();


				--ammo;
			}

		}

		if (ammo < 0)
		{
			ammo = 0;
		}

		if (ammo == 0)
		{
			UpdatePlayerReload(script);
		}
	}
}

void SpawnPlayerReload(Script& script)
{

	ECS* inGameUIEcs = FLEngine::Instance().Get<FLSceneManager>()->GetScene("InGame UI")->GetECS();


	Entity circle = script.SpawnEntity(inGameUIEcs, "Reload Cirlce");


	ECSArchetype* archetypeEcs = inGameUIEcs->ParentScene()->GetArchetypeECS();

	circle.Read(inGameUIEcs, archetypeEcs, "ReloadCircle");


	Camera* camera = FLEngine::Instance().Get<FLCameraController>()->GetCamera("default");

	if (camera)
	{
		//glm::vec2 mousePos = Input::Instance().MouseTranslation();

		//mousePos = camera->TranslateVec2(mousePos);

		//glm::mat4 cameraView = camera->GetViewTransform();
		//glm::vec4 mouseTranslated = glm::vec4(cameraView[3][0] + mousePos.x, cameraView[3][1] + mousePos.y, 1, 0);

		//vector2D mouseVec2D = vector2D(mouseTranslated.x, mouseTranslated.y);

		Transform& circleTrans = circle.Get<Transform>();
		glm::vec2 mousePos = Input::Instance().MouseTranslation();
		vector2D mouse(mousePos.x, mousePos.y);

		circleTrans.Translation() = script.ParentHas<Transform>().Translation();

		if (inGameUIEcs->HasComponent<BehaviourReload>(circle.ID()))
		{
			BehaviourReload& reload = inGameUIEcs->GetComponentFrommanager<BehaviourReload>(circle.ID());

			if (reload.ReloadTimer() == 0)
			{
				reload.ReloadTimer() = 3.0f;
			}
		}

		if (circle.Has<Children>())
		{
			Children& child = circle.Get<Children>();

			for (EntityID id : child.ChildrenID())
			{
				if (inGameUIEcs->HasComponent<Transform>(id))
				{
					Transform& trans = inGameUIEcs->GetComponentFrommanager<Transform>(id);

					trans.Translation() = circleTrans.Translation();

					if (inGameUIEcs->EManager().Names(id) == "ReloadSweetSpot")
					{
						trans.Rotation() = 180.0f;
					}
				}
			}
		}
	}
}

void UpdatePlayerReload(Script& script)
{
	ECS* parentEcs = script.Manager()->ParentECS();

	if (script.ComponentExists<AmmoPool>())
	{
		AmmoPool& ammoP = script.ParentHas<AmmoPool>();
		int& ammo = ammoP.PoolCurr();

		if (ammo > 0)
		{
			if (Input::MouseTriggered(GLFW_MOUSE_BUTTON_1))
			{
				mAction = pShooting;

				Entity bullet = script.SpawnEntity(script.Manager()->ParentECS(), "Bullet");

				bullet.Name() = bullet.Name() + std::to_string((int)bullet.ID());

				ECSArchetype* archetypeEcs = script.Manager()->ParentECS()->ParentScene()->GetArchetypeECS();

				bullet.Read(parentEcs, archetypeEcs, "PlayerBullet");

				Transform& trans2 = bullet.Get<Transform>();
				trans2.Translation() = script.ParentHas<Transform>().Translation();

				--ammo;
			}

		}


		if (ammo < 0)
		{
			ammo = 0;
		}

		if (ammo == 0)
		{
			if (mAction != pReloading)
			{
				if (Input::KeyPressed(GLFW_KEY_R))
				{

					mAction = pReloading;

					SpawnPlayerReload(script);
				}
			}

		}

	}
}


extern "C" __declspec(dllexport) void Shutdown(Script & script)
{
	//script.ParentHas<Collider>().Unsubscribe(OnCollide);
	//script.ParentHas<Collider>().mCollision.UnsubscribeScriptFunc(OnCollide, [script]()->bool {return script.isValid(); });


	//if (script.ComponentExists<Collider>())
	//{
	//	script.ParentHas<Collider>().CollisionEvent().Unsubscribe([script](ColliderPtr obj2) {OnCollide(obj2); });

	//}
	//if (script.ComponentExists<ColliderHurt>())
	//{
	//	script.ParentHas<ColliderHurt>().CollisionEvent().Unsubscribe([script](ColliderPtr obj2) {OnCollide(obj2); });
	//}
	//if (script.ComponentExists<ColliderEnvironment>())
	//{
	//	script.ParentHas<ColliderEnvironment>().CollisionEvent().Unsubscribe([script](ColliderPtr obj2) {OnCollide(obj2); });
	//}
}
