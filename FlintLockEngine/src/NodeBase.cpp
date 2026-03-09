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
#include "NodeBase.h"
#include "NavigationGrid.h"
#include "FLNavigationMesh.h"

//******************************************************************************//
// Public Variables															    //
//******************************************************************************//

//******************************************************************************//
// Function Declarations												        //
//******************************************************************************//

NavNode::NavNode(int _x, int _y)
	: x(_x)
	, y(_y), mNext(NULL)
	, isObstacle(false)
	, mInfluenceValue(0)
	, mFieldCost(1)
	, mFloor({})
	, mBestFieldCost(USHRT_MAX)
	, mInLOS(false)
{}

NavNode::NavNode(int _x, int _y, NavNode* next, NodeBase node)
	: x(_x)
	, y(_y)
	, mNext(next)
	, mNode(node)
	, isObstacle(false)
	, mFloor({})
	, mInfluenceValue(0)
	, mBestFieldCost(USHRT_MAX)
	, mFieldCost(1)
	, mInLOS(false)
{}

NavNode::NavNode()
	: x(0)
	, y(0)
	, mNext(NULL)
	, isObstacle(false)
	, mInfluenceValue(0)
	, mFloor({})
	, mBestFieldCost(USHRT_MAX)
	, mFieldCost(1)
	, mInLOS(false)
{}


NavNode::~NavNode()
{
}

NavNode::NavNode(const NavNode& other) 
	: x(0)
	, y(0)
	, mNext(NULL)
	, isObstacle(false)
	, mFloor({})
	, mInfluenceValue(0)
	, mBestFieldCost(USHRT_MAX)
	, mFieldCost(1)
	, mInLOS(false)
{
	*this = other;
}


void NavNode::SetGridPtr(NavigationGridPtr grid)
{
	mGrid = grid;
}

bool NavNode::operator==(const NavNode& other) const
{
	return (x == other.x && y == other.y);
}

void NavNode::operator()(int _x, int _y)
{
	x = _x;
	y = _y;

}


bool NavNode::operator>(const NavNode& other) const
{
	return std::make_pair(x, y) > std::make_pair(other.x, other.y);
}

bool NavNode::operator<(const NavNode& other) const
{
	return std::make_pair(x, y) < std::make_pair(other.x, other.y);
}

bool NavNode::IsInvalid()
{
	return (x == -1 && y == -1);
}

void NavNode::IncreaseFieldCost(int amount)
{
	if (mFieldCost == MAXBYTE)
	{
		return;
	}

	if (amount + mFieldCost >= 255)
	{
		mFieldCost = 255;
	}
	else
	{
		mFieldCost += amount;
	}
}

NavNode& NavNode::operator=(const NavNode& other)
{
	x = other.x;
	y = other.y;
	isObstacle = other.isObstacle;
	mNext = other.mNext;
	mNode = other.mNode;
	mInfluenceValue = other.mInfluenceValue;
	mInLOS = other.mInLOS;
	mFieldCost = other.mFieldCost;
	mBestFieldCost = other.mBestFieldCost;
	mGrid = other.mGrid;
	mTempObstacle = other.mTempObstacle;
	mFloor = other.mFloor;
	mBossArea = other.mBossArea;

	return *this;
}
 
//! Subtraction
NavNode NavNode::operator-(const NavNode& other) const
{
	NavNode vec(*this);
	vec -= other;

	return vec;
}


NavNode& NavNode::operator-=(const NavNode& other)
{
	x -= (other.x);
	y -= (other.y);

	return *this;
}

//! Addition
NavNode NavNode::operator+(const NavNode& other) const
{
	NavNode vec(*this);
	vec += other;

	return vec;
}


NavNode& NavNode::operator+=(const NavNode& other)
{
	x += (other.x);
	y += (other.y);

	return *this;
}
