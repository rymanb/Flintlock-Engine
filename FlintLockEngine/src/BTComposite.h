#pragma once
//------------------------------------------------------------------------------
//
// File Name:	BTComposite.h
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
#include "BTBranch.h"

//******************************************************************************//
// Definitions  														        //
//******************************************************************************//



//******************************************************************************//
// Public constants														        //
//******************************************************************************//

//******************************************************************************//
// Public structures													        //
//******************************************************************************//
class CompositeBranch : public Branch
{
public:
	CompositeBranch();
	~CompositeBranch();

	const std::vector<Branch*>& Children() { return mChildren;}

	void AddChild(Branch* child)
	{
		mChildren.emplace_back(child); 
	}

	void Remove(Branch* branch)
	{
		auto it = std::find(mChildren.begin(), mChildren.end(), branch);
		if (it != mChildren.end())
		{
			mChildren.erase(it);
		}
	}

	void AddBlackboard() override
	{
		auto* blackboard = &mBlackboard;

		for (auto child: mChildren)
		{
			if (blackboard)
			{
				child->SetBlackboard(*blackboard);
				child->AddBlackboard();
			}
		}

	}

	void AddBlackboard(IBlackboard* board) override
	{

		for (auto child : mChildren)
		{
			if (board)
			{
				child->SetBlackboard(board);
				child->AddBlackboard();
			}
		}

	}

	virtual std::vector<Branch*>* GetChildren() override { return &mChildren; }

	virtual Branch* Clone() override;

	static std::string_view TypeName() { return "CompositeBranch"; }

private:
	std::vector<Branch*> mChildren;
	std::string_view Name() const override { return TypeName(); }
};

