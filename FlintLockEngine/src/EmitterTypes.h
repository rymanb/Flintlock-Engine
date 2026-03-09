#pragma once
//------------------------------------------------------------------------------
//
// File Name:	Particles.h
// Author(s):	Cyrus Bozorgzad 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

//******************************************************************************//
// Includes																        //
//******************************************************************************//
#include "stdafx.h"
#include "Core.h"
#include "Module.h"
#include "Sprite.h"
#include "ParticleInstance.h"
//******************************************************************************//
// Definitions  														        //
//******************************************************************************//


//******************************************************************************//
// Public constants														        //
//******************************************************************************//

//******************************************************************************//
// Public structures													        //
//********c**********************************************************************//

struct EmitterType
{
	virtual void onSpawn(ParticleInstance& instance) = 0;
	virtual void onUpdate(ParticleInstance& instance) = 0;
	virtual void onDeath(ParticleInstance& instance) = 0;
};

struct FlameEmitter : public EmitterType
{
	static void onSpawn(ParticleInstance& instance);
	static void onUpdate(ParticleInstance& instance);
	static void onDeath(ParticleInstance& instance);
};

