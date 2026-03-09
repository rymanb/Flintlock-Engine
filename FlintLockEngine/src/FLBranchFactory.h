#pragma once
//------------------------------------------------------------------------------
//
// File Name:	FLBranchFactory.h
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
#include "FactoryTemplate.h"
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

class FL_API FLBranchFactory : public Module
{
public:
	void Init() override;

	void Update()
	{}

	void Shutdown()
	{}

	Branch* Create(std::string_view component);

	static std::string_view Name() { return "BranchFactory"; }

	bool Has(std::string_view component) const;

	std::vector<std::string> GetNames() const;

private:
	FactoryTemplate<Branch*> mBranchMap {};
};

