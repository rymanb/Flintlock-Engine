//------------------------------------------------------------------------------
//
// File Name:	BTComposite.cpp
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
#include "BTComposite.h"
#include "FLBranchFactory.h"
#include "FLEngine.h"


//******************************************************************************//
// Public Variables															    //
//******************************************************************************//

//******************************************************************************//
// Function Declarations												        //
//******************************************************************************//
CompositeBranch::CompositeBranch() : Branch()
{
}

CompositeBranch::~CompositeBranch()
{
}

Branch* CompositeBranch::Clone()
{
	FLBranchFactory* factory = FLEngine::Instance().Get<FLBranchFactory>();

	Branch* curr = (Branch*)this;

	Branch* branch = factory->Create(curr->Name());

	CompositeBranch* castedBranch = (CompositeBranch*)branch;

	branch->State() = mState;

	for (auto child : Children())
	{
		Branch* newChild = child->Clone();

		newChild->State() = child->State();

		castedBranch->AddChild(newChild);
	}

	return branch;
}
