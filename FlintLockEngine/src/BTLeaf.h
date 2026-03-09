#pragma once
//------------------------------------------------------------------------------
//
// File Name:	BTLeaf.h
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

typedef class Behaviour* BehaviourPtr;
typedef TreeState (*ActionLeaf)();

//******************************************************************************//
// Public constants														        //
//******************************************************************************//

//******************************************************************************//
// Public structures													        //
//******************************************************************************//
class Leaf : public Branch
{
public:


	Leaf();
	~Leaf();


	void AddBlackboard(IBlackboard* board) override
	{
		SetBlackboard(board);
	}

	static std::string_view TypeName() { return "Leaf"; }

private:
	std::string_view Name() const override { return TypeName(); }
};

