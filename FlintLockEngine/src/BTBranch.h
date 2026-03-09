#pragma once
//------------------------------------------------------------------------------
//
// File Name:	BTBranch.h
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
#include "IBlackboard.h"

//******************************************************************************//
// Definitions  														        //
//******************************************************************************//



//******************************************************************************//
// Public constants														        //
//******************************************************************************//

//******************************************************************************//
// Public structures													        //
//******************************************************************************//

enum class TreeState
{
	READY,
	RUNNING,
	FAILURE,
	SUCCESS,
	BTSTATES
};

struct Branch
{
public:
	Branch();
	~Branch();

	virtual void Read(rapidjson::Value&) {};

	virtual void Init() = 0;
	virtual TreeState Update() = 0;
	virtual void Exit() = 0;

	virtual Branch* Clone();
	
	virtual void Remove(Branch* branch) {};


	TreeState& State() { return mState; }

	virtual std::string_view Name() const = 0;

	virtual void AddBlackboard() {};
	virtual void AddBlackboard(IBlackboard* board) {};

	virtual Branch* GetChild() { return nullptr; };

	virtual void AddChild(Branch* child) {};

	virtual std::vector<Branch*>* GetChildren() { return nullptr; };

	void SetBlackboard(IBlackboard* board) { mBlackboard = board; }

	IBlackboard* BlackBoard() { return mBlackboard; }

protected:
	TreeState mState;
	IBlackboard* mBlackboard;

	friend class ImGuiPannel;
	friend class ComponentViews;

private:
};

