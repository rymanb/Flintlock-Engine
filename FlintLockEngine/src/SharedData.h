#pragma once
//------------------------------------------------------------------------------
//
// File Name:	SharedData.h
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
#include "Vector.h"
//******************************************************************************//
// Definitions  														        //
//******************************************************************************//



//******************************************************************************//
// Public constants														        //
//******************************************************************************//

//******************************************************************************//
// Public structures													        //
//******************************************************************************//

struct EnemyInformation
{
	bool mPlayerSpotted;
	vector2D mLastKnownPosition;
};

class SharedData
{
public:
	~SharedData();

	static SharedData& Instance()
	{
		static SharedData instance;
		return instance;
	}

	static EnemyInformation& EnemyCommunication() { return mEnemyComs; }

private:

	static EnemyInformation mEnemyComs;

	SharedData() = default; //! Time Instance
};

