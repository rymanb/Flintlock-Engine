//------------------------------------------------------------------------------
//
// File Name:	propagation.cpp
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
#include "Propagation.h"
#include "FLNavigationMesh.h"


//******************************************************************************//
// Public Variables															    //
//******************************************************************************//

//******************************************************************************//
// Function Declarations												        //
//******************************************************************************//

Propagation::Propagation()
{
}

Propagation::~Propagation()
{
}

NavNode Propagation::CalculateProbablePosition(NavigationGrid& grid, float decayCoeff, float growthCoeff)
{
	/*
		For every cell in the given layer:

			1) Get the value of each neighbor and apply decay factor
			2) Keep the highest value from step 1
			3) Linearly interpolate from the cell's current value to the value from step 2
			   with the growing factor as a coefficient.  Make use of the lerp helper function.
			4) Store the value from step 3 in a temporary layer.
			   A float[40][40] will suffice, no need to dynamically allocate or make a new MapLayer.

		After every cell has been processed into the temporary layer, write the temporary layer into
		the given layer;
	*/

	mInfluenceGrid.Data().clear();
	float highestInfluence = 0;

	FLNavigationMesh* navMesh = FLEngine::Instance().Get<FLNavigationMesh>();

	vector2D target((float)navMesh->mTargetNode.x, (float)navMesh->mTargetNode.y);

	// For each tile on the map
	for (auto node : grid.Data())
	{
		

		vector2D curr((float)node.second.x, (float)node.second.y);
		vector2D dist = curr - target;

		int len = (int)dist.Length();

		if (len < navMesh->mSearchRange)
		{

			if (!node.second.isObstacle)
			{
				NavNode tempNode;
				tempNode = node.second;

				auto neighbors = grid.AdjacentNodes(node.second);

				float maxInfluence = 0;
				for (auto neighbor : neighbors)
				{
					// Get the influence value of each neighbor after decay
					float newInfluence = PositionDecay(grid, node.second, neighbor, decayCoeff);

					if (maxInfluence < newInfluence)
					{
						//Keep the maximum decayed influence value of all neighbors
						maxInfluence = newInfluence;
					}
				}

				// Apply linear interpolation to the influence value of the tile, and the maximum decayed
				// influence value from all neighbors, with growing factor as coefficient
				float tempInfluence = LinearInterpolation(node.second.mInfluenceValue, maxInfluence, growthCoeff);


				tempNode.mInfluenceValue = tempInfluence;


				if (highestInfluence < tempInfluence)
				{
					highestInfluence = tempInfluence;
				}


				//Store the result to the temp layer
				mInfluenceGrid.Data().emplace(tempNode, tempNode);
			}

		}
	}

	//NavNode startPos(navMesh->mTargetNode.x - navMesh->mSearchRange, navMesh->mTargetNode.y - navMesh->mSearchRange);

	//for (int i = 0; i < navMesh->mSearchRange * 2; i++)
	//{
	//	for (int j = 0; j < navMesh->mSearchRange * 2; j++)
	//	{
	//		NavNode node(startPos.x + i, startPos.y + j);
	//		if (grid.NodeInGrid(node))
	//		{
	//			node = grid.GridLocation(node);
	//			if (!node.isObstacle)
	//			{
	//				NavNode tempNode;
	//				tempNode = node;

	//				auto neighbors = grid.AdjacentNodes(node);

	//				float maxInfluence = 0;
	//				for (auto neighbor : neighbors)
	//				{
	//					// Get the influence value of each neighbor after decay
	//					float newInfluence = PositionDecay(grid, node, neighbor, decayCoeff);

	//					if (maxInfluence < newInfluence)
	//					{
	//						//Keep the maximum decayed influence value of all neighbors
	//						maxInfluence = newInfluence;
	//					}
	//				}

	//				// Apply linear interpolation to the influence value of the tile, and the maximum decayed
	//				// influence value from all neighbors, with growing factor as coefficient
	//				float tempInfluence = LinearInterpolation(node.mInfluenceValue, maxInfluence, growthCoeff);


	//				tempNode.mInfluenceValue = tempInfluence;


	//				if (highestInfluence < tempInfluence)
	//				{
	//					highestInfluence = tempInfluence;
	//				}


	//				//Store the result to the temp layer
	//				mInfluenceGrid.Data().push_back(tempNode);
	//			}
	//		}
	//	}
	//}


	NavNode dest;


	//Store influence value from temp layer
	//for (int i = 0; i < mInfluenceGrid.Data().size(); i++)
	//{

	//	auto tempNode = mInfluenceGrid.Data()[i];

	//	auto& node = *std::find(grid.Data().begin(), grid.Data().end(), tempNode);


	//	node.mInfluenceValue = tempNode.mInfluenceValue / highestInfluence;


	//	if (dest.mInfluenceValue < node.mInfluenceValue)
	//	{
	//		dest = node;
	//	}

	//}

	for (auto& tempNode : mInfluenceGrid.Data())
	{
		auto& node = grid.Data().at(tempNode.second);


		node.mInfluenceValue = tempNode.second.mInfluenceValue / highestInfluence;


		if (dest.mInfluenceValue < node.mInfluenceValue)
		{
			dest = node;
		}
	}

	return dest;

}

void Propagation::ResetInfluenceData(NavigationGrid& grid)
{
	for (auto& node : grid.Data())
	{
		if (node.second.mInfluenceValue != 0)
		{
			node.second.mInfluenceValue = 0;
		}
	}

	//std::for_each(grid.Data().begin(), grid.Data().end(), ResetInfluence());
}

void Propagation::UpdateInfluenceData(NavigationGrid& grid, NavNode& pos, int visionRange)
{
	NavNode startPos(pos.x - visionRange, pos.y - visionRange);

	for (int i = 0; i < visionRange * 2; i++)
	{
		for (int j = 0; j < visionRange * 2; j++)
		{
			NavNode dest(startPos.x + i, startPos.y + j);
			if (grid.NodeInGrid(dest))
			{
				if (grid.LineOfSight(pos, dest))
				{
					NavNode& nodeP = grid.GridLocation(dest);
					nodeP.mInfluenceValue = 0;
				}
			}
		}
	}
	pos.mInfluenceValue = 0;
}

float Propagation::PositionDecay(NavigationGrid& grid, NavNode& pos, NavNode& neighbor, float decayCoeff)
{
	float newInfluence = neighbor.mInfluenceValue * std::expf(-1 * grid.Cost(pos, neighbor) * decayCoeff);

	return newInfluence;
}

float Propagation::LinearInterpolation(float oldInfluence, float maxInfluence, float growthCoeff)
{
	float newInfluence = (1.0f - growthCoeff) * oldInfluence + growthCoeff * maxInfluence;

	return newInfluence;
}

