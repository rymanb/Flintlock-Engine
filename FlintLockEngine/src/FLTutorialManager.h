//------------------------------------------------------------------------------
//
// File Name:	FLTutorialManager.cpp
// Author(s):	Anthon Ried
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "Core.h"
#include "Module.h"
#include "FLEvent.h"
#include <unordered_map>


// Stub Class
class FL_API FLTutorialManager : public Module
{
public:
	void Init() override;
	void Update() override;
	void Shutdown() override;

	void SetTutorialFlag(bool flag);
	bool GetTutorialFlag();

	static std::string_view Name() { return "FLTutorialManager"; }
private:

	bool mTutorial = false;
	std::unordered_map<std::string, std::pair< std::function<bool()> , bool>> mTutorials;

	std::string mTutorialList[5]{"ShootingTutorial", "ReloadTutorial", "PickupTutorial", "AbilityTutorial" };
};