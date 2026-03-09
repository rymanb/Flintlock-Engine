#include <FlintLock.h>
#include "Script.h"
#include "FLEngine.h"
#include "IComponentManager.h"
#include "Transform.h"
#include "Owner.h"
#include "CameraHandler.h"


// vars

// private function declarations


// public funcitons

extern "C" __declspec(dllexport) void CollisionHandler(ColliderPtr obj1, ColliderPtr obj2)
{
	// add code here
}


extern "C" __declspec(dllexport) void Init(Script& script)
{
	// init

}

extern "C" __declspec(dllexport) void Update(Script& script)
{
	// update
	if (script.ComponentExists<CameraHandler>() && script.ComponentExists<Owner>())
	{
		CameraHandler& cameraHandler = script.ParentHas<CameraHandler>();
		Owner& owner = script.ParentHas<Owner>();

		EntityID ownerID = owner.GetOwnerID();

		if (script.Manager()->ParentECS()->HasComponent<Transform>(ownerID))
		{
			Transform& transformOwner = script.Manager()->ParentECS()->GetComponentFrommanager<Transform>(ownerID);
			vector2D translationOwner = transformOwner.Translation();
			cameraHandler.GetCamera().SetTranslationXY(translationOwner._x, translationOwner._y);
		}
	}
}

extern "C" __declspec(dllexport) void Shutdown(Script& script)
{
	// shutdown

}

// private function implementation