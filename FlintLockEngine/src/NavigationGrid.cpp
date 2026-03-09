//------------------------------------------------------------------------------
//
// File Name:	navigationgrid.cpp
// Author(s):	Anthon Ried
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

//Line of Sight Algorithm from https://playtechs.blogspot.com/2007/03/raytracing-on-grid.html

//******************************************************************************//
// Includes																        //
//******************************************************************************//
#include "stdafx.h"
#include "NavigationGrid.h"
#include <omp.h>
#include "FLEngine.h"
#include "FLNavigationMesh.h"

//******************************************************************************//
// Public Variables															    //
//******************************************************************************//

//******************************************************************************//
// Function Declarations												        //
//******************************************************************************//

NavigationGrid::NavigationGrid() : mGrid()
{
}

NavigationGrid::~NavigationGrid()
{
}

void NavigationGrid::CreateGrid(std::vector<int>& data, int mapWidth)
{
	//! this reads the data from the tiled
	FLNavigationMesh* navMesh = FLEngine::Instance().Get<FLNavigationMesh>();
	mGrid.clear();
	for (int i = 0; i < data.size(); i++)
	{
		if (data[i] != 0)
		{
			glm::vec2 indices = NodePosition(mapWidth, i);
			NavNode node((int)indices.x, (int)indices.y);
	/*		mGrid.push_back(node);*/
			mGrid.emplace(node, node);

			Tileset* tileset = navMesh->TileSet();
			int value = data[i];
			int property = (value - tileset->GetOffset());
			
			//mGrid.back().isObstacle = tileset->NavMeshProperty(property);
			mGrid.at(node).isObstacle = tileset->NavMeshProperty(property);
			mGrid.at(node).mFloor = tileset->NavMeshFloorProperty(property);
			mGrid.at(node).SetGridPtr(this); 
			if (mGrid.at(node).isObstacle)
			{
				mGrid.at(node).IncreaseFieldCost(255);
			}
		}
	}

	
}



bool NavigationGrid::LazerLineOfSight(const NavNode& start, const NavNode& end)
{
	int dx = abs(end.x - start.x);
	int dy = abs(end.y - start.y);
	int x = start.x;
	int y = start.y;
	int n = 1 + dx + dy;
	int x_inc = (end.x > start.x) ? 1 : -1;
	int y_inc = (end.y > start.y) ? 1 : -1;
	int error = dx - dy;
	dx *= 2;
	dy *= 2;

	for (; n > 0; --n)
	{
		NavNode node(x, y);

		NavNode location;
		if (NodeInGrid(node))
		{
			location = GridLocation(node);

			if (location.isObstacle)
			{
				return false;
			}
		}
		else
		{
			break;
		}
		//visit(x, y);

		if (error > 0)
		{
			x += x_inc;
			error -= dy;
		}
		else if (error == 0)
		{
			x += x_inc;
			error -= dy;
			y += y_inc;
			error += dx;
			n--;
		}
		else
		{
			y += y_inc;
			error += dx;
		}
	}

	return true;
}

bool NavigationGrid::LineOfSight(const NavNode& start, const NavNode& end)
{
	int dx = abs(end.x - start.x);
	int dy = abs(end.y - start.y);
	int x = start.x;
	int y = start.y;
	int n = 1 + dx + dy;
	int x_inc = (end.x > start.x) ? 1 : -1;
	int y_inc = (end.y > start.y) ? 1 : -1;
	int error = dx - dy;
	dx *= 2;
	dy *= 2;

	for (; n > 0; --n)
	{
		NavNode node(x, y);

		NavNode location;
		if (NodeInGrid(node))
		{
			location = GridLocation(node);

			if (location.isObstacle || location.mBossArea)
			{
				return false;
			}
		}
		else
		{
			break;
		}
		//visit(x, y);

		if (error > 0)
		{
			x += x_inc;
			error -= dy;
		}
		else if (error == 0)
		{
			x += x_inc;
			error -= dy;
			y += y_inc;
			error += dx;
			n--;
		}
		else
		{
			y += y_inc;
			error += dx;
		}
	}

	return true;
}



