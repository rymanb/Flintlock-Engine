//------------------------------------------------------------------------------
//
// File Name:	flnavigationmesh.cpp
// Author(s):	Anthon Ried
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#include "stdafx.h"
#include "FLNavigationMesh.h"
#include "NodeBase.h"
#include "NavigationGrid.h"
#include "NodeBase.h"
#include "Tileset.h"
#include "AStar.h"
#include <unordered_map>
#include <map>
#include "Stream.h"
#include "Component.h"
#include "Mesh.h"
#include "FLRenderer.h"
#include "Collider.h"
#include "FLGraphics.h"
#include <future>
#include <chrono>
#include "Polymap.h"
using namespace std::chrono_literals;
void FLNavigationMesh::Init()
{
	mGrid.CreateGrid(mMapData, mMapWidth);
	mGrid.SetMapDimensions(mMapWidth, mMapHeight);
	if (mTileset)
	{
		mGrid.SetTileDimensions(mTileset->GetTileHeight(), mTileset->GetTileHeight());
		inited = true;
	}

	mUpdateRate = .1f;
	mTimer = 0.10f;

	mSearchRange = 20;

	mDebugDraw = 0;

	mCreateFlowField = false;

	std::function<NavNode(void)>func = std::bind(&FLNavigationMesh::CalculateProbablePosition, this);
	mSensational = std::async(func);



	std::function<void()>func2 = std::bind(&FLNavigationMesh::CalculateIntegrationField, this);
	mFlowField = std::async(func2);



	ResetInfluenceData();

}

void FLNavigationMesh::Update()
{
	//if (mResetInfluenceMap && mHasProbableTile)
	//{
	//	//ResetInfluenceData();
	//}

	if (mPolymap)
	{
		mPolymap->ResetVisibility();
	}

	auto node = std::find_if(mGrid.Data().begin(), mGrid.Data().end(), HasInfluence);

	if (node != mGrid.Data().end())
	{
		mTargetNode = node->second;

		if (mUpdateRate > 0)
		{
			mUpdateRate -= Time::DeltaTime();
		}

		if (mUpdateRate <= 0)
		{
			auto status = mSensational.wait_for(0ms);

			if (status == std::future_status::ready)
			{
				mProbableLocation = mSensational.get();

				std::function<NavNode(void)>func = std::bind(&FLNavigationMesh::CalculateProbablePosition, this);
				mSensational = std::async(func);

				mUpdateRate = .05f;
			}
			
		}

		mResetInfluenceMap = false;
		mHasProbableTile = true;
	}
	else
	{
		mHasProbableTile = false;
	}

	if (mCreateFlowField)
	{

		if (mTimer > 0)
		{
			mTimer -= Time::DeltaTime();
		}

		if (mTimer <= 0)
		{
			auto status = mFlowField.wait_for(0ms);

			if (status == std::future_status::ready)
			{
				std::function<void()>func = std::bind(&FLNavigationMesh::CalculateIntegrationField, this);
				mFlowField = std::async(func);
			}

			//CalculateIntegrationField();

			mTimer = 0.10f;
		}
	}



	if (Input::KeyPressed(GLFW_KEY_F3))
	{
		++mDebugDraw;
	}

	if (mDebugDraw > 3 || Input::KeyPressed(GLFW_KEY_TAB))
	{
		mDebugDraw = 0;
	}
}

