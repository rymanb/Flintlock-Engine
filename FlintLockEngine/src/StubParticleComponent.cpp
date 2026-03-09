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
#include "ParticleComponentStub.h"


//******************************************************************************//
// Public Variables															    //
//******************************************************************************//

//******************************************************************************//
// Function Declarations												        //
//******************************************************************************//

ParticleComponentStub::ParticleComponentStub() : ParticleComponent()
{
}

ParticleComponentStub::~ParticleComponentStub()
{
}

void ParticleComponentStub::Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer)
{
}

void ParticleComponentStub::Read(rapidjson::Value& stream)
{
}


void ParticleComponentStub::onSpawn(ParticleInstance& instance)
{
}

void ParticleComponentStub::onUpdate(ParticleInstance& instance)
{
}


void ParticleComponentStub::onDeath(ParticleInstance& instance)
{
}
