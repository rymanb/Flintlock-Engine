#pragma once
//------------------------------------------------------------------------------
//
// File Name:	flowfield.cpp
// Author(s):	Anthon Ried
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
//------------------------------------------------------------------------------

//******************************************************************************//
// Includes																        //
//******************************************************************************//
#include "stdafx.h"
#include "Core.h"
#include "Module.h"
#include "NavigationGrid.h"
#include "ThreadPool.h"
#include <future>
#include "ThreadPool.h"
//******************************************************************************//
// Definitions  														        //
//******************************************************************************//



//******************************************************************************//
// Public constants														        //
//******************************************************************************//

//******************************************************************************//
// Public structures													        //
//******************************************************************************//
class FlowField
{
public:
	FlowField();
	~FlowField();

	void CreateIntegrationField(NavNode& dest, NavigationGrid& grid);

	void CreateFlowField(NavigationGrid& grid);

	void ResetBestCost(NavigationGrid& grid);
	
	void CalculateHeatMap();

	std::deque<NavNode>& SearchList() { return mSearchList; }

private:
	NavNode mDestination;

	struct ResetCost
	{
		void operator()(std::pair<NavNode, NavNode> node)
		{
			node.second.mBestFieldCost = USHRT_MAX;
		}
	};

	ThreadPool mThread;

	std::deque<NavNode> mSearchList;

	bool CheckIfContains(std::deque<NavNode>& list, NavNode& node);
};

