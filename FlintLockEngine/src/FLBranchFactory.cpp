//------------------------------------------------------------------------------
//
// File Name:	FLBranchFactory.cpp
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
#include "FLBranchFactory.h"
#include "BTSequence.h"
#include "BTSelector.h"
#include "BTComposite.h"
#include "BTDecorator.h"
#include "BTLeaf.h"

//******************************************************************************//
// Public Variables															    //
//******************************************************************************//

//******************************************************************************//
// Function Declarations												        //
//******************************************************************************//

template <typename T>
static T* CreateBranch()
{
	return new T();
}

template <typename T>
static void AddBranch(FactoryTemplate<Branch*>& factory)
{
	factory.AddCreateFunction<Branch*>(T::TypeName(), CreateBranch<T>);
}

Branch* FLBranchFactory::Create(std::string_view component)
{
	return mBranchMap.Create<Branch*>(component);
}

void FLBranchFactory::Init()
{
	AddBranch<SelectorBranch>(mBranchMap);
	AddBranch<SequenceBranch>(mBranchMap);
	AddBranch<Succeeder>(mBranchMap);
}



bool FLBranchFactory::Has(std::string_view component) const
{
	return mBranchMap.Has<Branch*>(component);
}

std::vector<std::string> FLBranchFactory::GetNames() const
{
	return mBranchMap.GetNames();
}
