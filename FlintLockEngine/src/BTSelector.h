#pragma once
//------------------------------------------------------------------------------
//
// File Name:	BTSelector.h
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

class SelectorBranch : public CompositeBranch
{
public:
	SelectorBranch();
	~SelectorBranch();

	virtual void Init() override;
	virtual TreeState Update() override;
	virtual void Exit() override;
	virtual void Read(rapidjson::Value&) override;

	virtual Branch* Clone() override;

	static std::string_view TypeName() { return "SelectorBranch"; }

private:
	std::string_view Name() const override { return TypeName(); }
};

