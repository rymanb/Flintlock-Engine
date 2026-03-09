//------------------------------------------------------------------------------
//
// File Name:	SpriteSource.h
// Author(s):	Cyrus Bozorgzad 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------s
#pragma once


#include "stdafx.h"
#include "Component.h"
#include "Texture.h"
#include "Core.h"

class FL_API SpriteSource 
{
public:
	SpriteSource() = default;
	SpriteSource (int numCols, int numRows, Texture* texture);
	~SpriteSource();

	void Read(rapidjson::Value& stream);
	void GetUV(int frameIndex, float* u, float* v) const;


	Texture* GetTexture() const;

	int GetRows() const;
	int GetCols() const;



	unsigned int FrameCount();

private:

	char mName[32];
	std::string mFilename = "";
	int mRows = 1;
	int mCols = 1;

	Texture* mTexture = nullptr;

	friend class FLSpriteSourceManager;
};