bool NavigationGrid::NodeInGrid(const NavNode& node) const
{
	//auto itr = mGrid.find(node);

	//if (itr != mGrid.end())
	//{
	//	return true;
	//}

	return mGrid.contains(node);
}

int NavigationGrid::Slope(const NavNode& start, const NavNode& end)
{
	if (end.x == start.x && end.y != start.y)
	{
		return 2;
	}
	if (end.y == start.y && end.x != start.x)
	{
		return 1;
	}
	if (end.y == start.y && end.x == start.x)
	{
		return 0;
	}

	return abs((end.y - start.y)/(end.x - start.x));
}

NavNode NavigationGrid::GridLocation(const NavNode& node) const
{
	//auto itr = std::find(mGrid.begin(), mGrid.end(), node);
	//int index = 0;
	//if(std::find(mGrid.begin(), mGrid.end(), node) != mGrid.end())
	//{
	//	return *itr;
	//}

	return mGrid.at(node);

}

NavNode& NavigationGrid::GridLocation(const NavNode& node)
{
	//auto itr = std::find(mGrid.begin(), mGrid.end(), node);
	//int index = 0;
	//if (std::find(mGrid.begin(), mGrid.end(), node) != mGrid.end())
	//{
	//	return *itr;
	//}

	//assert(false);

	//return mGrid[0];

	return mGrid.at(node);
}

void NavigationGrid::ClearVisible()
{
	for (auto& node : mGrid)
	{
		node.second.mInLOS = false;
	}
}

NavNode NavigationGrid::WorldToGrid(glm::vec2 pos, glm::vec2 scale) const
{
	FLNavigationMesh* navMesh = FLEngine::Instance().Get<FLNavigationMesh>();

	float width = float(mTileDimensions.x) * float(mMapDimensions.x);
	float height = float(mTileDimensions.y) * float(mMapDimensions.x);

	glm::vec2 position(pos.x + (width / 2) - (scale.x / 2), -pos.y + (height / 2) - (scale.y / 2));

	float x = position.x / mTileDimensions.x;
	float y = position.y / mTileDimensions.y;

	//vector2D(position.x - (width / 2) + (scale.x / 2), (height / 2) - (position.y + (scale.y / 2)));
	NavNode node((int)x, (int)y);

	return node;
}

glm::vec2 NavigationGrid::GridToWorld(NavNode& node) const
{
	glm::vec2 xy = glm::vec2(node.x, mMapDimensions.x - node.y);
	glm::vec2 pos(0);
	//pos.x = pos.x + (xy.x * 64);
	//pos.y = ((mMapDimensions.y * mTileDimensions.y) - (xy.y * mTileDimensions.y)) - (pos.y * (64 / mTileDimensions.y)) + (mTileDimensions.y / 2);

	//float width = float(64) * float(128);
	//float height = float(64) * float(128);
	//
	//glm::vec2 scale = { 64, 64 };


	//pos.x = pos.x - (width / 2) + (scale.x / 2);
	//pos.y = (height / 2) + (pos.y + (scale.y / 2));

	glm::vec2 scale(mTileDimensions.x, mTileDimensions.y);

	float width = float(mTileDimensions.x) * float(mMapDimensions.x);
	float height = float(mTileDimensions.y) * float(mMapDimensions.x);

	pos.x = (float)node.x * mTileDimensions.x;
	pos.y = (float)node.y * mTileDimensions.y;

	pos.x = pos.x - (width / 2) + (scale.x / 2);
	pos.y *= -1;
	pos.y = (height / 2) + (pos.y + (scale.y / 2)) - 64;


	return pos;
}
double NavigationGrid::Cost(const NavNode& source, const NavNode& dest) const
{
	//auto node = std::find(mGrid.begin(), mGrid.end(), dest);

	//return node != mGrid.end() ? 5 : 1;
	
	if (dest.x == source.x || dest.y == source.y)
	{
		return 1;
	}
	else
	{
		return std::sqrt(2);
	}
}

