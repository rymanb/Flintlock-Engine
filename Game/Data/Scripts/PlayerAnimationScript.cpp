#include <FlintLock.h>
#include "Script.h"
#include "FLInput.h"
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
#include "Owner.h"
#include "AudioEvent.h"
#include "FLEngine.h"
#include "FLCameraController.h"

// vars


// private function declarations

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

// public funcitons
static int getFrameIndex(float degrees, Bodyparts type)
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
	// add code here

}

// private function implementation
void UpdateLocation(Script& script, float dt)
{
	UNREFERENCED_PARAMETER(dt);
	if (script.ComponentExists<Transform>() && script.ComponentExists<Owner>())
	{
		Transform& transform = script.ParentHas<Transform>();
		Owner& owner = script.ParentHas<Owner>();

		EntityID ownerID = owner.GetOwnerID();

		if (script.ComponentExists<Transform>(ownerID))
		{
			Transform& transformOwner = script.ParentHas<Transform>(ownerID);
			transform.Translation() = transformOwner.Translation();
		}
	}
}


extern "C" __declspec(dllexport) void Init(Script& script)
{
	// init
	if (script.ComponentExists<Animation>())
	{
		Animation& animation = script.ParentHas<Animation>();
		animation.Play(12, .1f, 1, 0, false);
	}
	if (script.StateCurr() == pIdle)
	{

	}

}

extern "C" __declspec(dllexport) void Update(Script& script)
{
	// update
	Bodyparts bodypart = Bodyparts::INVALID;
	if (script.ComponentExists<Sprite>() && script.ComponentExists<Transform>() && script.ComponentExists<Animation>())
	{

		Sprite& sprite = script.ParentHas<Sprite>();
		Transform& transform = script.ParentHas<Transform>();
		Animation& animation = script.ParentHas<Animation>();

		int area = sprite.GetSpriteSource()->GetCols() * sprite.GetSpriteSource()->GetRows();
		switch (area)
		{
		case (12 * 8):
			bodypart = Bodyparts::TORSO;
			break;
		case 16:
			bodypart = Bodyparts::HEAD;
			break;
		default:
			break;
		}

		glm::vec4 mousePos = glm::vec4(Input::Instance().MouseTranslation(), 0, 1);
		//glm::mat4 camView = FLEngine::Instance().Get<FLCameraController>()->GetCamera("default")->GetViewTransform();
		//glm::vec4 mousePosCam = camView * mousePos;
		//printf("mouse X: %f ---- mouse.Y: %f\n", mousePosCam.x, mousePosCam.y);

		vector2D& transl = transform.Translation();
		glm::vec2 glmTranls = transl.glm();

		//printf("pos X: %f ---- pos.Y: %f\n", glmTranls.x, glmTranls.y);


		if (bodypart == Bodyparts::HEAD)
			glmTranls.y += 35;
		if (bodypart == Bodyparts::TORSO)
			glmTranls.y += 15;

		Camera* camera = FLEngine::Instance().Get<FLCameraController>()->GetCamera("default");
		if (camera)
			glmTranls = camera->TranslateVec2(glmTranls);

		glm::vec2 result = { -glmTranls.x + mousePos.x, glmTranls.y - mousePos.y };

		float radians = atan2f(result.x, result.y);
		float degrees = (radians * 180.0f / (float)M_PI);
		int frameIndex = 0;
		if (bodypart == Bodyparts::HEAD)
			frameIndex = getFrameIndex(degrees, bodypart);




		if (bodypart == Bodyparts::TORSO)
		{
			enum class directions { UP, DOWN, RIGHT, LEFT, INVALID = -1 };
			float absdegrees = fabsf(degrees);

			directions latHemi = directions::INVALID;
			directions longHemi = directions::INVALID;
			directions eighth = directions::INVALID;

			int section = 0;

			if (degrees > 0)
				latHemi = directions::RIGHT;
			else
				latHemi = directions::LEFT;

			if (absdegrees > 90)
				longHemi = directions::UP;
			else
				longHemi = directions::DOWN;

			if (longHemi == directions::DOWN)
				if (absdegrees / 45 > 1)
					eighth = directions::UP;
				else
					eighth = directions::DOWN;
			else
				if ((absdegrees - 90) / 45 > 1)
					eighth = directions::UP;
				else
					eighth = directions::DOWN;


			if (latHemi == directions::RIGHT)
			{
				if (longHemi == directions::UP)
				{
					if (eighth == directions::UP)
						section = 0;
					else
						section = 1;
				}
				else
				{
					if (eighth == directions::UP)
						section = 2;
					else
						section = 3;
				}
			}
			else
			{
				if (longHemi == directions::DOWN)
				{
					if (eighth == directions::DOWN)
						section = 4;
					else
						section = 5;
				}
				else
				{
					if (eighth == directions::DOWN)
						section = 6;
					else
						section = 7;
				}
			}

			//printf("LAT = %d --- LONG = %d --- EIGHTH = %d ============== UP = 0, DOWN = 1, RIGHT = 2, LEFT = 3\n", latHemi, longHemi, eighth);

			bool reverse = true;
			animation.SetPlayReverse(false);

			if (Input::KeyDown(GLFW_KEY_W) && Input::KeyDown(GLFW_KEY_D))
			{
				frameIndex = 1;
				if (section == 0 || section == 1 || section == 2 || section == 7)
					reverse = false;
			}
			else if (Input::KeyDown(GLFW_KEY_S) && Input::KeyDown(GLFW_KEY_D))
			{
				frameIndex = 3;
				if (section == 1 || section == 2 || section == 3 || section == 4)
					reverse = false;
			}
			else if (Input::KeyDown(GLFW_KEY_S) && Input::KeyDown(GLFW_KEY_A))
			{
				frameIndex = 5;
				if (section == 3 || section == 4 || section == 5 || section == 6)
					reverse = false;
			}
			else if (Input::KeyDown(GLFW_KEY_W) && Input::KeyDown(GLFW_KEY_A))
			{
				frameIndex = 7;
				if (section == 5 || section == 6 || section == 7 || section == 0)
					reverse = false;
			}
			else if (Input::KeyDown(GLFW_KEY_W))
			{
				frameIndex = 0;
				if (absdegrees > 90)
					reverse = false;
			}
			else if (Input::KeyDown(GLFW_KEY_D))
			{
				frameIndex = 2;
				if (degrees > 0)
					reverse = false;
			}
			else if (Input::KeyDown(GLFW_KEY_S))
			{
				frameIndex = 4;
				if (absdegrees < 90)
					reverse = false;
			}
			else if (Input::KeyDown(GLFW_KEY_A))
			{
				frameIndex = 6;
				if (degrees < 0)
					reverse = false;
			}

			if (reverse)
			{
				if (frameIndex > (8 / 2))
					frameIndex = frameIndex % (8 / 2);
				else
					frameIndex = 8 - ((8 / 2) - frameIndex);
				animation.SetPlayReverse(true);

			}

			frameIndex *= sprite.GetSpriteSource()->GetCols();

		}
		animation.SetFrameOffset(frameIndex);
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

			if (bodypart == Bodyparts::TORSO)
			{
				animation.Start();
				std::vector<unsigned int>playFrames = { 3, 8 };
				AudioEvent::PlayAnimationAudio(&animation, "PLAYER_FOOT", playFrames);
			}
			else
				animation.Pause();

			UpdateLocation(script, Time::DeltaTime());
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

extern "C" __declspec(dllexport) void Shutdown(Script& script)
{
	// shutdown

}

