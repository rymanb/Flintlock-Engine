//------------------------------------------------------------------------------
//
// File Name:	BTSelector.cpp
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
#include "BTSelector.h"
#include "FLBranchFactory.h"
#include "FLEngine.h"


//******************************************************************************//
// Public Variables															    //
//******************************************************************************//

//******************************************************************************//
// Function Declarations												        //
//******************************************************************************//
SelectorBranch::SelectorBranch() : CompositeBranch()
{
}

SelectorBranch::~SelectorBranch()
{
}

void SelectorBranch::Init()
{
}

/* If any of the children reports a success, the selector will
 * immediately report a success upwards. If all children fail,
 * it will report a failure instead.*/
TreeState SelectorBranch::Update()
{

	for (auto child: Children())
	{
		switch (child->Update())
		{
		case TreeState::FAILURE:
			continue;
		case TreeState::SUCCESS:
			mState = TreeState::SUCCESS;
			return mState;
		case TreeState::RUNNING:
			mState = TreeState::RUNNING;
			return mState;
		default:
			break;
		}
	}

	mState = TreeState::FAILURE;
	return mState;
}

void SelectorBranch::Exit()
{
	for (auto child : Children())
	{
		child->Exit();

		delete child;

		child = nullptr;
	}
}

void SelectorBranch::Read(rapidjson::Value& list)
{
	if (list.IsArray())
	{
		// read each object
		for (rapidjson::SizeType i = 0; i < list.Size(); i++)
		{
			if (list[i].IsObject()) {
				std::string type = list[i]["branchType"].GetString();
				rapidjson::Value& component = list[i][type.c_str()];

				FLBranchFactory* factory = FLEngine::Instance().Get<FLBranchFactory>();

				if (factory->Has(type))
				{
					Branch* branch = factory->Create(type);

					branch->Read(component);

					AddChild(branch);
				}
			}
		}
	}
}

Branch* SelectorBranch::Clone()
{
	return CompositeBranch::Clone();
}

