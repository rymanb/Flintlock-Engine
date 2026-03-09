//------------------------------------------------------------------------------
//
// File Name:	ECSArchetype.cpp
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
#include "ECSArchetype.h"
#include "Entity.h"

#include "Transform.h"
#include "Sprite.h"




#include "BehaviourBackgroundAudio.h"
#include "Physics.h"
#include "Script.h"
#include "Animation.h"
#include "Audio.h"
#include "Collider.h"
#include "Children.h"
#include "Owner.h"
#include "Script.h"

#include "Tag.h"
#include "BehaviourCamera.h"
#include "AmmoPool.h"
#include "ShieldPool.h"
#include "HealthPool.h"
#include "Tileset.h"
#include "Tilemap.h"



#include "CameraHandler.h"


//******************************************************************************//
// Public Variables															    //
//******************************************************************************//

//******************************************************************************//
// Function Declarations												        //
//******************************************************************************//

ECSArchetype::ECSArchetype() : ECS()
{
}


void ECSArchetype::Add(EntityID originalID, Archetype name, std::vector<std::string> components)
{
	if (mArchetype.count(name))
	{
		if (!components.empty())
		{
			mArchetype[name] = (components);
		}
	}
	else
	{
		mArchetype.emplace(std::make_pair(name, EntityComponents()));

		if (!components.empty())
		{
			mArchetype[name] = std::move(components);
		}
	}


	if (originalID)
	{
		mOriginaID.insert({ name, originalID });
		mOriginalArchetype.insert({ originalID, name });
	}



}

bool ECSArchetype::Has(const Archetype& name)
{
	if (!name.empty())
	{
		for (auto archetype : mArchetype)
		{
			if (archetype.first == name)
			{
				return true;
			}
		}
	}

	return false;
}
