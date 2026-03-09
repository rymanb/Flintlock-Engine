//------------------------------------------------------------------------------
//
// File Name:	BTSequence.cpp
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
#include "BTSequence.h"
#include "FLEngine.h"
#include "FLBranchFactory.h"

//******************************************************************************//
// Public Variables															    //
//******************************************************************************//

//******************************************************************************//
// Function Declarations												        //
//******************************************************************************//
SequenceBranch::SequenceBranch() : CompositeBranch()
{
}

SequenceBranch::~SequenceBranch()
{
}

void SequenceBranch::Init()
{
}

TreeState SequenceBranch::Update()
{
	//auto& child = Children()[currentChild];

	//switch (child->Update())
	//{
	//case TreeState::FAILURE:
	//	mState = TreeState::FAILURE;
	//	currentChild = 0;
	//	return mState;

	//case TreeState::SUCCESS:
	//	++currentChild;

	//	if (currentChild == Children().size())
	//	{
	//		mState = TreeState::SUCCESS;
	//		return mState;
	//	}
	//	else
	//	{
	//		mState = TreeState::RUNNING;
	//		return mState;
	//	}

	//case TreeState::RUNNING:
	//	mState = TreeState::RUNNING;
	//	return mState;
	//}

	for (auto child : Children())
	{
		if (mChildRunning)
		{
			if (child->State() != TreeState::RUNNING && child->State() != TreeState::READY)
			{
				continue;
			}
		}

		switch (child->Update())
		{
		case TreeState::FAILURE:
			mState = TreeState::FAILURE;
			mChildRunning = false;
			return mState;
		case TreeState::SUCCESS:
			mChildRunning = false;
			continue;
			return mState;
		case TreeState::RUNNING:
			mChildRunning = true;
			continue;
		default:
			mState = TreeState::SUCCESS;
			return mState;
		}
	}

	mState = mChildRunning ? TreeState::RUNNING : TreeState::SUCCESS;

	return mState;
}

void SequenceBranch::Exit()
{
	for (auto child : Children())
	{
		child->Exit();

		delete child;

		child = nullptr;

	}
 }

void SequenceBranch::Read(rapidjson::Value& list)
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

Branch* SequenceBranch::Clone()
{
	return CompositeBranch::Clone();
}
