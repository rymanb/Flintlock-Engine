//------------------------------------------------------------------------------
//
// File Name:	BehaviourCamera.cpp
// Author(s):	Cyrus Bozorgzad
// Course:		GAM200
//
// Copyright © 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#include "stdafx.h"
#include "Behaviour.h"
#include "BehaviourCamera.h"
#include "FLEngine.h"
#include "IComponentManager.h"
#include "Transform.h"
#include "Owner.h"
#include "CameraHandler.h"

typedef enum States
{
	pInvalid = -1,

}States;



BehaviourCamera::BehaviourCamera(EntityID id)
	: Behaviour(id, BehaviourType::Camera /*<-------REMEMBER THIS*/) // Type can be set only during construction.
{
}


BehaviourCamera::~BehaviourCamera()
{
}

BehaviourCamera::BehaviourCamera(const BehaviourCamera& other) : Behaviour(other)
{
	*this = other;
}

// Create a clone of the current component
BehaviourCamera& BehaviourCamera::Clone() const
{
	BehaviourCamera* newBehaviour = new BehaviourCamera(*this);

	return *newBehaviour;
}

void BehaviourCamera::onInit()
{

}

void BehaviourCamera::onUpdate(float dt)
{
	if (ComponentExists<CameraHandler>() && ComponentExists<Owner>())
	{
		CameraHandler& cameraHandler = ParentHas<CameraHandler>();
		Owner& owner = ParentHas<Owner>();

		EntityID ownerID = owner.GetOwnerID();

		if (Manager()->ParentECS()->HasComponent<Transform>(ownerID))	
		{
			Transform& transformOwner = Manager()->ParentECS()->GetComponentFrommanager<Transform>(ownerID);
			vector2D translationOwner = transformOwner.Translation();
			Camera& camera = cameraHandler.GetCamera();
			glm::vec3 cameraPos = camera.GetTranslationVec3();
			glm::vec3 ownerPos = glm::vec3(translationOwner._x, translationOwner._y, 1);
			glm::vec3 camera2owner = -cameraPos + ownerPos;
			camera2owner *= .1f;
			camera2owner += cameraPos;
			camera.SetTranslationXY(camera2owner.x, camera2owner.y);
			glm::mat2 zoom = camera.GetZoomMat2();

			if (Input::KeyPressed(GLFW_KEY_UP))
			{
				camera.SetZoomXY(zoom[0][0] + .1f, zoom[1][1] + .1f);
			}
			else if (Input::KeyPressed(GLFW_KEY_DOWN))
			{ 
				camera.SetZoomXY(zoom[0][0] - .1f, zoom[1][1] - .1f);

			}
		}
	}
}

void BehaviourCamera::onExit()
{
}