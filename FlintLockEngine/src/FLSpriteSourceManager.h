//------------------------------------------------------------------------------
//
// File Name:	FLSpriteSourceManager.h
// Author(s):	Cyrus Bozorgzad 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#pragma once
#include "stdafx.h"
#include "Core.h"
#include "Module.h"
#include "Texture.h"
#include "SpriteSource.h"
#include "FLSpriteSourceManager.h"
/*
Code adapted from https://learnopengl.com
Made by Joey de Vries https://twitter.com/JoeyDeVriez\
LearnOpenGl licesnse: https://creativecommons.org/licenses/by/4.0/legalcode
*/


// Graphics Class
class FL_API FLSpriteSourceManager : public Module
{
public:
	void Init() {}
	void Update();
	void Shutdown();

	SpriteSource* GetSpriteSource(std::string filename, int numCols, int numRows);

	static std::string_view Name() { return "FLSpriteSourceManager"; }
private:
	std::vector<SpriteSource*> spriteSources;
};