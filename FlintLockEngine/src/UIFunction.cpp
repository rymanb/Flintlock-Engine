//------------------------------------------------------------------------------
//
// File Name:	UIDisplay.h
// Author(s):	Riley Durbin 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#include "stdafx.h"
#include "Component.h"
#include "UIFunction.h"
#include "Transform.h"
#include "AmmoPool.h"
#include "Animation.h"
#include "FLEngine.h"
#include "ShieldPool.h"
#include "FLEntityFactory.h"
#include "HealthPool.h"
#include "FlintLock.h"
#include "ParticleEmitter.h"
#include "TransformMod.h"
#include "ParticleSettings.h"
#include "FLEngine.h"
#include "IComponentManager.h"

#include "Sprite.h"
#include "Transform.h"
#include "Tag.h"
#include "FLGraphics.h"

#include "Collider.h"

void UIFunction::Init()
{
}

void UIFunction::Shutdown()
{
}

UIFunction::UIPositionFunc UIFunction::GetPositionFunc(std::string name)
{
	if (mPositionFuncs.contains(name))
	{
		return mPositionFuncs[name];
	}
	else
	{
		return NULL;
	}
}

UIFunction::UIUpdateFunc UIFunction::GetUpdateFunc(std::string name)
{
	if (mUpdateFuncs.contains(name))
	{
		return mUpdateFuncs[name];
	}
	else
	{
		return NULL;
	}
}

void UIFunction::AddPositionFunc(const char* name, UIPositionFunc func)
{
	mPositionFuncs.emplace(name, func);
}

void UIFunction::AddUpdateFunc(const char* name, UIUpdateFunc func)
{
	mUpdateFuncs.emplace(name, func);
}


// UI Functions here

