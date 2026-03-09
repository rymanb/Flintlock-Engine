//------------------------------------------------------------------------------
//
// File Name:	ObjectComponentPannel.h
// Author(s):	Ryman Barnett 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#pragma once
#include "stdafx.h"
#include "Core.h"
#include "Module.h"
#include "ImGuiPannel.h"



class ObjectComponentPannel
{
public:

	ObjectComponentPannel(ImGuiPannel* parent);

	void Render();
	void ArchetypeEditor();
	
	void drawComponentTree(ECS* opt = nullptr, std::string obj = "");
	void drawObjectTree(EntityID obj);

	void BehaviourAdd(EntityID id, ECS* ecs);

	void componentDropDown(ECS* ecs, EntityID obj);

	void DisplayAddComponentEntry(const std::string& entryName, ECS* ecs, EntityID obj);
	
private:
	ImGuiPannel* pannel;
	ComponentViews* view;

	std::string name = "";
	std::string objRename = "";

	std::pair<EntityID, ECS*> copy = { 0,nullptr };

	//Arch
	std::string pathE = "";
	
	bool showHidden = false;


	struct ComponenentSorter
	{
		bool operator()(auto left, auto right)const
		{
			return left < right;
		}
	};
};