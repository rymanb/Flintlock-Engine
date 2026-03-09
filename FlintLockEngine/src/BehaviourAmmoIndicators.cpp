//------------------------------------------------------------------------------
//
// File Name:	BehaviourAmmoIndicators.cpp
// Author(s):	Anthon Reid 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "Behaviour.h"
#include "BehaviourAmmoIndicators.h"
#include "FLEngine.h"
#include "IComponentManager.h"
#include "Sprite.h"
#include "AmmoPool.h"
#include "Tag.h"
#include "FLGraphics.h"
#include "BehaviorPlayer.h"
#include "Collider.h"

typedef enum States
{
	pInvalid = -1,

}States;



BehaviourAmmoIndicators::BehaviourAmmoIndicators(EntityID id)
	: Behaviour(id, BehaviourType::AmmoCharge) // Type can be set only during construction.
{
}


BehaviourAmmoIndicators::~BehaviourAmmoIndicators()
{
}

BehaviourAmmoIndicators::BehaviourAmmoIndicators(const BehaviourAmmoIndicators& other) : Behaviour(other)
{
	*this = other;
}

// Create a clone of the current component
ComponentPtr BehaviourAmmoIndicators::Clone() const
{
	return new BehaviourAmmoIndicators(*this);
}

void BehaviourAmmoIndicators::onInit()
{
	if (StateCurr() == pInvalid)
	{

	}
}

void BehaviourAmmoIndicators::onUpdate(float dt)
{

	ECS* MainGameEcs = FLEngine::Instance().Get<FLSceneManager>()->GetScene("Main Game")->GetECS();

	EntityID player = MainGameEcs->EManager().GetIDByName("PlayerParent");

	if (player)
	{
		glm::vec3 camPos(1.0f);
		Camera* camera = FLEngine::Instance().Get<FLCameraController>()->GetCamera("default");
		if (camera)
			camPos = camera->GetTranslationVec3();

		vector2D windims = Camera::WindowSize();


		//UpdateChargeBar(MainGameEcs, camPos, windims, player);

		UpdateChargeFill(MainGameEcs, camPos, windims, player);

		UpdateAmmoIndicator(MainGameEcs, camPos, windims, player);

		UpdateChargeindicator(MainGameEcs, camPos, windims, player);

		UpdatePickupIndicator(MainGameEcs, camPos, windims, player);

		UpdateAmmoIndicator(MainGameEcs, camPos, windims, player);

		UpdateAmmoCountIndicator(MainGameEcs, camPos, windims, player);
	}

	std::string currScene = FLEngine::Instance().Get<FLSceneManager>()->GetCurrent();
	if (currScene == "Level 1") // Currently only works for level 1, as no enemies in boss level
	{
		// get all enemies
		std::vector<glm::vec2> enemies;
		Scene* scene = FLEngine::Instance().Get<FLSceneManager>()->GetScene("Level 1");
		if (scene)
		{
			ECS* ecs = scene->GetECS();
			if (ecs)
			{
				for (auto& ent : ecs->EManager().mInternalEntities)
				{
					if (ecs->HasComponent<Tag>(ent.first) && ecs->GetComponentFrommanager<Tag>(ent.first).HasTag("Enemy"))
					{
						enemies.push_back(ecs->GetComponentFrommanager<Transform>(ent.first).Translation().glm());
					}
				}
			}
		}
		auto tup = FLEngine::Instance().Get<FLSceneManager>()->GetPlayer();
		glm::vec2 playerPos = std::get<1>(tup)->GetComponentFrommanager<Transform>(std::get<0>(tup)).Translation().glm();

		for (auto enemy : enemies)
		{
			glm::vec2 dir = glm::normalize(enemy - playerPos);
			glm::vec2 pos = playerPos + dir * 100.0f;
			glm::vec2 scale = glm::vec2(20.0f);

			glm::mat4 trans = glm::translate(glm::mat4(1.0f), glm::vec3(pos, 0.0f));
			glm::mat4 scaleMat = glm::scale(trans, glm::vec3(scale, 1.0f));

			glm::vec2 camPos = FLEngine::Instance().Get<FLCameraController>()->GetMainCamera()->GetTranslationVec3();
			glm::vec2 windims = { 1920, 1080 };

			// check if enemy is within the camera view
			if (enemy.x > camPos.x - windims.x / 2.0f && enemy.x < camPos.x + windims.x / 2.0f &&
				enemy.y > camPos.y - windims.y / 2.0f && enemy.y < camPos.y + windims.y / 2.0f)
			{
				std::get<1>(tup)->GetComponentFrommanager<BehaviourPlayer>(std::get<0>(tup)).SetEnemySpottedFlag(true);
			}
			else
			{
				// draw the indicator
				FLEngine::Instance().Get<FLGfx>()->AddDebugRenderCall(scaleMat, ColliderType::Circle);
			}

		}
	}

	
}

