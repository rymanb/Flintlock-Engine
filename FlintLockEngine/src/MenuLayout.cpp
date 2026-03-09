//------------------------------------------------------------------------------
//
// File Name:	MenuLayout.cpp
// Author(s):	Riley Durbin
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "MenuLayout.h"
#include "FLEngine.h"

// Refactoring:
/*

*/

MenuLayout::MenuLayout()
{
	
}

MenuLayout::~MenuLayout()
{
	//if (firstLayer)
	//{
	//	delete_rec(firstLayer); // Recursive call to delete each next node

	//	delete firstLayer; // Deletes final node
	//}

	//firstLayer = NULL;
}

void MenuLayout::Delete()
{
	if (firstLayer)
	{
		delete_rec(firstLayer); // Recursive call to delete each next node

		delete firstLayer; // Deletes final node
	}

	firstLayer = NULL;
}

void FL_API MenuLayout::Read(std::string name)
{

	// Create path to file
	std::string fileP;
	Stream file;

	fileP = std::string("./Data/Menus/") + name + std::string(".json");

	// Open file

	file.Open(fileP);

	// Open it as a Json document
	rapidjson::Document doc;
	rapidjson::IStreamWrapper is(*file.File());

	// Parse it into Document
	doc.ParseStream(is);

	// Make sure file is open
	if (file.File()->is_open())
	{
		// And no parse errors
		if (!doc.HasParseError())
		{
			firstLayer = read_rec(doc); // Creates the menu tree

			file.Close();
		}
		else
		{
			//scene json parse error
			file.Close();
			assert(false);
		}
		file.Close();
	}
}

MenuLayout::MenuNode* MenuLayout::read_rec(rapidjson::Value& node)
{
	if (node.HasMember("NodeName"))
	{
		// Sets name of current node
		MenuNode* newNode = new MenuNode();
		newNode->name = node["NodeName"].GetString();

		
		// Optional, but likely needed, Main Layer name
		if (node.HasMember("MainLayerName"))
		{
			newNode->mainLayerName = node["MainLayerName"].GetString();
		}

		// Optional backdrop layer
		if (node.HasMember("BackdropName"))
		{
			newNode->backdropName = node["BackdropName"].GetString();
		}

		// If any next nodes
		if (node.HasMember("NextNodes"))
		{
			if (node["NextNodes"].IsArray()) // Ensures that it is an array
			{
				for (rapidjson::SizeType i = 0; i < node["NextNodes"].Size(); i++)
				{
					// Recursive call for each next node, then pushed back the node on return
					newNode->nextLayers.push_back(read_rec(node["NextNodes"][i])); 
				}
			}
		}

		return newNode; // Next nodes are done reading
	}

	Trace::log("Menu layout being read, but node does not have a name");
	return NULL; // Node name was not found, returns NULL
}

void MenuLayout::delete_rec(MenuNode* node)
{
	for (int i = 0; i < node->nextLayers.size(); i++)
	{
		delete_rec(node->nextLayers[i]);
		delete node->nextLayers[i];
	}
}

MenuLayout::MenuNode* MenuLayout::find_rec(MenuNode* currNode, std::string_view name)
{
	if (currNode->name == name) // If found
	{
		return currNode;        // Returns node
	}

	for (int i = 0; i < currNode->nextLayers.size(); i++) // Goes through children
	{
		MenuNode* result = find_rec(currNode->nextLayers[i], name);
		if (result)		   // If node found
		{
			return result; // returns node right away
		}
	}

	return NULL; // Node is not here, or in children, returns NULL
}

void MenuLayout::Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer)
{

}

// Searches for a node with name in the menu
// Returns the first matching node if found
// Returns NULL if not
MenuLayout::MenuNode* MenuLayout::Find(std::string_view name)
{
	return find_rec(firstLayer, name);
}
