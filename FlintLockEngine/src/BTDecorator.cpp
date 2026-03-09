//------------------------------------------------------------------------------
//
// File Name:	BTDecorator.cpp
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
#include "BTDecorator.h"
#include "FLEngine.h"
#include "FLBranchFactory.h"


//******************************************************************************//
// Public Variables															    //
//******************************************************************************//

//******************************************************************************//
// Function Declarations												        //
//******************************************************************************//

DecoratorBranch::DecoratorBranch() : Branch()
, mChild(NULL)
{
}

DecoratorBranch::~DecoratorBranch()
{
}

Branch* DecoratorBranch::Clone()
{
	FLBranchFactory* factory = FLEngine::Instance().Get<FLBranchFactory>();

	Branch* curr = (Branch*)this;

	Branch* branch = factory->Create(curr->Name());

	DecoratorBranch* castedBranch = (DecoratorBranch*)branch;

	branch->State() = mState;

	Branch* newChild = mChild->Clone();

	newChild->State() = mChild->State();

	castedBranch->AddChild(newChild);


	return branch;
}

void DecoratorBranch::Exit()
{
	mChild->Exit();

	delete mChild;

	mChild = nullptr;
}

void DecoratorBranch::Read(rapidjson::Value& list)
{
	if (list.IsObject()) {
		std::string type = list["branchType"].GetString();
		rapidjson::Value& component = list[type.c_str()];

		FLBranchFactory* factory = FLEngine::Instance().Get<FLBranchFactory>();

		if (factory->Has(type))
		{
			Branch* branch = factory->Create(type);

			branch->Read(component);

			AddChild(branch);
		}
	}
	
}
