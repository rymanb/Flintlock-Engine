#pragma once
//------------------------------------------------------------------------------
//
// File Name:	BTSequence.h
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
#include "BTComposite.h"

//******************************************************************************//
// Definitions  														        //
//******************************************************************************//



//******************************************************************************//
// Public constants														        //
//******************************************************************************//

//******************************************************************************//
// Public structures													        //
//******************************************************************************//
class SequenceBranch : public CompositeBranch
{
public:
	SequenceBranch();
	~SequenceBranch();

	virtual void Init() override;
	virtual TreeState Update() override;
	virtual void Exit() override;

	virtual void Read(rapidjson::Value&) override;

	static std::string_view TypeName() { return "SequenceBranch"; }

	virtual Branch* Clone() override;

private:
	int currentChild = 0;
	bool mChildRunning = false;
	std::string_view Name() const override { return TypeName(); }
};

