//------------------------------------------------------------------------------
//
// File Name:	FLMenuManager.cpp
// Author(s):	Riley Durbin
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#include "stdafx.h"
#include "FLMenuManager.h"
#include "MenuLayout.h"
#include "FLEngine.h"
#include "Windows.h" // Sleep
#include "FLEvent.h" // Subscribing/ Unsubscribing
#include "FLEventList.h" // pausing event

#include "FLInput.h" // Pausing
#include "FLGraphics.h"



FLMenuManager::FLMenuManager()
	: mMenuSwitchCooldown(0)
	, mPauseMenuActive(false) //RILEY NOTE: Won't reset if I quit out
	, mCurrentMenuName("Settings Menu")
	, oldVignetteIntensity(0)
{
}

// Module functionality -------------------------------------------------------------
void FLMenuManager::Init()
{
	// Removes any current menus
	for (auto menu : mMenus)
	{
		menu.second.Delete();
	}
	mMenus.clear();

	//AddMenu("Settings Menu");
	ReadAllMenus();

	mCurrentMenuName = "Settings Menu"; // NOTE: Currently defaults to settings, but keep this in mind if that should change

	// Sets current node as default layer of default menu
	if (mMenus.contains(mCurrentMenuName))
	{
		const MenuLayout::MenuNode* firstNode = mMenus[mCurrentMenuName].FirstNode();
		if (firstNode)
		{
			mCurrentNodeName = firstNode->name;
		}
	}
}

void FLMenuManager::Update()
{
	if (mMenuSwitchCooldown != 0)
	{
		mMenuSwitchCooldown -= 1;

		if (mMenuSwitchCooldown < 0)
		{
			mMenuSwitchCooldown = 0; // Cooldown done, resets to 0
		}
	}

	bool menuSwitched = false;
	
	if (FLEngine::Instance().Get<FLSys>()->GetGuiLayer() == nullptr)
	{
		menuSwitched = Input::KeyPressed(GLFW_KEY_ESCAPE);
	}
	else
	{
		menuSwitched = Input::KeyPressed(GLFW_KEY_F11);
	}
	
	if (menuSwitched)
	{
		EventList::PauseGameEvent().Invoke(1);
		OpenMenu("Pause Menu");
		/*GoToDefaultNextNode();*/ // RILEY NOTE: Currently, we only have the settings part of the menu, so we just want to transition directly. However, when we have more than just the settings, remove this line
		// Camera
		//Camera* mainCamera = FLEngine::Instance().Get<FLCameraController>()->GetMainCamera();
		//oldCamPos = mainCamera->GetTranslationVec3();
		//mainCamera->SetTranslationVec3(glm::vec3(0, 0, 0));

		
		//FLGfx* graphics = FLEngine::Instance().Get<FLGfx>();
		////graphics->SetVignetteColor(glm::vec3(0, 0, 0));
		//oldVignetteValue = graphics->GetVignetteValue();
		//graphics->SetVignetteValue(0);

		//graphics->SetRunLighting(false);
	}
	if (Input::KeyPressed(GLFW_KEY_F10))
	{
		EventList::ResumeGameEvent().Invoke(1);
		//Camera* mainCamera = FLEngine::Instance().Get<FLCameraController>()->GetMainCamera();
		//mainCamera->SetTranslationVec3(oldCamPos);

		//FLGfx* graphics = FLEngine::Instance().Get<FLGfx>();
		//graphics->SetVignetteValue(oldVignetteValue);
	}
}

void FLMenuManager::Shutdown()
{

	// Deletes each menu
	for (std::pair<std::string, MenuLayout> menu : mMenus)
	{
		menu.second.Delete();
	}
	mMenus.clear();
}

// Setters -------------------------------------------------------------

void FLMenuManager::AddMenu(std::string_view menuName)
{
	MenuLayout newMenu = MenuLayout();
	newMenu.Read(menuName.data());

	mMenus.emplace(std::make_pair(menuName.data(), newMenu)); // Adds read menu to menu container
}

void FLMenuManager::ReadAllMenus()
{
	// Read in all menus in Menus folder
	std::string path = "./Data/Menus/";
	std::filesystem::path p(path);
	for (auto& entry : std::filesystem::directory_iterator(p))
	{
		std::string fileName = entry.path().filename().string(); // Name of menu file
		std::string menuName = fileName.substr(0, fileName.size() - 5); // Removes .json, leaves just menu name

		AddMenu(menuName); // Creates menu with menu name
	}
}

