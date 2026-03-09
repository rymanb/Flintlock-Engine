//------------------------------------------------------------------------------
//
// File Name:	filename.cpp
// Author(s):	firstname Lastname 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

//******************************************************************************//
// Includes																        //
//******************************************************************************//
#include "stdafx.h"
#include "FLParticleComponentFactory.h"
#include "AlphaMod.h"
#include "PhysicsMod.h"
#include "LifetimeMod.h"
#include "TransformMod.h"
#include "SizeMod.h"
#include "ParticleSettings.h"
#include "RotationMod.h"
#include "TintMod.h"
#include "PulseMod.h"
#include "AnimationMod.h"
//******************************************************************************//
// Public Variables															    //
//******************************************************************************//

//******************************************************************************//
// Function Declarations												        //
//******************************************************************************//

template <typename T>
static T* CreateParticleComponent()
{
	return new T();
}

template <typename T>
static void AddParticleComponent(FactoryTemplate<ParticleComponent*>& factory)
{
	factory.AddCreateFunction<ParticleComponent*>(T::TypeName(), CreateParticleComponent<T>);
}

ParticleComponent* FLParticleComponentFactory::Create(std::string_view component)
{
	return mParticleComponentMap.Create<ParticleComponent*>(component);
}

void FLParticleComponentFactory::Init()
{
	AddParticleComponent<AlphaMod>(mParticleComponentMap);
	AddParticleComponent<PhysicsMod>(mParticleComponentMap);
	AddParticleComponent<LifetimeMod>(mParticleComponentMap);
	AddParticleComponent<TransformMod>(mParticleComponentMap);
	AddParticleComponent<SizeMod>(mParticleComponentMap);
	AddParticleComponent<ParticleSettings>(mParticleComponentMap);
	AddParticleComponent<RotationMod>(mParticleComponentMap);
	AddParticleComponent<TintMod>(mParticleComponentMap);
	AddParticleComponent<PulseMod>(mParticleComponentMap);
	AddParticleComponent<AnimationMod>(mParticleComponentMap);
}

bool FLParticleComponentFactory::Has(std::string_view component) const
{
	return mParticleComponentMap.Has<ParticleComponent*>(component);
}

std::vector<std::string> FLParticleComponentFactory::GetNames() const
{
	return mParticleComponentMap.GetNames();
}
