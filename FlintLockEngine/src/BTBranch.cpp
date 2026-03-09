//------------------------------------------------------------------------------
//
// File Name:	BTBranch.cpp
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
#include "BTBranch.h"
#include "FLBranchFactory.h"
#include "FLEngine.h"


//******************************************************************************//
// Public Variables															    //
//******************************************************************************//

//******************************************************************************//
// Function Declarations												        //
//******************************************************************************//

Branch::Branch()
{
}

Branch::~Branch()
{
}

Branch* Branch::Clone()
{
	FLBranchFactory* factory = FLEngine::Instance().Get<FLBranchFactory>();

	Branch* branch = factory->Create(Name());

	return branch;
}
