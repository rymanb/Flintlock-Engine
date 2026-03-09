//------------------------------------------------------------------------------
//
// File Name:	VBO.cpp
// Author(s):	Cyrus Bozorgzad 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
/*
Code adapted from https://learnopengl.com
Made by Joey de Vries https://twitter.com/JoeyDeVriez\
LearnOpenGl license: https://creativecommons.org/licenses/by/4.0/legalcode
*/
//******************************************************************************//
// Includes																        //
//******************************************************************************//
#include "stdafx.h"
#include "VBO.h"

//******************************************************************************//
// Public Variables															    //
//******************************************************************************//

//******************************************************************************//
// Function Declarations												        //
//******************************************************************************//

//
VBO::VBO(VBO&& other) noexcept :
	mID(other.mID),
	mCount(other.mCount),
	mLayouts(std::move(other.mLayouts)),
	mInstances(other.mInstances)
{
	other.mID = 0;
}

VBO& VBO::operator=(VBO&& rhs) noexcept
{
	mID = rhs.mID;
	rhs.mID = 0;
	mCount = rhs.mCount;
	mLayouts = std::move(rhs.mLayouts);
	return *this;
}



unsigned int VBO::Stride() const
{
	unsigned int counter = 0;
	for (const Layout& layout : mLayouts)
	{
		counter += layout.size;
	}
	return counter;
}
