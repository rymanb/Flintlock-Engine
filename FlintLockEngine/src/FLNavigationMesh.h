//------------------------------------------------------------------------------
//
// File Name:	flnavigationmesh.cpp
// Author(s):	Anthon Ried
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#pragma once
#include "stdafx.h"
#include "Core.h"
#include "Module.h"
#include "NavigationGrid.h"
#include "AStar.h"
#include <queue>
#include "Tileset.h"
#include "Propagation.h"
#include "Raycasting.h"
#include "Vector.h"
#include <future>
#include "Polymap.h"
#include "Flowfield.h"

// Stub Class
class FL_API FLNavigationMesh : public Module
{
public:
	void Init();

	void Update();
	void Shutdown();

	void Draw();

	void SetMapData(std::vector<int> data) { mMapData = data; }

	void CalculatePath(const NavNode& start, const NavNode& end, NodeList& path);

	glm::vec2 CastRay(glm::vec2 source, glm::vec2 dest, bool mouse = false);

	void ResetInfluenceData();

	void UpdateInfluenceData(NavNode& pos, int visionRange);

	NavNode CalculateProbablePosition();

	void CalculateIntegrationField();

	void SetFlowFieldDestination(NavNode& destination);


	bool LineOfSight(const NavNode& start, const NavNode& end);

	bool HasProbableTile() { return mHasProbableTile; }

	int& MapWidth() { return mMapWidth; }

	int& MapHeight() { return mMapHeight; }

	const NavigationGrid& Grid() { return mGrid; }

	NavigationGrid& GridLocation() { return mGrid; }

	NavNode ProbableLocation() { return mProbableLocation; }

	Tileset* TileSet() 
	{

		return mTileset; 
	}

	static std::string_view Name() { return "FLNavigationMesh"; }
	
	void SetDebugDraw(bool debug) { mDebugDraw = debug; }
	bool GetDebugDraw() { return mDebugDraw; }

	bool GetInit() { return inited; }

	bool& ResetInfluence() { return mResetInfluenceMap; }

	void SetFLowfieldFlag(bool calculate);

	Polymap*& GetPolymap();
	
private:

	int mMapWidth, mMapHeight;

	NavigationGrid mGrid;

	NavNode mProbableLocation;

	NavNode mTargetNode;

	int mSearchRange;

	Propagation mPropagationAlgorithm;

	Raycasting mRaycastingAlgorithm;

	FlowField mFlowfieldAlgorithm;

	std::vector<int> mMapData;

	AStar<NavNode, NavigationGrid> mPathfindingAlgorithm;

	Tileset* mTileset;

	float mUpdateRate;
	std::future<void> mFlowField;

	NavNode mDestination;

	float mTimer;

	std::future<NavNode> mSensational;
	std::future<void> mPathfinderThread;

	friend class Tilemap;
	friend class Propagation;


	static bool HasInfluence(const std::pair<NavNode, NavNode> node) {

		return node.second.mInfluenceValue > 0;
	}

	bool mHasProbableTile;

	int mDebugDraw = 0;

	bool mResetInfluenceMap = false;

	bool inited = false;

	bool mCreateFlowField;

	Polymap* mPolymap;
};