// Usage functions----------------------------------------------------------------


void FLMenuManager::GoToNode(std::string_view menuName, std::string_view nodeName)
{
	// Ensures given name of map is valid
	if (mMenus.contains(menuName.data()) == false)
	{
		Trace::log("Tried to access menu named " + std::string(menuName) + " but menu does not exist");
		return;
	}

	if (mMenuSwitchCooldown == 0)
	{
		MenuLayout& workingMenu = mMenus.at(menuName.data()); // gets menu

		// Finds and activates scene
		MoveBackNums result = GoToNode_rec(workingMenu.FirstNode(), nodeName);
		if (result == MoveBackNums::Found || result == MoveBackNums::Done) // Node found, in either first level, or a succeding level
		{
			mMenuSwitchCooldown += static_cast<int>(MenuNums::SwitchCooldownFrames); // Starts cooldown between next switch
		}
		else // node was not found
		{
			Trace::log("Tried to navigate to node " + std::string(nodeName) + " in menu " + std::string(menuName) + " but node was not found");
		}
	}



}

void FLMenuManager::GoToNode(std::string_view nodeName)
{

	GoToNode(mCurrentMenuName, nodeName);
}

void FLMenuManager::GoToDefaultNextNode(std::string_view menuName, std::string_view currNodeName)
{
	// Ensures given name of map is valid
	if (mMenus.contains(menuName.data()) == false)
	{
		Trace::log("Tried to access menu named " + std::string(menuName) + " but menu does not exist");
		return;
	}

	MenuLayout::MenuNode* nodeToGoFrom = mMenus.at(menuName.data()).Find(currNodeName);

	if (nodeToGoFrom) // If the node to go next from exists
	{
		if (!nodeToGoFrom->nextLayers.empty()) // If there are next nodes
		{
			GoToNode(menuName, nodeToGoFrom->nextLayers[0]->name);
		}
	}
	else
	{
		Trace::log("GoToDefaultNextNode: node " + std::string(currNodeName) + " does not exist in menu " + std::string(menuName));
	}

}

void FLMenuManager::GoToDefaultNextNode()
{
	GoToDefaultNextNode(mCurrentMenuName, mCurrentNodeName);
}

void FLMenuManager::GoBackFromNode(std::string_view menuName, std::string_view nodeName)
{
	// Ensures given name of map is valid
	if (mMenus.contains(menuName.data()) == true)
	{
		Trace::log("Tried to access menu named " + std::string(menuName) + " but menu does not exist");
	}

	if (mMenuSwitchCooldown == 0)
	{
		MenuLayout& workingMenu = mMenus.at(menuName.data()); // gets menu

		MoveBackNums result = GoBackFromNode_rec(workingMenu.FirstNode(), nodeName); // makes recursive call to go back
		if (result == MoveBackNums::Done) // Success
		{
			mMenuSwitchCooldown += static_cast<int>(MenuNums::SwitchCooldownFrames); // Starts cooldown between next switch
		}
		else if (result == MoveBackNums::Found) // The node to go back from was the beginning of the tree
		{
			GoToNode(menuName, nodeName); 	    // Re-activates current scene

			Trace::log("Tried to go back from node " + std::string(nodeName) + " in menu " + std::string(menuName) + " but it was the beginning of the menu");
		}
		else							  // Node was not found
		{
			
			GoToNode(menuName, nodeName); // Re-activates current scene

			Trace::log("Tried to go back from node " + std::string(nodeName) + " in menu " + std::string(menuName) + " but node was not found");
		}
	}
}

void FLMenuManager::GoBackFromCurrentNode()
{
	GoBackFromNode(mCurrentMenuName, mCurrentNodeName);
}

void FLMenuManager::OpenMenu(std::string_view menuName, bool useFirstNode)
{
	if (mMenus.contains(menuName.data()) == false) // Ensures menu exists
	{
		Trace::log("OpenMenu: tried to switch to menu " + std::string(menuName) + ", but it does not exist");
		return;
	}
	mCurrentMenuName = menuName; // Sets menu name

	if (useFirstNode)
	{
		// Goes to first node
		const MenuLayout::MenuNode* firstNode = mMenus[mCurrentMenuName].FirstNode();
		if (firstNode)
		{
			GoToNode(firstNode->name);
		}
	}
	else
	{
		const MenuLayout::MenuNode* firstNode = mMenus[mCurrentMenuName].FirstNode();
		mCurrentNodeName = firstNode->name;
		GoToDefaultNextNode();
	}

}

