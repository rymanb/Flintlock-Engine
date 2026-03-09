#pragma once
//------------------------------------------------------------------------------
//
// File Name:	FLMenuManager.h
// Author(s):	Riley Durbin
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#include "stdafx.h"
#include "Core.h"
#include "Module.h"
#include "MenuLayout.h"


// Stub Class
class FL_API FLMenuManager : public Module
{
public:
	enum class MenuNums { SwitchCooldownFrames = 5 };

	enum class MoveBackNums { Continue, Found, Done};
	FLMenuManager();
	void Init();
	void Update();
	void Shutdown();

	// Goes to given node in current menu
	void GoToNode(std::string_view nodeName);

	// Goes to the first node of possible next nodes, from the current node
	void GoToDefaultNextNode();

	// From the current node, goes to the node that transitions into it
	void GoBackFromCurrentNode();

	void OpenMenu(std::string_view menuName, bool useFirstNode = true);

	void CloseCurrentMenu();

	static std::string_view Name() { return "FLMenuManager"; }
private:
	// Helper functions
	// Full function, doesn't use current menu of node. Goes to given node in the given menu,
	// Deactivates all other nodes before or on the given node's menu level
	void GoToNode(std::string_view menuName, std::string_view nodeName);

	// Full function, doesn't use current saved menu or node
	// Goes to the first node in the layer following the given node
	void GoToDefaultNextNode(std::string_view menuName, std::string_view currNodeName);

	// Full function, doesn't use current menu or node
	// Starts from the given node, deactivates it, and goes to the node that transitions into it
	void GoBackFromNode(std::string_view menuName, std::string_view nodeName);

	void AddMenu(std::string_view menuName);
	void ReadAllMenus();
	MoveBackNums GoToNode_rec(const MenuLayout::MenuNode* currNode, std::string_view nodeName);

	MoveBackNums GoBackFromNode_rec(const MenuLayout::MenuNode* currNode, std::string_view fromNodeName);

	//  Menus
	std::map<std::string, MenuLayout> mMenus;
	
	std::vector<std::string> mPausedScenes;
	int mMenuSwitchCooldown; // Cooldown used to prevent weird things happenening when switching between menus

	std::string mCurrentMenuName;
	std::string mCurrentNodeName;

	bool mPauseMenuActive;

	glm::vec3 oldCamPos;
	float oldVignetteIntensity;
};