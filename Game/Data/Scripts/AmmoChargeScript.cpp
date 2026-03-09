#include <FlintLock.h>
#include "Script.h"
#include "Children.h"
#include "AmmoPool.h"
#include "Sprite.h"
#include "FLEvent.h"


// vars




// private function declarations


// public funcitons

void __declspec(dllexport) test(int i) {}

extern "C" __declspec(dllexport) class AmmoCharge : public ScriptBase
{
public:
	AmmoCharge() : ScriptBase() {}
	~AmmoCharge() {}

	void onInit(Script& script) override
	{
		// get the ammo pool

		std::function func(test);
		
		ScriptContainer<int> pkg(func, script.GetHProc());

		Action<int> act;

		act.Subscribe(pkg, ActionType::onStart);

	}

	void onUpdate(Script& script) override
	{

		ECS* MainGameEcs = FLEngine::Instance().Get<FLSceneManager>()->GetScene("Main Game")->GetECS();

		EntityID player = MainGameEcs->EManager().GetIDByName("PlayerParent");

		glm::vec3 camPos(1.0f);
		Camera* camera = FLEngine::Instance().Get<FLCameraController>()->GetCamera("default");
		if (camera)
			camPos = camera->GetTranslationVec3();

		vector2D windims = Camera::WindowSize();






		UpdateTexts(MainGameEcs, script, camPos, windims, player);

		UpdateChargeBar(MainGameEcs, script, camPos, windims, player);

		UpdateAmmoIndicator(MainGameEcs, script, camPos, windims, player);


	}

	void onShutdown(Script& script) override
	{

	}


private:
	// vars
	std::string Text;
	std::string newText;
	std::string ammoT;



	std::string text;

	void UpdateTexts(ECSPtr MainGameEcs, Script& script, glm::vec3& camPos, vector2D& windims, EntityID player);
	void UpdateChargeBar(ECSPtr MainGameEcs, Script& script, glm::vec3& camPos, vector2D& windims, EntityID player);
	void UpdateAmmoIndicator(ECSPtr MainGameEcs, Script& script, glm::vec3& camPos, vector2D& windims, EntityID player);


};

extern "C" __declspec(dllexport) ScriptBase* CreateScript()
{
	return new AmmoCharge();
}

// private function implementation
void AmmoCharge::UpdateTexts(ECSPtr MainGameEcs, Script& script, glm::vec3& camPos, vector2D& windims, EntityID player)
{

	EntityID chargeText = script.Manager()->ParentECS()->EManager().GetIDByName("Charge Text");

	Transform& chargeTextTrans = script.ParentHas<Transform>(chargeText);

	vector2D chargeTextPos((-(windims._x * .5f)) + 150 + camPos.x, -(windims._y * .5f) + 150 + (camPos.y));

	vector2D chargeTextScale(128, 128);

	chargeTextTrans.Scale() = chargeTextScale;
	chargeTextTrans.Translation() = chargeTextPos;




	AmmoPool& ammo = MainGameEcs->GetComponentFrommanager<AmmoPool>(player);


	EntityID ammoText = script.Manager()->ParentECS()->EManager().GetIDByName("AmmoCountIndicator");
	EntityID ammoSprite = script.Manager()->ParentECS()->EManager().GetIDByName("AmmoSprite");


	Transform& ammoTextTrans = script.ParentHas<Transform>(ammoText);
	Transform& ammoSpriteTrans = script.ParentHas<Transform>(ammoSprite);

	vector2D ammoTextPos(((windims._x * .5f)) - 350 + camPos.x, -(windims._y * .5f) + 150 + (camPos.y));

	vector2D ammoIndicatorPos( ammoTextPos._x + 100, ammoTextPos._y);

	vector2D ammoTextScale(64, 64);
	vector2D ammoIndicatorScale(32, 64);

	Sprite& ammoTextSprite = script.ParentHas<Sprite>(ammoText);

	int j = 1;

	if (ammo.PoolCurr() > 0)
	{
		script.ParentECS()->SetEntityState(ammoText, true);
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
			ammoTextTrans.Translation() = ammoIndicatorPos + vector2D(((ammoIndicatorScale._x + ammoIndicatorScale._x / 2.0f) * k), ammoIndicatorScale._y * j);

			switch (ammo.Type())
			{
			case AmmoType::aExplosive:
				ammoTextSprite.FrameIndex() = 1;
				ammoTextSprite.Draw();
				break;
			case AmmoType::aShield:
				ammoTextSprite.FrameIndex() = 3;
				ammoTextSprite.Draw();
				break;
			case AmmoType::aSlow:
				ammoTextSprite.FrameIndex() = 2;
				ammoTextSprite.Draw();
				break;
			case AmmoType::aNormal:
				ammoTextSprite.FrameIndex() = 0;
				ammoTextSprite.Draw();
				break;
			}

			if (i == 4)
			{
				j = -j;
			}
		}

		ammoTextTrans.Scale() = ammoIndicatorScale;
	}
	else
	{
		script.ParentECS()->SetEntityState(ammoText, false);
	}
	ammoSpriteTrans.Scale() = ammoTextScale*2;
	ammoSpriteTrans.Translation() = ammoTextPos;

}

