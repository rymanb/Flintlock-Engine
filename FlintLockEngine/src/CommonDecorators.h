#pragma once
//------------------------------------------------------------------------------
//
// File Name:	CommonDecorators.h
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
#include "Core.h"
#include "Module.h"
#include "BTDecorator.h"
#include <rapidjson/document.h>

//******************************************************************************//
// Definitions  														        //
//******************************************************************************//



//******************************************************************************//
// Public constants														        //
//******************************************************************************//

//******************************************************************************//
// Public structures													        //
//******************************************************************************//

class Timer : public DecoratorBranch
{

	void Read(const rapidjson::Value& jsonValue);

private:
	float mTimer;
};


//class CountDown : public DecoratorBranch
//{
//public:
//	CountDown();
//	~CountDown();
//
//private:
//
//};
//
//CountDown::CountDown()
//{
//}
//
//CountDown::~CountDown()
//{
//}