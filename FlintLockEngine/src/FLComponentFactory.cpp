//------------------------------------------------------------------------------
//
// File Name:	FLComponentFactory.cpp
// Author(s):	Anthon Reid 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

//******************************************************************************//
// Includes																        //
//******************************************************************************//
#include "stdafx.h" 
#include "FLComponentFactory.h"
#include "Entity.h" 
#include "Transform.h"
#include "Sprite.h"



#include "BehaviourBackgroundAudio.h"
#include "BehaviourSpeaker.h"


#include "Physics.h"
#include "Script.h"
#include "Animation.h"
#include "Audio.h"
#include "Collider.h"
#include "Children.h"
#include "CameraHandler.h"
#include "Owner.h"

#include "Script.h"
#include "BehaviourCamera.h"

#include "AmmoPool.h"
#include "ShieldPool.h"
#include "HealthPool.h"
#include "Tileset.h"

#include "Tilemap.h"

#include "StubBehaviour.h"

#include "BehaviourCursor.h"
#include "Tag.h"
#include "BehaviourTree.h"
#include "ColliderHurt.h"
#include "ColliderEnvironment.h"
#include "Scene.h"
#include "Animator.h"
#include "BehaviourCursor.h"
#include "BehaviourRadialForce.h"



#include "BehaviourExitDoor.h"
#include "Button.h"
#include "BehaviourAmmoIndicators.h"
#include "BehaviourSplashScreen.h"
#include "Pathfinder.h"
#include "Sight.h"
#include "BehaviourAbility.h"

#include "CharacterController.h"


#include "BehaviourScreenShake.h"
#include "ParticleEmitter.h"
#include "UIDisplay.h"
#include "LightSource.h"
#include "BehaviourMapModifier.h"
#include "BehaviourRideAlong.h"
#include "BehaviourTutorial.h"

#include "BehaviourParallax.h"
#include "BehaviourCredits.h"

#include "BehaviourFadeIn.h"
#include "BehaviourFadeOut.h"
#include "BehaviourAudioTrigger.h"
#include "BehaviourSettingView.h"



//******************************************************************************//
// Public Variables															    //
//******************************************************************************//

//******************************************************************************//
// Function Declarations												        //
//******************************************************************************//

static Component& CreateTransform(Entity& entity)
{
	Transform& transform = entity.Add<Transform>();

	return transform;
}

template <typename T>
static Component& CreateComponent(Entity& entity)
{
	T& component = entity.Add<T>();

	return component;
}

template <typename T>
static void WriteComponent(Writer* write, rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer, EntityID id, EntityID arch)
{
	write->Write<T>(writer, id, arch);
}


template <typename T>
static void AddCompoment(FLComponentFactory& componentfactory)
{
	componentfactory.AddComponentCreateFunction(T::TypeName(), CreateComponent<T>);
	componentfactory.AddComponentWriteFunction(T::TypeName(), WriteComponent<T>);
}

void FLComponentFactory::Init()
{
	AddCompoment<Transform>(*this); 
	AddCompoment<Sprite>(*this);
	AddCompoment<BehaviourBackgroundAudio>(*this);
	AddCompoment<BehaviourSpeaker>(*this);
	AddCompoment<Physics>(*this);
	AddCompoment<Script>(*this); 
	AddCompoment<Tag>(*this);
	AddCompoment<Animation>(*this);
	AddCompoment<Audio>(*this);
	AddCompoment<Collider>(*this); 
	AddCompoment<Children>(*this);
	AddCompoment<CameraHandler>(*this); 
	AddCompoment<Owner>(*this);
	AddCompoment<BehaviourCamera>(*this);
	AddCompoment<AmmoPool>(*this);
	AddCompoment<ShieldPool>(*this);
	AddCompoment<HealthPool>(*this);
	AddCompoment<Tileset>(*this);
	AddCompoment<Tilemap>(*this);
	AddCompoment<BehaviourStub>(*this);
	AddCompoment<BehaviourTree>(*this);
	AddCompoment<ColliderHurt>(*this);
	AddCompoment<ColliderEnvironment>(*this); 
	AddCompoment<BehaviourCursor>(*this);
	AddCompoment<Animator>(*this);
	AddCompoment<BehaviourRadialForce>(*this);
	AddCompoment<BehaviourExitDoor>(*this);
	AddCompoment<Button>(*this);	
	AddCompoment<BehaviourSplashScreen>(*this);
	AddCompoment<Pathfinder>(*this);
	AddCompoment<Sight>(*this);
	AddCompoment<CharacterController>(*this);
	AddCompoment<BehaviourScreenShake>(*this);
	AddCompoment<ParticleEmitter>(*this);
	AddCompoment<UIDisplay>(*this);
	AddCompoment<LightSource>(*this);
	AddCompoment<BehaviourMapModifier>(*this);
	AddCompoment<BehaviourRideAlong>(*this);
	AddCompoment<BehaviourTutorial>(*this);
	AddCompoment<BehaviourCredits>(*this);
	AddCompoment<BehaviourFadeIn>(*this);
	AddCompoment<BehaviourFadeOut>(*this);
	AddCompoment<BehaviourAudioTrigger>(*this);
	AddCompoment<BehaviourSettingView>(*this);

}
Component& FLComponentFactory::Create(std::string_view component, Entity& entity)
{

	return mComponentMap.at((std::string)component)(entity);
}

void FLComponentFactory::write(std::string component, Writer* write, rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer, EntityID id, EntityID arch)
{

	mWriterMap.at(component)(write, writer, id, arch);
}


bool FLComponentFactory::Has(std::string_view component) const
{
	auto c = mComponentMap.find((std::string)component);
	if (c != mComponentMap.end())
	{
		return true;
	}

	return false;
}


void FLComponentFactory::AddComponentCreateFunction(std::string_view component, std::function<Component& (Entity&)> function)
{
	mComponentMap.emplace(component, function);
}

void FLComponentFactory::AddComponentWriteFunction(std::string_view component, std::function<void (Writer* write, rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer, EntityID id, EntityID arch)> function)
{
	mWriterMap.emplace(component, function);
}

std::vector<std::string> FLComponentFactory::GetNames() const
{
	std::vector<std::string> names;
	for (auto& component : mComponentMap)
	{
		names.push_back(component.first);
	}
	
	return names;
}