NodeList NavigationGrid::AdjacentNodes(const NavNode& node) const
{
	NodeList adjacentList;
	NodeList dirs;
	dirs.push_back(NavNode(1, 0));
	dirs.push_back(NavNode(0, 1));
	dirs.push_back(NavNode(-1, 0));
	dirs.push_back(NavNode(0, -1));
	dirs.push_back(NavNode(1, 1));
	dirs.push_back(NavNode(1, -1));
	dirs.push_back(NavNode(-1, -1));
	dirs.push_back(NavNode(-1, 1));

	for (auto dir : dirs)
	{
		NavNode adj(node.x + dir.x, node.y + dir.y);

		if (NodeInGrid(adj))
		{
			adj = GridLocation(adj);
			if (!adj.isObstacle && !adj.mBossArea)
			{
				if (dir.x != 0 && dir.y != 0)
				{
					NavNode newAdj(node.x + dir.x, node.y);
					NavNode newAdj2(node.x, node.y + dir.y);
					if (NodeInGrid(newAdj) && NodeInGrid(newAdj2))
					{
						newAdj = GridLocation(newAdj);
						newAdj2 = GridLocation(newAdj2);

						if (!newAdj.isObstacle && !newAdj.mBossArea && !newAdj2.isObstacle && !newAdj2.mBossArea)
						{
							adjacentList.push_back(adj);
						}
					}
				}
				else
				{
					adjacentList.push_back(adj);
				}
			}
		}
	}
	
	return adjacentList;
}


NodeList NavigationGrid::BossAdjacentNodes(const NavNode& node) const
{
	NodeList adjacentList;
	NodeList dirs;
	dirs.push_back(NavNode(1, 0));
	dirs.push_back(NavNode(0, 1));
	dirs.push_back(NavNode(-1, 0));
	dirs.push_back(NavNode(0, -1));
	dirs.push_back(NavNode(1, 1));
	dirs.push_back(NavNode(1, -1));
	dirs.push_back(NavNode(-1, -1));
	dirs.push_back(NavNode(-1, 1));

	for (auto dir : dirs)
	{
		NavNode adj(node.x + dir.x, node.y + dir.y);

		if (NodeInGrid(adj))
		{
			adj = GridLocation(adj);
			if (!adj.isObstacle)
			{
				if (dir.x != 0 && dir.y != 0)
				{
					NavNode newAdj(node.x + dir.x, node.y);
					NavNode newAdj2(node.x, node.y + dir.y);
					if (NodeInGrid(newAdj) && NodeInGrid(newAdj2))
					{
						newAdj = GridLocation(newAdj);
						newAdj2 = GridLocation(newAdj2);

						if (!newAdj.isObstacle && !newAdj2.isObstacle)
						{
							adjacentList.push_back(adj);
						}
					}
				}
				else
				{
					adjacentList.push_back(adj);
				}
			}
		}
	}

	return adjacentList;
}

NodeList NavigationGrid::AdjacentCardInterNodes(const NavNode& node) const
{
	NodeList adjacentList;
	NodeList dirs;
	//dirs.push_back(NavNode(0, 0));
	dirs.push_back(NavNode(1, 0));
	dirs.push_back(NavNode(0, 1));
	dirs.push_back(NavNode(-1, 0));
	dirs.push_back(NavNode(0, -1));
	dirs.push_back(NavNode(1, 1));
	dirs.push_back(NavNode(1, -1));
	dirs.push_back(NavNode(-1, -1));
	dirs.push_back(NavNode(-1, 1));

	for (auto dir : dirs)
	{
		NavNode adj(node.x + dir.x, node.y + dir.y);

		if (NodeInGrid(adj))
		{
			adj = GridLocation(adj);
			if (!adj.isObstacle && !adj.mTempObstacle)
			{
				adjacentList.push_back(adj);
			}
		}
	}

	return adjacentList;
}

NodeList NavigationGrid::CardinalAdjacentNodes(const NavNode& node) const
{
	NodeList adjacentList;
	NodeList dirs;
	dirs.push_back(NavNode(1, 0));
	dirs.push_back(NavNode(0, 1));
	dirs.push_back(NavNode(-1, 0));
	dirs.push_back(NavNode(0, -1));

	for (auto dir : dirs)
	{
		NavNode adj(node.x + dir.x, node.y + dir.y);

		if (NodeInGrid(adj))
		{
			adj = GridLocation(adj);
			if (!adj.isObstacle && !adj.mTempObstacle)
			{
				adjacentList.push_back(adj);
			}
		}
	}

	return adjacentList;
}




