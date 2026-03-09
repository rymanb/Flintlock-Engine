#pragma once
//------------------------------------------------------------------------------
//
// File Name:	MenuLayout.h
// Author(s):	Riley Durbin
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#include "stdafx.h"
#include "Core.h"
#include "Module.h"
#include <map>


class FL_API MenuLayout
{
public:
	struct MenuNode {
		MenuNode(){};
		std::string name;
		std::string mainLayerName;
		std::string backdropName;
		std::vector<MenuNode*> nextLayers;
	};

	MenuLayout();

	~MenuLayout();

	void Delete();

	// Reads in a menu based on the path, from the menus folder
	// Note: The first menu node in a given layer (as written in the file) is considered the default node, if default next is used
	void Read(std::string path);

	void Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer);

	MenuNode* Find(std::string_view name);

	const MenuNode* FirstNode() { return firstLayer;  }


private:
	// helper functions
	MenuNode* read_rec(rapidjson::Value& node);

	void delete_rec(MenuNode* node);

	MenuNode* find_rec(MenuNode* currNode, std::string_view name);

	MenuNode* firstLayer;

	//MenuNode* currLayer;
};

