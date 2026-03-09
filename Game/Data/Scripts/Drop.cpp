#include <FlintLock.h>
#include "Script.h"
#include "Tag.h"
#include "AmmoPool.h"

// vars
extern "C" __declspec(dllexport) class Drop : public ScriptBase
{
public:
	Drop() : ScriptBase() {}
	~Drop() {}

	void onInit(Script& script) override
	{
		// get the ammo pool
		
	}

	void onUpdate(Script& script) override
	{
		counter++;
		// if the player is in the trigger
		if (playerInTrigger)
		{
			// if the player presses the pickup key
			if (Input::KeyDown(GLFW_KEY_E))
			{
				// add ammo to the ammo poo
				std::cout << "Picked up ammo" << std::endl;
			}
		}
	}

	void onShutdown(Script& script) override
	{

	}


private:
	// vars
	bool playerInTrigger = false;
	int counter = 0;

};

extern "C" __declspec(dllexport) ScriptBase* CreateScript()
{
	return new Drop();
}

extern "C" __declspec(dllexport) void CollisionHandler(ColliderPtr obj1, ColliderPtr obj2)
{
}
// private function implementation