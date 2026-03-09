//------------------------------------------------------------------------------
//
// File Name:	FLtutorialManager.cpp
// Author(s):	Anthon Ried
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#pragma once
#include "stdafx.h"
#include "FLTutorialManager.h"
#include "FLSceneManager.h"

#include "AmmoPool.h"


void FLTutorialManager::Init()
{
	//mTutorials.emplace("ReloadTutorial", std::make_pair(std::bind(&FLTutorialManager::ReloadTutorial), false));
	//mTutorials.emplace("ShootingTutorial", std::make_pair(std::bind(&FLTutorialManager::ShootingTutorial), false));
	//mTutorials.emplace("PickupTutorial", std::make_pair(std::bind(&FLTutorialManager::PickupTutorial), false));
	//mTutorials.emplace("AbilityTutorial", std::make_pair(std::bind(&FLTutorialManager::AbilityTutorial), false));
}

void FLTutorialManager::Update()
{
	for (auto& tutorial : mTutorialList)
	{
		if (mTutorials.contains(tutorial))
		{
			if (!mTutorials.at(tutorial).second)
			{
				mTutorials.at(tutorial).second = mTutorials.at(tutorial).first();
			}
		}
	}

}

void FLTutorialManager::Shutdown()
{
	mTutorials.clear();
}

void FLTutorialManager::SetTutorialFlag(bool flag)
{
	mTutorial = flag;
}

bool FLTutorialManager::GetTutorialFlag()
{
	return mTutorial;
}

