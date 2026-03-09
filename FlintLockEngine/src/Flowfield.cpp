//------------------------------------------------------------------------------
//
// File Name:	flowfield.cpp
// Author(s):	Anthon Ried
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

//******************************************************************************//
// Includes																        //
//******************************************************************************//
#include "stdafx.h"
#include "Flowfield.h"

//******************************************************************************//
// Public Variables															    //
//******************************************************************************//

//******************************************************************************//
// Function Declarations												        //
//******************************************************************************//

FlowField::FlowField()
{
}

FlowField::~FlowField()
{
}

void FlowField::CreateIntegrationField(NavNode& dest, NavigationGrid& grid)
{
	if (grid.NodeInGrid(dest))
	{
		if (dest != mDestination)
		{
			
			ResetBestCost(grid);

			mDestination = dest;
			NavNode& curr = grid.GridLocation(mDestination);
			curr.mFieldCost = 0;
			curr.mBestFieldCost = 0;
			mDestination.mFieldCost = 0;
			mDestination.mBestFieldCost = 0;

			
			std::deque<NavNode> SearchList;
			SearchList.push_back(curr);

			//this is depthn first seacrhc
			//switch to breath first search
			while (SearchList.size())
			{

				const NavNode node = SearchList.front();
				SearchList.pop_front();

				NodeList adjacentNodes = grid.CardinalAdjacentNodes(node);

				for (auto& neighbor : adjacentNodes)
				{
					int bestcost = (neighbor.mFieldCost + node.mBestFieldCost);
					if (bestcost < neighbor.mBestFieldCost)
					{
						NavNode& n = grid.GridLocation(neighbor);
						n.mBestFieldCost = bestcost;

						if (!CheckIfContains(SearchList, n))
						{
							SearchList.push_back(n);
						}
					}
				}
			}

			CreateFlowField(grid);
		}
	}
}

void FlowField::CreateFlowField(NavigationGrid& grid)
{
	for (auto& node : grid.Data())
	{
		NodeList neighbors = grid.AdjacentCardInterNodes(node.second);

		int bestCost = node.second.mBestFieldCost;

		for (auto& neighbor : neighbors)
		{
			if (neighbor.mBestFieldCost < bestCost)
			{
				bestCost = neighbor.mBestFieldCost;

				NavNode dir = neighbor - node.second;

				node.second.mDirection.Set(dir.x, -dir.y);
			}
		}
	}
}

void FlowField::ResetBestCost(NavigationGrid& grid)
{
	for (auto& node : grid.Data())
	{
		if (!node.second.isObstacle && !node.second.mTempObstacle)
		{
			node.second.mBestFieldCost = USHRT_MAX;

			node.second.mFieldCost = 1;

			node.second.mDirection.Set(0, 0);
		}
	}
}

bool FlowField::CheckIfContains(std::deque<NavNode>& list, NavNode& node)
{
	auto itr = std::find(list.begin(), list.end(), node);

	if (itr != list.end())
	{
		return true;
	}

	return false;
}