void FLNavigationMesh::Draw()
{
	if (mDebugDraw == 1)
	{
		for (auto& node : mGrid.Data())
		{

			glm::mat4 matrix = glm::mat4(1.0f);


			glm::vec2 currpos = Grid().GridToWorld(node.second);
			vector2D dir = node.second.mDirection;
			dir.Scale(64);
			glm::vec2 nextpos = currpos + dir.glm();

			glm::vec4 pos = glm::vec4(currpos, 0, 1);
			glm::vec4 next = glm::vec4(nextpos, 0, 1);


			if (currpos != nextpos)
				FLEngine::Instance().Get<FLGfx>()->AddLineRenderCall(pos, next, glm::vec4(1.0f, 0.1, 0.1f, .7f), 6.9, true);
			
		}
	}

	if (mDebugDraw == 2)
	{
		//if (!mCreateFlowField)
		//{
		//	mDebugDraw = 0;
		//	return;
		//}
		for (auto node : mGrid.Data())
		{
			if (node.second.mInfluenceValue > 0)
			{
				glm::mat4 matrix = glm::mat4(1.0f);


				glm::vec2 pos = mGrid.GridToWorld(node.second);

				matrix[3][0] = pos.x;
				matrix[3][1] = pos.y;

				matrix[0][0] = 64;
				matrix[1][1] = 64;
				
				GetParent()->Get<FLGfx>()->AddDebugRenderCall(matrix, ColliderType::Square, glm::vec4(1.0f, 0.1f, 0.1f, node.second.mInfluenceValue));
			}
		}
	}


	if (mDebugDraw == 3)
	{
		//if (!mCreateFlowField)
		//{
		//	mDebugDraw = 0;
		//	return;
		//}

		for (auto& node : mGrid.Data())
		{
			glm::mat4 matrix = glm::mat4(1.0f);


			glm::vec2 pos = mGrid.GridToWorld(node.second);

			matrix[3][0] = pos.x;
			matrix[3][1] = pos.y;

			matrix[0][0] = 64;
			matrix[1][1] = 64;
			float alpha = (node.second.mBestFieldCost) / 255.0f * 10;
			GetParent()->Get<FLGfx>()->AddDebugRenderCall(matrix, ColliderType::Square, glm::vec4(1.0f, 0.1f, 0.1f, alpha));

		}
	}

	mRaycastingAlgorithm.Draw();
}

//bool FLNavigationMesh::IsColliding(vector2D& pos, vector2D& scale, glm::vec2& tilePos)
//{
//	NavNode node = mGrid.WorldToGrid(pos.glm(), scale.glm());
//
//	node = mGrid.GridLocation(node);
//
//	glm::vec2 tile = mGrid.GridToWorld(node);
//
//	if (node.isObstacle)
//	{
//		tilePos = tile;
//		return true;
//	}
//
//	return false;
//}

void FLNavigationMesh::Shutdown()
{
	ResetInfluenceData();
	mFlowfieldAlgorithm.ResetBestCost(mGrid);
}

void FLNavigationMesh::CalculatePath(const NavNode& start, const NavNode& end, NodeList& path)
{
	mPathfindingAlgorithm.FindPath(mGrid, start, end, path);
}

glm::vec2 FLNavigationMesh::CastRay(glm::vec2 source, glm::vec2 dest, bool mouse)
{


	//glm::vec2 pos = source;

	//if (mouse)
	//{
	//	Camera* camera = FLEngine::Instance().Get<FLCameraController>()->GetMainCamera();
	//	if (camera)
	//	{
	//		pos = camera->TranslateVec2(pos);
	//	}
	//}


	//glm::vec2 result = { -pos.x + dest.x, -pos.y + dest.y };

	//float radians = atan2f(result.x, result.y);
	//float degrees = 360 - (radians * 180.0f / (float)M_PI) + 90;

	//vector2D dir;
	//dir.VecFromAngleDeg(degrees);


	return mRaycastingAlgorithm.CastRay(source, dest, mGrid);
}

void FLNavigationMesh::ResetInfluenceData()
{
	mPropagationAlgorithm.ResetInfluenceData(mGrid);
}

void FLNavigationMesh::UpdateInfluenceData(NavNode& pos, int visionRange)
{
	mPropagationAlgorithm.UpdateInfluenceData(mGrid, pos, visionRange);
}

NavNode FLNavigationMesh::CalculateProbablePosition()
{
	return mPropagationAlgorithm.CalculateProbablePosition(mGrid, 0.2f, 0.3f);
}

void FLNavigationMesh::CalculateIntegrationField()
{
	mFlowfieldAlgorithm.CreateIntegrationField(mDestination, mGrid);
}

void FLNavigationMesh::SetFlowFieldDestination(NavNode& destination)
{
	mDestination = destination;
}


bool FLNavigationMesh::LineOfSight(const NavNode& start, const NavNode& end)
{
	return mGrid.LineOfSight(start, end);
}
void FLNavigationMesh::SetFLowfieldFlag(bool calculate)
{
	mCreateFlowField = calculate;
}

//NodeList& FLNavigationMesh::SearchList()
//{
//	//return mFlowfieldAlgorithm.SearchList();
//}
Polymap*& FLNavigationMesh::GetPolymap() { return mPolymap; }

