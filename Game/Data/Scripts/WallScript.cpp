#include <FlintLock.h>
#include "BehaviourBullet.h"
#include "Collider.h"
#include "Component.h"
#include "FLEvent.h"
#include "Physics.h"
#include "Script.h"
#include <vector>
#include <algorithm>

// vars


// private function declarations


// public funcitons
class Wall : public ScriptBase
{
public:
	Wall() : ScriptBase() {}
	~Wall() {}

	void onInit(Script& script) override
	{
		// init
		if (script.ComponentExists<Collider>())
		{
			Collider& collider = script.ParentHas<Collider>();
		/*	std::function func(CollisionHandler);

			ScriptContainer<ColliderPtr> pkg(func, script.GetHProc());

			Action<ColliderPtr> act;

			act.Subscribe(pkg, ActionType::onStart);*/
		}

		if (script.ComponentExists<Physics>())
		{
			Physics& physics = script.ParentHas<Physics>();
			physics.Mass() = 10;
		}
	}

	void onUpdate(Script& script) override
	{
		//update
	}

	void onShutdown(Script& script) override
	{

	}
};

extern "C" __declspec(dllexport) void CollisionHandler(ColliderPtr obj1, ColliderPtr obj2)
{
	// add code here
	ECSPtr ecs = obj1->Manager()->ParentECS();

	if (ecs->EManager().Names(obj2->ID()) != "Bullet") //allow bullet bounce off of walls
	{
		Transform& enTran = obj2->ParentHas<Transform>();

		Physics& phy = obj2->ParentHas<Physics>();

		enTran.Translation() = phy.OldTranslation();
	}
}

extern "C" __declspec(dllexport) ScriptBase * CreateScript()
{
	return new Wall();
}
// private function implementation