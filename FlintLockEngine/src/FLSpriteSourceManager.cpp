//------------------------------------------------------------------------------
//
// File Name:	FLSpriteSourceManager.cpp
// Author(s):	Cyrus Bozorgzad 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#pragma once
#include "stdafx.h"
#include "FLSpriteSourceManager.h"
#include "SpriteSource.h"
#include "Texture.h"

void FLSpriteSourceManager::Shutdown()
{
	for (int i = 0; i < spriteSources.size(); i++)
	{
		delete spriteSources[i];
	}
}

void FLSpriteSourceManager::Update()
{
	for (int i = 0; i < spriteSources.size(); i++)
	{
		spriteSources[i]->GetTexture()->Validate();
	}
}

SpriteSource* FLSpriteSourceManager::GetSpriteSource(std::string filename, int numCols, int numRows)
{
	for (int i = 0; i < spriteSources.size(); i++)
	{
		SpriteSource* src = spriteSources[i];
		if (src->mFilename == filename && src->mCols == numCols && src->mRows == numRows)
		{
			return src;
		}
	}
	
	std::string filepath = std::string("Data/Textures/") + filename + std::string(".png");
	Texture* texture = new Texture(filepath);
	SpriteSource* newSrc = new SpriteSource(numCols, numRows, texture);
	newSrc->mFilename = filename;
	spriteSources.push_back(newSrc);
	return newSrc;
}
