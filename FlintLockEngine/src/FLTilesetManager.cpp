//------------------------------------------------------------------------------
//
// File Name:	FLTilesetManager.cpp
// Author(s):	Cyrus Bozorgzad 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#pragma once
#include "stdafx.h"
#include "FLTilesetManager.h"
#include "Stream.h"
#include <unordered_map>

Tileset* FLTilesetManager::GetTileset(std::string name)
{
	for (std::pair<const std::string, Tileset>& tileset : tilesets)
	{
		if (tileset.first == name)
		{
			return &tileset.second;
		}
	}

	//if (tilesets.contains(name))
	//{
	//	return &tilesets[name];
	//}

	tilesets.emplace(name, Tileset(0));

	std::string filePath = std::string("./Data/Tilesets/") + name + std::string(".tsj");

	// Open file
	Stream file;
	file.Open(filePath);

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
			tilesets.at(name).Read(doc);
		}
		else
		{
			//scene json parse error
			file.Close();
			assert(false);
		}
		file.Close();
	}
	else
	{
		//was not able to open file
		assert(false);
	}

	return &tilesets.at(name);
}