#include <FlintLock.h>
#include "Owner.h"
#include "Script.h"
#include "ECS.h"


// vars


// private function declarations


// public funcitons

class EnemyHurt : public ScriptBase
{
public:
	EnemyHurt() : ScriptBase() {}
	~EnemyHurt() {}

	void onInit(Script& script) override
	{
		// get the ammo pool
		//ammoPool = script.getOwner().getComponent<AmmoPool>();
	}

	void onUpdate(Script& script) override
	{
		// update transform
		if (script.ComponentExists<Owner>())
		{
			Owner parent = script.ParentHas<Owner>();
			EntityID parentId = parent.GetOwnerID();
			Transform pTran = parent.ParentHas<Transform>(parentId);
			Transform& cTran = script.ParentHas<Transform>();
			cTran.Translation() = pTran.Translation();
		}
	}

	void onShutdown(Script& script) override
	{

	}
};

extern "C" __declspec(dllexport) void CollisionHandler(ColliderPtr obj1, ColliderPtr obj2)
{
	// add code here
}

extern "C" __declspec(dllexport) ScriptBase* CreateScript()
{
	return new EnemyHurt();
}

// private function implementation