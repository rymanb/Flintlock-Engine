//------------------------------------------------------------------------------
//
// File Name:	FLTilesetManager.cpp
// Author(s):	Cyrus Bozorgzad 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#include "stdafx.h"
#include "Core.h"
#include "Module.h"
#include "Tileset.h"

// Stub Class
class FL_API FLTilesetManager : public Module
{
public:
	void Init() {}
	void Update() {}
	void Shutdown() {}

	Tileset* GetTileset(std::string name);

	static std::string_view Name() { return "FLTilesetManager"; }
private:
	std::unordered_map <std::string, Tileset> tilesets;
};