void BehaviourAmmoIndicators::onExit()
{
}

void BehaviourAmmoIndicators::UpdateChargeBar(ECSPtr MainGameEcs, glm::vec3& camPos, vector2D& windims, EntityID player)
{
	Transform& trans = ParentHas<Transform>();
	vector2D emptyScale(256, 64);
	trans.Scale() = emptyScale;

	trans.Rotation() = 0;


	vector2D emptyDrawPos(-(windims._x * .5f) + 250 + camPos.x, -(windims._y * .5f) + 75 + (camPos.y));
	trans.Translation() = emptyDrawPos;

}

void BehaviourAmmoIndicators::UpdateChargeFill(ECSPtr MainGameEcs, glm::vec3& camPos, vector2D& windims, EntityID player)
{
	AmmoPool& ammo = MainGameEcs->GetComponentFrommanager<AmmoPool>(player);
	EntityID explode_fill = 0;
	EntityID slow_fill = 0;
	EntityID shield_fill = 0;
	EntityID bar_fill = 0;
	explode_fill = Manager()->ParentECS()->EManager().GetIDByName("ExplosionBar");
	slow_fill = Manager()->ParentECS()->EManager().GetIDByName("SlowBar");
	shield_fill = Manager()->ParentECS()->EManager().GetIDByName("ShieldBar");
	vector2D emptyScale(256, 64);
	if (ammo.Type() == AmmoType::aExplosive)
	{
		ParentECS()->SetEntityState(explode_fill, true);
		ParentECS()->SetEntityState(slow_fill, false);
		ParentECS()->SetEntityState(shield_fill, false);
		bar_fill = explode_fill;
	}
	else if (ammo.Type() == AmmoType::aSlow)
	{
		ParentECS()->SetEntityState(slow_fill, true);
		ParentECS()->SetEntityState(explode_fill, false);
		ParentECS()->SetEntityState(shield_fill, false);
		bar_fill = slow_fill;
	}
	else if (ammo.Type() == AmmoType::aShield)
	{
		ParentECS()->SetEntityState(shield_fill, true);
		ParentECS()->SetEntityState(explode_fill, false);
		ParentECS()->SetEntityState(slow_fill, false);
		bar_fill = shield_fill;
	}
	else
	{
		ParentECS()->SetEntityState(explode_fill, false);
		ParentECS()->SetEntityState(slow_fill, false);
		ParentECS()->SetEntityState(shield_fill, false);
		bar_fill = 0;
	}

	if (bar_fill)
	{
		Transform& fillTrans = ParentHas<Transform>(bar_fill);


		vector2D fillScale(((float)ammo.CurrCharge() / (float)ammo.MaxCharge()) * 256, 64);
		float scale = fillScale._x / (emptyScale._x);
		float offset = emptyScale._x / (fillScale._x);
		if (scale > 0.5f)
		{
			scale = 0.0f;
		}
		vector2D barDrawPos;
		if (bar_fill == shield_fill)
		{
			vector2D pos((-(windims._x * .5f) + emptyScale._x + 16.0f) - (fillScale._x / 12) - ((fillScale._x / 2) * offset) + (fillScale._x / 2) + camPos.x, -(windims._y * .5f) + 74.95f + camPos.y);
			barDrawPos = pos;
		}
		else
		{
			vector2D pos((-(windims._x * .5f) + (24 * scale)) - 5.5f + camPos.x + (fillScale._x) + fillScale._x * scale, -(windims._y * .5f) + 74.95f + camPos.y);
			barDrawPos = pos;
		}
		fillTrans.Scale() = fillScale;
		fillTrans.Translation() = barDrawPos;
	}
}


