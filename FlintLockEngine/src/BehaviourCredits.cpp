//------------------------------------------------------------------------------
//
// File Name:	BehaviourCredits.cpp
// Author(s):	Anthon Reid 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "Behaviour.h"
#include "BehaviourCredits.h"
#include "Physics.h"
#include "FLEngine.h"
#include "IComponentManager.h"
#include "Tag.h"
#include "BehaviourSplashScreen.h"
typedef enum States
{
	pInvalid = -1,

}States;



BehaviourCredits::BehaviourCredits(EntityID id)
	: Behaviour(id, BehaviourType::Credits) // Type can be set only during construction.
{
}


BehaviourCredits::~BehaviourCredits()
{
}

BehaviourCredits::BehaviourCredits(const BehaviourCredits& other) : Behaviour(other)
{
	*this = other;
}

BehaviourCredits& BehaviourCredits::operator=(const BehaviourCredits& other)
{
	Behaviour::operator=(other);
	// Add specific variables

	return *this;
}

void BehaviourCredits::Read(rapidjson::Value& stream)
{
	Behaviour::Read(stream);
	/// Read specific variavles
}


void BehaviourCredits::Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer)
{
	BehaviourCredits& beh = *this;

	writer.StartObject();

	// Write variables
	// Key with name
	// Then write variable
	writer.Key("type");
	writer.String(beh.Name().data());

	writer.EndObject();
}

// Create a clone of the current component
ComponentPtr BehaviourCredits::Clone() const
{
	return new BehaviourCredits(*this);
}

void BehaviourCredits::Init()
{
	SubscribeEvent();
}


void BehaviourCredits::onInit()
{
	if (StateCurr() == pInvalid)
	{

	}
}

void BehaviourCredits::onUpdate(float dt)
{
	(dt);
		switch (StateCurr())
		{
		case pInvalid:
			break;
		}

		glm::vec3 camPos(1.0f);
		Camera* camera = FLEngine::Instance().Get<FLCameraController>()->GetCamera("other");
		if(!camera)
			Camera* camera = FLEngine::Instance().Get<FLCameraController>()->GetCamera("editor");
		if (camera)
		{
			camPos = camera->GetTranslationVec3();

			vector2D windims = Camera::WindowSize();

			if (ComponentExists<Transform>() && ComponentExists<Physics>())
			{
				Transform& transform = ParentHas<Transform>();
				Physics& physics = ParentHas<Physics>();

				vector2D& pos = transform.Translation();
				vector2D& vel = physics.Velocity();
				vector2D& scale = transform.Scale();

				vel.Set(0, 100);

				if (pos._y > (windims._y*0.5f) + scale._y/2)
				{
					if (!ComponentExists<BehaviourSplashScreen>())
					{
						DestroyParentEntity(true);
					}
					EntityID id = 0;
					int count = 0;
					for (auto& ent : ParentECS()->EManager().Entitie())
					{
						if (ParentECS()->HasComponent<Tag>(ent.first) &&
							(ParentECS()->GetComponentFrommanager<Tag>(ent.first).HasTag("Credits")))
						{
							++count;
							id = ent.first;
						}
					}

					if (count <= 1 && id == ID())
					{
						if (ComponentExists<BehaviourSplashScreen>())
						{
							ParentHas<BehaviourSplashScreen>().TriggerNextLayer();
						}
		/*				FLSceneManager* manager = FLEngine::Instance().Get<FLSceneManager>();
						manager->SwitchScene("Main Menu");*/
					}
				}
			}
		}

}

void BehaviourCredits::onExit()
{
}

void BehaviourCredits::Shutdown()
{
	UnSubscribeEvent();
}


void BehaviourCredits::OnHurtBoxCollide(ColliderPtr obj2)
{
	if (obj2)
	{
	}
}

void BehaviourCredits::OnEnvironmentCollide(ColliderPtr obj2)
{
	if (obj2)
	{
	}
}

void BehaviourCredits::OnCollide(ColliderPtr obj2)
{
	if (obj2)
	{
	}
}