void FLMenuManager::CloseCurrentMenu()
{
	// gets current node from current menu
	MenuLayout::MenuNode* currNode = mMenus[mCurrentMenuName].Find(mCurrentNodeName);

	if (mMenuSwitchCooldown == 0) // Doesn't work if called after switching a node
	{
		if (currNode)
		{
			FLSceneManager* scManager = FLEngine::Instance().Get<FLSceneManager>();

			// Deactivates the current node's scenes
			scManager->deactivateScene(currNode->mainLayerName);
			scManager->deactivateScene(currNode->backdropName);
		}
	}
}






// Recursive helpers ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
FLMenuManager::MoveBackNums FLMenuManager::GoToNode_rec(const MenuLayout::MenuNode* currNode, std::string_view nodeName)
{
	FLSceneManager* scManager = FLEngine::Instance().Get<FLSceneManager>();


	// base case
	if (currNode->name == nodeName) // If found the right scene
	{
		scManager->activateScene(currNode->mainLayerName); // Activates the main layer
		scManager->activateScene(currNode->backdropName);  // Activates the backdrop layer

		mCurrentNodeName = currNode->name;				   // Updates current node name

		return MoveBackNums::Found;
	}

	scManager->deactivateScene(currNode->mainLayerName); // Current scene isn't the one we're looking for, main layer should be not active
	scManager->deactivateScene(currNode->backdropName);  // Current scene isn't the one we're looking for, backdrop should be not active


	for (int i = 0; i < currNode->nextLayers.size(); i++)
	{
		MoveBackNums result = GoToNode_rec(currNode->nextLayers[i], nodeName);  // Recursive call for next node
		if (result == MoveBackNums::Found)
		{
			// Turns off rest of menu nodes in current level
			MenuLayout::MenuNode* foundNode = currNode->nextLayers[i]; // Saves found node

			for (int j = i + 1; j < currNode->nextLayers.size(); j++) // For each other node in current level
			{
				if (currNode->nextLayers[j]->mainLayerName != foundNode->mainLayerName)
				{
					scManager->deactivateScene(currNode->nextLayers[j]->mainLayerName); // Deactivates if not in found node
				}
				if (currNode->nextLayers[j]->backdropName != foundNode->backdropName)
				{
					scManager->deactivateScene(currNode->nextLayers[j]->backdropName);  // Deactivates if not in found node
				}
			}
			return MoveBackNums::Done; // Node was found, and other nodes in layer are turned off. Returns early
		}
		else if (result == MoveBackNums::Done)
		{
			return MoveBackNums::Done;
		}
	}

	// Out of children, but desired scene not found
	return MoveBackNums::Continue;
}

FLMenuManager::MoveBackNums FLMenuManager::GoBackFromNode_rec(const MenuLayout::MenuNode* currNode, std::string_view fromNodeName)
{
	FLSceneManager* scManager = FLEngine::Instance().Get<FLSceneManager>();

	// Found Case
	if (currNode->name == fromNodeName)
	{
		
		scManager->deactivateScene(currNode->mainLayerName); // Deactivates the main layer
		scManager->deactivateScene(currNode->backdropName);  // Deactivates the backdrop layer

		return MoveBackNums::Found;
	}

	for (int i = 0; i < currNode->nextLayers.size(); i++)
	{
		MoveBackNums result = GoBackFromNode_rec(currNode->nextLayers[i], fromNodeName);
		if ( result == MoveBackNums::Found)
		{
			// We came from the node after this, so this is the node we want
			scManager->activateScene(currNode->mainLayerName); // Deactivates the main layer
			scManager->activateScene(currNode->backdropName);  // Deactivates the backdrop layer

			mCurrentNodeName = currNode->name;				   // Updates current node name
			return MoveBackNums::Done; // Returns early
		}
		else if (result == MoveBackNums::Done)
		{
			return MoveBackNums::Done;// Returns early
		}
	}


	// Not found in branch case
	return MoveBackNums::Continue;
}
