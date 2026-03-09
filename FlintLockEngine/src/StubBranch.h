#pragma once
//------------------------------------------------------------------------------
//
// File Name:	filename.h
// Author(s):	First Name 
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

class BranchStub : public Branch
{
public:
	BranchStub():Branch()
	{}
	~BranchStub()
	{}


	void Init() override
	{
	}

	virtual void Read(rapidjson::Value&) override;

	TreeState Update() override;


	void Exit() override
	{
	}

	static std::string_view TypeName() { return "BranchStub"; }

private:
	std::string_view Name() const override { return TypeName(); }

};