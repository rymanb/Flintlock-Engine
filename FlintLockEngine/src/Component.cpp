//------------------------------------------------------------------------------
//
// File Name:	Component.cpp
// Author(s):	Anthon Reid 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#include "stdafx.h"
#include "Core.h"
#include "Component.h"
#include "IComponentManager.h"
#include "ECS.h"
#include "FLEngine.h"


void Component::DestroyParentEntity(bool destroy)
{
	Manager()->ParentECS()->SetToDestroyEntity(ID(), destroy);
}

void Component::DestroyParentEntity(EntityID id, bool destroy)
{
	Manager()->ParentECS()->SetToDestroyEntity(id, destroy);
}

ECSPtr Component::ParentECS()
{
	return Manager()->ParentECS();
}

ECSPtr Component::ParentArchetypeECS()
{
	return Manager()->ParentECS()->ParentScene()->mArchetypeECS;
}

ECSPtr Component::SceneSpecificECS(std::string scenename)
{
	return FLEngine::Instance().Get<FLSceneManager>()->GetScene(scenename)->GetECS();
}


bool Component::QueuedToBeDestroyed()
{
	return ParentECS()->EntityIsDestroyed(ID());
}

void Component::SetEntityState(bool active)
{
	ParentECS()->SetEntityState(ID(), active);
}

void Component::SetEntityState(EntityID id, bool active)
{
	ParentECS()->SetEntityState(id, active);
}