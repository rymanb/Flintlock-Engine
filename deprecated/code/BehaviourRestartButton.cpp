//------------------------------------------------------------------------------
//
// File Name:	BehaviourRestartButton.cpp
// Author(s):	Riley Durbin 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

//******************************************************************************//
// Includes																        //
//******************************************************************************//
#include "stdafx.h"
#include "Behaviour.h"
#include "BehaviourRestartButton.h"
#include "FLEngine.h"
#include "IComponentManager.h"
#include "Sprite.h"
#include "Collider.h"
#include "ColliderHurt.h"
#include "Tag.h"
#include "FLInput.h"
#include "FLEventList.h" // Restart main scene event
#include "FLSceneManager.h" // Restarting main scene
#include "FLEvent.h"
#include "Scene.h"
#include "FLEntityFactory.h"


typedef enum States
{
	pInvalid = -1,
	pIdle = 0

}States;
// cursor state
// 


BehaviourRestartButton::BehaviourRestartButton(EntityID id)
	: Behaviour(id, BehaviourType::RestartButton) // Type can be set only during construction.
{

}


BehaviourRestartButton::~BehaviourRestartButton()
{
}

BehaviourRestartButton::BehaviourRestartButton(const BehaviourRestartButton& other) : Behaviour(other)
{
	*this = other;
}

// Create a clone of the current component
BehaviourRestartButton BehaviourRestartButton::Clone() const
{
	return BehaviourRestartButton(*this);
}

void BehaviourRestartButton::Init()
{

}
void BehaviourRestartButton::onInit()
{
	if (ComponentExists<Collider>())
	{
		//ParentHas<Collider>().CollisionEvent().Subscribe([this](ColliderPtr obj2) {OnCollide(obj2); }, ActionType::onStart);	
		ParentHas<Collider>().CollisionEvent().SubscribeMember(BehaviourRestartButton, OnCollide, "Collider");
	}
	//EventList::RestartMainGameEvent().Subscribe([this](int placeholder) { RestartMainScene(placeholder); }, ActionType::onStart);

}

void BehaviourRestartButton::onUpdate(float dt)
{
	(dt);
		switch (StateCurr())
		{
		case pInvalid:
			break;
		}
}

void BehaviourRestartButton::onExit()
{
	if (ComponentExists<Collider>())
	{
		ParentHas<Collider>().CollisionEvent().Unsubscribe([this](ColliderPtr obj2) {OnCollide(obj2); });
	}
	//EventList::RestartMainGameEvent().Unsubscribe([this](int placeholder) { RestartMainScene(placeholder); });

}

void BehaviourRestartButton::Shutdown()
{
	onExit();
}

void BehaviourRestartButton::OnCollide(ColliderPtr obj2)
{
	if (obj2)
	{
		if (ComponentExists<Collider>())
		{
			if (obj2->ComponentExists<Tag>())
			{
				Tag& other = obj2->ParentHas<Tag>();

				if (other.ETag() == "Cursor")
				{
					// On click
					if (Input::MouseReleased(GLFW_MOUSE_BUTTON_LEFT))
					{
						FLSceneManager* manager = FLEngine::Instance().Get<FLSceneManager>();
						manager->Restart() = true;
					}
					else if (Input::MousePressed(GLFW_MOUSE_BUTTON_LEFT)) // On release
					{
						if (ComponentExists<Transform>())
						{
							vector2D& scale = ParentHas<Transform>().Scale();
							scale._x += 5 * sin(Time::DeltaTime());
						}
					}
					else // On hover
					{
						
					}
				}
			}
		}
	}
}

void BehaviourRestartButton::RestartMainScene(int placeholder)
{
	
	FLSceneManager* manager = FLEngine::Instance().Get<FLSceneManager>()->Instance();

	std::vector<std::string> scNames;
	// detatch all scripts


	scNames.push_back("Main Game");
	scNames.push_back("InGame UI");
	scNames.push_back("Background");
	for (int i = 0; i < scNames.size(); i++)
	{
		Scene* scene = manager->GetScene(scNames[i]);
		if (scene)
		{
			// Detaches each script
			for (auto& ent : scene->mInternalECS->EManager().ID()) // Entities in main scene
			{
				if (scene->mInternalECS->HasComponent<Script>(ent.first))
				{
					scene->mInternalECS->GetComponentFrommanager<Script>(ent.first).Detatch();
				}
			}

			delete scene;

			// Creates a fresh scene using saved name
			scene = new Scene();
			scene->name = scNames[i];

			scene->SceneDeserialize(scene->name, true); // Re-reads scene

			// may have to init cameras
		}
	}
	

	FLSceneManager* scManager = FLEngine::Instance().Get<FLSceneManager>();

	// Activates other scenes
	FLEngine::Instance().Get<FLSceneManager>()->activateScene("Main Game");
	FLEngine::Instance().Get<FLSceneManager>()->activateScene("InGame UI");
	FLEngine::Instance().Get<FLSceneManager>()->activateScene("Background");

	//FLEngine::Instance().Get<FLCameraController>()->GetMainCamera()->SetTranslationXY(0, 0);
	FLEngine::Instance().Get<FLSceneManager>()->deactivateScene("Main Menu");

	// Deativates win scene
	FLEngine::Instance().Get<FLSceneManager>()->deactivateScene("Glory Screen");
}