void BehaviourAmmoIndicators::UpdateChargeindicator(ECSPtr MainGameEcs, glm::vec3& camPos, vector2D& windims, EntityID player)
{
	EntityID chargeText = Manager()->ParentECS()->EManager().GetIDByName("Charge Icon");

	Transform& chargeTextTrans = ParentHas<Transform>(chargeText);

	vector2D chargeTextPos((-(windims._x * .5f)) + 75 + camPos.x, -(windims._y * .5f) + 75 + (camPos.y));

	vector2D chargeTextScale(64, 64);

	chargeTextTrans.Scale() = chargeTextScale;
	chargeTextTrans.Translation() = chargeTextPos;
}

void BehaviourAmmoIndicators::UpdatePickupIndicator(ECSPtr MainGameEcs, glm::vec3& camPos, vector2D& windims, EntityID player)
{
	AmmoPool& ammo = MainGameEcs->GetComponentFrommanager<AmmoPool>(player);

	EntityID indicator = Manager()->ParentECS()->EManager().GetIDByName("Ammo Indicator");

	Transform& indicatorTrans = ParentHas<Transform>(indicator);
	Sprite& sprite = ParentHas<Sprite>(indicator);

	//vector2D indicatorPos(-(windims._x * .5f) + 175 + camPos.x, -(windims._y * .5f) + 125 + (camPos.y));

	//vector2D indicatorScale(32, 32);

	//indicatorTrans.Scale() = indicatorScale;
	//indicatorTrans.Translation() = indicatorPos;

	glm::vec2 mousePos = Input::Instance().MouseTranslation();
	vector2D mouse(mousePos.x, mousePos.y);


	glm::vec2 mouseTrans = Input::MouseTranslationInWorld();
	vector2D mouseT(mouseTrans.x, mouseTrans.y);

	indicatorTrans.Translation() = mouseT;

	int itr = 0;

	//for (int i = 0; i < 3; i++)
	//{
	//	vector2D offset(64 * (float)i, 0);

	//	vector2D newPos;
	//	newPos = indicatorPos + offset;

	//	indicatorTrans.Translation() = newPos;
	//	sprite.FrameIndex() = 0;
	//	sprite.Draw();
	//}

	bool hasAmmo = false;
	for (auto type : ammo.Ammo())
	{
		//vector2D offset(64 * (float)itr, 0);

		//vector2D newPos;
		////newPos = indicatorPos + offset;

		if (ammo.HasAmmoType(type.first) && type.first != AmmoType::aNormal)
		{
			hasAmmo = true;
		}

		if (type.first == AmmoType::aExplosive)
		{

			//indicatorTrans.Translation() = newPos;
			sprite.FrameIndex() = 0;
			sprite.Draw();
		}
		if (type.first == AmmoType::aSlow)
		{
			//indicatorTrans.Translation() = newPos;
			sprite.FrameIndex() = 2;
			sprite.Draw();
		}
		if (type.first == AmmoType::aShield)
		{
			//indicatorTrans.Translation() = newPos;
			sprite.FrameIndex() = 1;
			sprite.Draw();
		}

		if (type.first != AmmoType::aNormal)
		{
			++itr;
		}
	}

	if (!hasAmmo)
	{
		sprite.FrameIndex() = 3;
		sprite.Draw();
	}
}

