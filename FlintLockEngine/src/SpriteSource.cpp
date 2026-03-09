//------------------------------------------------------------------------------
//
// File Name:	SpriteSource.cpp
// Author(s):	Cyrus Bozorgzad 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#include "stdafx.h"
#include "FLEngine.h"
#include "Component.h"
#include "SpriteSource.h"
#include <vector>
#include <algorithm>




SpriteSource::SpriteSource(int numCols, int numRows, Texture* texture)
: mFilename("~default~"),
mName("default"),
 mRows(numRows)
, mCols(numCols)
, mTexture(texture)
{
}

SpriteSource::~SpriteSource()
{
	delete mTexture;
}

void SpriteSource::Read(rapidjson::Value& stream)
{
}

void SpriteSource::GetUV(int frameIndex, float* u, float* v) const
{
		float uSize = 1.0f / mCols;
		float vSize = 1.0f / mRows;

		*u = uSize * (frameIndex % mCols);
		*v = (vSize * (frameIndex / mCols)) + 1;
}

Texture* SpriteSource::GetTexture() const
{
	if (mTexture == nullptr)
		return nullptr;
	return mTexture;
}

unsigned int SpriteSource::FrameCount()
{
	unsigned int count = mCols * mRows;

	return count;
}

int SpriteSource::GetRows() const
{
	return mRows;
}

int SpriteSource::GetCols() const
{
	return mCols;
}
