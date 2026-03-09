#pragma once
//------------------------------------------------------------------------------
//
// File Name:	navigationgrid.cpp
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
#include <set>
#include <queue>
#include "NodeBase.h"
#include "FLEngine.h"


//******************************************************************************//
// Definitions  														        //
//******************************************************************************//

using NodeList = std::vector<NavNode>;


//******************************************************************************//
// Public constants														        //
//******************************************************************************//

//******************************************************************************//
// Public structures													        //
//******************************************************************************//

class NavigationGrid
{


public:
	NavigationGrid();
	~NavigationGrid();

	void CreateGrid(std::vector<int>& data, int mapWidth);

	bool LineOfSight(const NavNode& start, const NavNode& end);
	bool LazerLineOfSight(const NavNode& start, const NavNode& end);

	bool NodeInGrid(const NavNode& node) const;

	int Slope(const NavNode& start, const NavNode& end);

	NavNode GridLocation(const NavNode& node) const;

	NavNode& GridLocation(const NavNode& node);

	void SetMapDimensions(int mapWidth, int mapHeight) 
	{ 
		mMapDimensions.x = (float)mapWidth; 
		mMapDimensions.y = (float)mapHeight;
	}

	void SetTileDimensions(int tileWidth, int tileHeight) 
	{ 
		mTileDimensions.x = (float)tileWidth;
		mTileDimensions.y = (float)tileHeight;
	}

	glm::vec2 GetMapDimensions() { return mMapDimensions; }

	glm::vec2 GetTileDimensions() { return mTileDimensions; }


	void ClearVisible();


	glm::vec2 NodePosition(int width, int index)
	{
		glm::vec2 indices(index % width, index / width);

		return indices;
	}

	NavNode WorldToGrid(glm::vec2 pos, glm::vec2 scale) const;

	std::unordered_map<NavNode, NavNode>& Data() { return mGrid; }


	glm::vec2 GridToWorld(NavNode& node) const;

	double Cost(const NavNode& source, const NavNode& dest) const ;

	NodeList AdjacentNodes(const NavNode& node) const ;
	NodeList BossAdjacentNodes(const NavNode& node) const ;
	NodeList AdjacentCardInterNodes(const NavNode& node) const ;
	NodeList CardinalAdjacentNodes(const NavNode& node) const ;

private:
	//NodeList mGrid;
	std::unordered_map<NavNode, NavNode> mGrid;

	glm::vec2 mMapDimensions;
	glm::vec2 mTileDimensions;
};

