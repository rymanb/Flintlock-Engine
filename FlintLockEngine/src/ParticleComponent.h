#pragma once
//------------------------------------------------------------------------------
//
// File Name:	filename.h
// Author(s):	First Name 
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
#include "ParticleInstance.h"

//******************************************************************************//
// Definitions  														        //
//******************************************************************************//
typedef class ParticleEmitter* ParticleEmitterPtr;


//******************************************************************************//
// Public constants														        //
//******************************************************************************//

//******************************************************************************//
// Public structures													        //
//******************************************************************************//

class ParticleComponent
{
public:
	ParticleComponent()
		: mParent (nullptr)
	{
	}

	~ParticleComponent()
	{
	}

	virtual void Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer) = 0;
	virtual void Read(rapidjson::Value& stream) = 0;

	virtual std::string_view Name() const = 0;

	virtual void onSpawn(ParticleInstance& instance) = 0;
	virtual void onUpdate(ParticleInstance& instance) = 0;
	virtual void onDeath(ParticleInstance& instance) = 0;

	virtual ParticleComponent* Clone() = 0;

	rapidjson::Value& GetMemberValue(rapidjson::Value& component, const std::string& memberName)
	{
		rapidjson::GenericMemberIterator itr = component.FindMember(memberName.c_str());
		rapidjson::Value& v = itr->value;
		return v;
	}

	ParticleEmitterPtr Parent()  { return mParent; }

	void SetParent(ParticleEmitterPtr parent) { mParent = parent; }

private:
	ParticleEmitterPtr mParent;  
};

