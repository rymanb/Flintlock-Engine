//------------------------------------------------------------------------------
//
// File Name:	FrameIndex.cpp
// Author(s):	Anthon Reid 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
//******************************************************************************//
// Includes																        //
//******************************************************************************//
#include "stdafx.h"
#include "FrameIndex.h"
#include <MagicEnum/magic_enum.hpp>

//******************************************************************************//
// Public Variables															    //
//******************************************************************************//



//******************************************************************************//
// Function Declarations												        //
//******************************************************************************//

FrameIndex::FrameIndex()
{
}

FrameIndex::~FrameIndex()
{
}


int FrameIndex::Get(float degrees, int numDirection)
{
	int frameIndex = 0;
	if (degrees > 0)
	{
		degrees = abs(degrees - 180);

		degrees += (180.0f / 16.0f);
		frameIndex = (int)(degrees / (180.0f / 8.0f));
	}
	else
	{
		degrees = abs(degrees);
		degrees += (180.0f / 16.0f);
		frameIndex = (int)(degrees / (180.0f / 8));
		frameIndex += 8;
	}

	return frameIndex;
}