void BehaviourAmmoIndicators::UpdateAmmoCountIndicator(ECSPtr MainGameEcs, glm::vec3& camPos, vector2D& windims, EntityID player)
{
	EntityID ammoCount = Manager()->ParentECS()->EManager().GetIDByName("AmmoCountIndicator");

	Transform& ammoCountTrans = ParentHas<Transform>(ammoCount);

	vector2D ammoCountPos(((windims._x * .5f)) - 175 + camPos.x, -(windims._y * .5f) + 75 + (camPos.y));

	vector2D ammoIndicatorScale(16, 32);

	vector2D ammoCountScale(32, 32);

	Sprite& ammoCountSprite = ParentHas<Sprite>(ammoCount);

	AmmoPool& ammo = MainGameEcs->GetComponentFrommanager<AmmoPool>(player);

	vector2D ammoIndicatorPos(ammoCountPos._x + 50, ammoCountPos._y);


	int j = 1;

	if (ammo.PoolCurr() > 0)
	{
		ParentECS()->SetEntityState(ammoCount, true);
		for (int i = 0; i < (int)ammo.PoolCurr(); i++)
		{
			int k = 0;
			if (i > 4)
			{
				k = i - 5;
			}
			else
			{
				k = i;
			}
			ammoCountTrans.Translation() = ammoIndicatorPos + vector2D(((ammoIndicatorScale._x + ammoIndicatorScale._x / 2.0f) * k), ammoIndicatorScale._y * j);

			switch (ammo.Type())
			{
			case AmmoType::aExplosive:
				ammoCountSprite.FrameIndex() = 1;
				ammoCountSprite.Draw();
				break;
			case AmmoType::aShield:
				ammoCountSprite.FrameIndex() = 3;
				ammoCountSprite.Draw();
				break;
			case AmmoType::aSlow:
				ammoCountSprite.FrameIndex() = 2;
				ammoCountSprite.Draw();
				break;
			case AmmoType::aNormal:
				ammoCountSprite.FrameIndex() = 0;
				ammoCountSprite.Draw();
				break;
			}

			if (i == 4)
			{
				j = -j;
			}
		}

		ammoCountTrans.Scale() = ammoIndicatorScale;
	}
	else
	{
		ParentECS()->SetEntityState(ammoCount, false);
	}
}

void BehaviourAmmoIndicators::UpdateAmmoIndicator(ECSPtr MainGameEcs, glm::vec3& camPos, vector2D& windims, EntityID player)
{
	AmmoPool& ammo = MainGameEcs->GetComponentFrommanager<AmmoPool>(player);

	EntityID ammoSprite = Manager()->ParentECS()->EManager().GetIDByName("AmmoSprite");

	vector2D ammoTextScale(32, 32);

	Transform& ammoSpriteTrans = ParentHas<Transform>(ammoSprite);

	vector2D ammoTextPos(((windims._x * .5f)) - 175 + camPos.x, -(windims._y * .5f) + 75 + (camPos.y));

	Sprite& ammoIndicatorSprite = ParentHas<Sprite>(ammoSprite);

	switch (ammo.Type())
	{
	case AmmoType::aExplosive:
		ammoIndicatorSprite.FrameIndex() = 1;
		break;
	case AmmoType::aShield:
		ammoIndicatorSprite.FrameIndex() = 3;
		break;
	case AmmoType::aSlow:
		ammoIndicatorSprite.FrameIndex() = 2;
		break;
	case AmmoType::aNormal:
		ammoIndicatorSprite.FrameIndex() = 0;
		break;
	}

	ammoSpriteTrans.Scale() = ammoTextScale * 2;
	ammoSpriteTrans.Translation() = ammoTextPos;
}
