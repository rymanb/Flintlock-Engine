#pragma once
//------------------------------------------------------------------------------
//
// File Name:	Audio.h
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
#include "Core.h"
#include "Module.h"
#include "Component.h"
#include <../Win32/AkFilePackageLowLevelIOBlocking.h>  // GameObjectID
#include "SoundEngine/Common/FLSound.h"

//******************************************************************************//
// Definitions  														        //
//******************************************************************************//



//******************************************************************************//
// Public constants														        //
//******************************************************************************//

//******************************************************************************//
// Public structures													        //
//******************************************************************************//

class FL_API Audio : public Component
{
public:
	Audio(EntityID parent);
	Audio(const Audio& other);
	Audio& Clone() const;
	void Read(rapidjson::Value& component);

	static std::string TypeName() { return "Audio"; }

	~Audio() {};

	// Event functions
	void PlayEvent(const wchar_t* eventName, AkGameObjectID GOID = FLSound::UniversalGOID());

	EntityID ID() { return Component::ID(); };

	IComponentManagerPtr Manager() { return Component::Manager(); }

private:
	std::string Name() const override { return TypeName(); }


};