void AmmoCharge::UpdateChargeBar(ECSPtr MainGameEcs, Script& script, glm::vec3& camPos, vector2D& windims, EntityID player)
{
	AmmoPool& ammo = MainGameEcs->GetComponentFrommanager<AmmoPool>(player);
	EntityID explode_fill = 0;
	EntityID slow_fill = 0;
	EntityID shield_fill = 0;
	EntityID bar_fill = 0;
	explode_fill = script.Manager()->ParentECS()->EManager().GetIDByName("ExplosionBar");
	slow_fill = script.Manager()->ParentECS()->EManager().GetIDByName("SlowBar");
	shield_fill = script.Manager()->ParentECS()->EManager().GetIDByName("ShieldBar");
	if (ammo.Type() == AmmoType::aExplosive)
	{
		script.ParentECS()->SetEntityState(explode_fill, true);
		script.ParentECS()->SetEntityState(slow_fill, false);
		script.ParentECS()->SetEntityState(shield_fill, false);
		bar_fill = explode_fill;
	}
	else if (ammo.Type() == AmmoType::aSlow)
	{
		script.ParentECS()->SetEntityState(slow_fill, true);
		script.ParentECS()->SetEntityState(explode_fill, false);
		script.ParentECS()->SetEntityState(shield_fill, false);
		bar_fill = slow_fill;
	}
	else if (ammo.Type() == AmmoType::aShield)
	{
		script.ParentECS()->SetEntityState(shield_fill, true);
		script.ParentECS()->SetEntityState(explode_fill, false);
		script.ParentECS()->SetEntityState(slow_fill, false);
		bar_fill = shield_fill;
	}
	else
	{
		script.ParentECS()->SetEntityState(explode_fill, false);
		script.ParentECS()->SetEntityState(slow_fill, false);
		script.ParentECS()->SetEntityState(shield_fill, false);
		bar_fill = 0;
	}


		Transform& trans = script.ParentHas<Transform>();
		vector2D emptyScale(512, 128);
		trans.Scale() = emptyScale;

		trans.Rotation() = 0;


		vector2D emptyDrawPos(-(windims._x * .5f) + 500 + camPos.x, -(windims._y * .5f) + 150 + (camPos.y));
		trans.Translation() = emptyDrawPos;


		if (bar_fill)
		{
			Transform& fillTrans = script.ParentHas<Transform>(bar_fill);


			vector2D fillScale(((float)ammo.CurrCharge() / (float)ammo.MaxCharge()) * 512, 128);
			float scale = fillScale._x / (emptyScale._x);
			float offset = emptyScale._x / (fillScale._x);
			if (scale > 0.5f)
			{
				scale = 0.0f;
			}
			vector2D barDrawPos;
			if (bar_fill == shield_fill)
			{
				vector2D pos((-(windims._x * .5f) + emptyScale._x + 32) - (fillScale._x/12) - ((fillScale._x/2) * offset) + (fillScale._x/2) + camPos.x, -(windims._y * .5f) + 150 + camPos.y);
				barDrawPos = pos;
			}
			else
			{
				vector2D pos((-(windims._x * .5f) + (48 * scale)) - 12 + camPos.x + (fillScale._x) + fillScale._x * scale, -(windims._y * .5f) + 150 + camPos.y);
				barDrawPos = pos;
			}
			fillTrans.Scale() = fillScale;
			fillTrans.Translation() = barDrawPos;
		}
}

void AmmoCharge::UpdateAmmoIndicator(ECSPtr MainGameEcs, Script& script, glm::vec3& camPos, vector2D& windims, EntityID player)
{
	AmmoPool& ammo = MainGameEcs->GetComponentFrommanager<AmmoPool>(player);

	EntityID indicator = script.Manager()->ParentECS()->EManager().GetIDByName("Ammo Indicator");

	Transform& indicatorTrans = script.ParentHas<Transform>(indicator);
	Sprite& sprite = script.ParentHas<Sprite>(indicator);

	vector2D indicatorPos(-(windims._x * .5f) + 300 + camPos.x, -(windims._y * .5f) + 250 + (camPos.y));

	vector2D indicatorScale(64, 64);

	indicatorTrans.Scale() = indicatorScale;
	indicatorTrans.Translation() = indicatorPos;
	int itr = 0;
	for (auto type : ammo.Ammo())
	{
		vector2D offset(128* itr, 0);

		vector2D newPos;
		newPos = indicatorPos + offset;

		if (type.first == AmmoType::aExplosive)
		{
			indicatorTrans.Translation() = newPos;
			sprite.FrameIndex() = 1;
			sprite.Draw();
		}
		if (type.first == AmmoType::aSlow)
		{
			indicatorTrans.Translation() = newPos;
			sprite.FrameIndex() = 2;
			sprite.Draw();
		}
		if (type.first == AmmoType::aShield)
		{
			indicatorTrans.Translation() = newPos;
			sprite.FrameIndex() = 3;
			sprite.Draw();
		}
		if (type.first == AmmoType::aNormal)
		{
			indicatorTrans.Translation() = newPos;
			sprite.FrameIndex() = 0;
			sprite.Draw();
		}

		++itr;
	}

}
