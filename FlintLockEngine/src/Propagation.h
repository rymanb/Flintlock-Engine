#pragma once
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
#include "Core.h"
#include "Module.h"
#include "NavigationGrid.h"
#include "NodeBase.h"

//******************************************************************************//
// Definitions  														        //
//******************************************************************************//



//******************************************************************************//
// Public constants														        //
//******************************************************************************//

//******************************************************************************//
// Public structures													        //
//******************************************************************************//

class Propagation
{
public:
	Propagation();
	~Propagation();

	NavNode CalculateProbablePosition(NavigationGrid& grid, float decayCoeff, float growthCoeff);

	void ResetInfluenceData(NavigationGrid& grid);

	void UpdateInfluenceData(NavigationGrid& grid, NavNode& pos, int visionRange);

	float PositionDecay(NavigationGrid& grid, NavNode& pos, NavNode& neighbor, float decayCoeff);

	float LinearInterpolation(float oldInfluence, float maxInfluence, float growthCoeff);
private:
	NavigationGrid mInfluenceGrid;

	struct ResetInfluence
	{
		void operator()(std::pair<NavNode, NavNode>& node)
		{
			node.second.mInfluenceValue = 0;
		}
	};


	void CalculateInfluenceData(NavigationGrid& grid, float& highestInfluence, std::mutex& mutex, float decayCoeff, float growthCoeff, NavNode& node);
};

