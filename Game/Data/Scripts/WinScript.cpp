#include <FlintLock.h>
#include "Script.h"
#include "Collider.h"
#include "ColliderHurt.h"
#include "Behaviour.h"
#include "Component.h"
#include "Tag.h"
#include "FLEventList.h"
#include "FLEvent.h"

//Global variables-----------------------------------------------------------------------------//
// note: these will be shared between all instances of this script, use member variables for script specific data

//public functions-----------------------------------------------------------------------------//
/*
void __declspec(dllexport) OnCollide(ColliderPtr obj2)
{
	if (obj2)
	{
		ColliderPtr obj1 = CollidingCollider(obj2);
	}
}
*/

void SwitchToWin(int dontNeed = 0)
{
	FLEngine::Instance().Get<FLSceneManager>()->activateScene("Glory Screen");
}
//class declaration----------------------------------------------------------------------------//
extern "C" __declspec(dllexport) class WinScript : public ScriptBase
{
public:
	WinScript() : ScriptBase() {}
	~WinScript() {}

	// CURRENTLY NOT BEING USED !!!!!!!!!!!!!!

	void onInit(Script& script) override
	{
		// init function

		std::function<void(ColliderPtr)> func = [this](ColliderPtr obj2) {OnCollide(obj2); };
		ScriptContainer<ColliderPtr> pkg(func, script.GetHProc());
		// Subscribes to any colliders it has
		if (script.ComponentExists<Collider>())
		{
			Collider& collider = script.ParentHas<Collider>();
			collider.CollisionEvent().Subscribe(pkg, ActionType::onStart);
		}

		/*std::function<void(int)> switchSceneFunc = [this](int) {SwitchToWin(); };
		ScriptContainer<int> sceneSwitchPkg(switchSceneFunc, script.GetHProc());
		EventList::PlayerWinEvent().Subscribe(sceneSwitchPkg, ActionType::onStart);*/

	}

	void onUpdate(Script& script) override
	{
		// update function
	}

	void onShutdown(Script& script) override
	{
		std::function<void(ColliderPtr)> func = [this](ColliderPtr obj2) {OnCollide(obj2); };
		ScriptContainer<ColliderPtr> pkg(func, script.GetHProc());
		// Subscribes to any colliders it has
		if (script.ComponentExists<Collider>())
		{
			Collider& collider = script.ParentHas<Collider>();
			collider.CollisionEvent().Unsubscribe(pkg);
		}

		/*std::function<void(int)> switchSceneFunc = [this](int) {SwitchToWin(); };
		ScriptContainer<int> sceneSwitchPkg(switchSceneFunc, script.GetHProc());
		EventList::PlayerWinEvent().Unsubscribe(sceneSwitchPkg);*/
	}

	// Event functions
	void OnCollide(ColliderPtr obj2)
	{
		if (obj2)
		{
			if (obj2->ComponentExists<Tag>())
			{
				Tag& other = obj2->ParentHas<Tag>();

				if (other.ETag() == "Player")
				{
					int i = 1;
					EventList::PlayerWinEvent().Invoke(i);
				}
			}
		}
	}


private:
	// Member Variables
	// note: use publicInt, publicFloat, publicBool for access in editor

	// Private Functions
	Script* mScript;
};

// Used to create a new instance of the script for each entity
extern "C" __declspec(dllexport) ScriptBase* CreateScript()
{
	return new WinScript(); // return new instance of the class and cast to base class
}

//Private Function Implementation--------------------------------------------------------------//
