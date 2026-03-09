#pragma once
//------------------------------------------------------------------------------
//
// File Name:	ReadHelper.h
// Author(s):	Riley Durbin
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

//******************************************************************************//
// Includes																        //
//******************************************************************************//
#include "stdafx.h"
#include "Core.h"
#include "Module.h"

//******************************************************************************//
// Definitions  														        //
//******************************************************************************//
class FL_API JsonHelper
{
public:
	//! \brief Converts string to a vector of unsigned ints
	//
	static void StringToUIList(std::vector<unsigned int>& list, const std::string& str);

	static void UIListToString(std::string& str, const std::vector<unsigned int>& list);

	static void StringToStringList(std::vector<std::string>& list, const std::string& str);

	static void StringListToString(std::string& str, const std::vector<std::string>& list);

};


//******************************************************************************//
// Public constants														        //
//******************************************************************************//

//******************************************************************************//
// Public structures													        //
//******************************************************************************//