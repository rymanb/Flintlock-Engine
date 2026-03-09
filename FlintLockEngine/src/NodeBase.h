#pragma once
//------------------------------------------------------------------------------
//
// File Name:	nodebase.cpp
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
#include "Vector.h"	

//******************************************************************************//
// Definitions  														        //
//******************************************************************************//
typedef class NavigationGrid Navigationgrid, * NavigationGridPtr;


//******************************************************************************//
// Public constants														        //
//******************************************************************************//

//******************************************************************************//
// Public structures													        //
//******************************************************************************//


struct NodeBase
{
	double F, G, H;


	NodeBase() : F(0), G(0), H(0)
	{}

	void SetPriority(double priority)
	{
		F = priority;
	}
	void SetCost(double cost)
	{
		G = cost;
	}
	
	void SetHeuristic(double heurisitic)
	{
		H = heurisitic;
	}
};

struct NavNode
{
	NavNode(int _x, int _y);

	NavNode(int _x, int _y, NavNode* next, NodeBase node);

	NavNode();

	~NavNode();

	NavNode(const NavNode& other);

	void SetGridPtr(NavigationGridPtr grid);

	bool operator==(const NavNode& other) const;
	void operator()(int x, int y);
	NavNode& operator=(const NavNode& other);
	NavNode operator-(const NavNode& other) const;
	NavNode& operator-=(const NavNode& other);

	NavNode operator+(const NavNode& other) const;
	NavNode& operator+=(const NavNode& other);
	bool operator> (const NavNode& other) const;
	bool operator< (const NavNode& other) const;

	bool IsInvalid();

	void IncreaseFieldCost(int amount);

public:
	int x;
	int y;

	bool isObstacle;

	bool mTempObstacle =  false;

	bool mBossArea = false;

	bool mInLOS;

	float mInfluenceValue;
	
	byte mFieldCost = 1;

	USHORT mBestFieldCost = USHRT_MAX;

	vector2D mDirection;

	std::string mFloor;

	NodeBase mNode;

	NavNode* mNext;

	NavigationGridPtr mGrid;
};

struct NodeSorter
{
	bool operator()(NavNode left, NavNode right)const
	{
		return left.mNode.G < right.mNode.G;
	}
};


namespace std {
	/* implement hash function so we can put GridLocation into an unordered_set */
	template <> struct hash<NavNode> {
		std::size_t operator()(const NavNode& id) const noexcept {
			// NOTE: better to use something like boost hash_combine
			return std::hash<int>()(id.x ^ (id.y << 16));
		}
	};
}
