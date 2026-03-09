//------------------------------------------------------------------------------
//
// File Name:	EBO.cpp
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
#include "EBO.h"

//******************************************************************************//
// Public Variables															    //
//******************************************************************************//

//******************************************************************************//
// Function Declarations												        //
//******************************************************************************//

EBO::EBO(EBO&& rhs) noexcept :
	mID(rhs.mID),
	mCount(rhs.mCount),
	mType(rhs.mType)
{
	rhs.mID = 0;
}

EBO& EBO::operator=(EBO&& rhs) noexcept
{
	mID = rhs.mID;
	rhs.mID = 0;
	mCount = rhs.mCount;
	mType = rhs.mType;
	return *this;
}