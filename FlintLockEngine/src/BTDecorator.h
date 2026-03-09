#pragma once
//------------------------------------------------------------------------------
//
// File Name:	BTDecorator.h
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


class DecoratorBranch : public Branch
{
public:
	DecoratorBranch();
	~DecoratorBranch();

	Branch* Child() { return mChild; }

	void AddChild(Branch* child) 
	{
		mChild = child; 
	}

	void Remove(Branch* branch)
	{
		if (mChild == branch)
		{
			mChild = nullptr;
		}
	}

	void AddBlackboard() override
	{
		auto* blackboard = &mBlackboard;

		if (blackboard)
		{
			if (mChild)
			{
				mChild->SetBlackboard(*blackboard);
				mChild->AddBlackboard();
			}
		}
	}

	void AddBlackboard(IBlackboard* board) override
	{

		if (board)
		{
			if (mChild)
			{
				mChild->SetBlackboard(board);
				mChild->AddBlackboard();
			}
		}
	}

	virtual Branch* GetChild() override { return mChild; };


	virtual Branch* Clone() override;

	virtual void Exit() override;

	virtual void Read(rapidjson::Value&) override;

	static std::string_view TypeName() { return "DecoratorBranch"; }

private:
	Branch* mChild;
};

//class RepeatUntilFail : public DecoratorBranch
//{
//public:
//	RepeatUntilFail() : DecoratorBranch()
//	{
//	}
//	~RepeatUntilFail()
//	{
//	}
//
//private:
//
//};
//

class Succeeder : public DecoratorBranch
{
public:
	Succeeder() : DecoratorBranch()
	{}
	~Succeeder()
	{}

	virtual void Read(rapidjson::Value& list) override
	{
		DecoratorBranch::Read(list);
	}

	virtual void Init() override
	{
	}
	virtual TreeState Update() override
	{
		TreeState childstate = Child()->Update();

		if (childstate == TreeState::FAILURE)
		{
			return TreeState::FAILURE;
		}

		return TreeState::SUCCESS;
	}

	virtual void Exit() override
	{
		DecoratorBranch::Exit();
	}

	static std::string_view TypeName() { return "Succeeder"; }
private:
	std::string_view Name() const override { return TypeName(); }

};



