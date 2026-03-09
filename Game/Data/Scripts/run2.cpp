#include <FlintLock.h>
#include "Transform.h"
#include "FLEngine.h"
#include "FLCameraController.h"
#include "Camera.h"
#include <iostream>

static int temp = 500;
static int temp2 = 200;
static int temp3 = 400;

extern "C" __declspec(dllexport) void Init(Transform& trans)
{


}

extern "C" __declspec(dllexport) void Update(Transform& trans)
{
	temp++;
	if (Input::KeyDown(GLFW_KEY_D))
	{
		trans.Translation()._x += 1000 * Time::DeltaTime();
	}
	if (Input::KeyDown(GLFW_KEY_A))
	{
		trans.Translation()._x -= 1000 * Time::DeltaTime();
	}


	//Camera* cam = FLEngine::Instance().Get<FLCameraController>()->GetCamera("default");
	//cam->IncrementTranslationXY(1, 1);

}

extern "C" __declspec(dllexport) void Shutdown(Transform& trans)
{


}
