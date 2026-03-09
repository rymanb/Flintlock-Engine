//------------------------------------------------------------------------------
//
// File Name:	PathFinder.cpp
// Author(s):	Anthon Ried
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#include "stdafx.h"
#include "Component.h"
#include "Pathfinder.h"
#include "FLEngine.h"
#include "FLNavigationMesh.h"
#include "FLGraphics.h"
using namespace std::chrono_literals;
#define nice 6.9f


Pathfinder::Pathfinder(EntityID parent)
	: Component(parent) // Type can be set only during construction.
	, mPosition()
	, mDestination()
	, mPath()
	, mDebugDraw()
{
}


Pathfinder::Pathfinder(const Pathfinder& other) : Component(other)
{
	*this = other;
}

Pathfinder& Pathfinder::operator=(const Pathfinder& other)
{
	// Copy data from other to this.
	// this->member = other.member;
	mPosition = other.mPosition;
	mDestination = other.mDestination;
	mPath = other.mPath;
	mDebugDraw = other.mDebugDraw;

	return *this;
}

Pathfinder::~Pathfinder()
{
}

void Pathfinder::Init()
{
	//std::function<void(void)>func = std::bind(&Pathfinder::FindPath, this);
	//mWait = std::async(func);
}

void Pathfinder::Update(float dt)
{
	mDebugDraw = FLEngine::Instance().Get<FLGfx>()->PathfinderDebugDrawEnabled();
}

void Pathfinder::Draw() const
{
	if (mDebugDraw)
	{
		FLNavigationMesh* navMesh = FLEngine::Instance().Get<FLNavigationMesh>();

		for (int i = 0; i < mPath.size(); i++)
		{
			if (i + 1 != mPath.size())
			{
				auto node = mPath[i];
				auto nexNode = mPath[i + 1];

				glm::vec2 currpos = navMesh->Grid().GridToWorld(node);
				glm::vec2 nextpos = navMesh->Grid().GridToWorld(nexNode);

				glm::vec4 pos = glm::vec4(currpos, 0, 1);
				glm::vec4 next = glm::vec4(nextpos, 0, 1);


				if (currpos != nextpos)
					FLEngine::Instance().Get<FLGfx>()->AddLineRenderCall(pos, next, glm::vec4(1.0f, 1, 0.0f, .5f), nice, false);
			}
		}
	}
}

// Create a clone of the current component
ComponentPtr Pathfinder::Clone() const
{
	return new Pathfinder(*this);
}


void Pathfinder::Read(rapidjson::Value& component)
{
}

void Pathfinder::Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer)
{}

void Pathfinder::CalculatePath()
{
	//auto status = mWait.wait_for(1s);

	//if (status == std::future_status::ready)
	//{
	//	std::function<void(void)>func = std::bind(&Pathfinder::FindPath, this);
	//	mWait = std::async(func);
	//}



	FindPath();
}

void Pathfinder::FindPath()
{
	mPath.clear();

	FLNavigationMesh* navMesh = FLEngine::Instance().Get<FLNavigationMesh>();

	navMesh->CalculatePath(mPosition, mDestination, mPath);
}

void Pathfinder::ClearPath()
{
	FLNavigationMesh* navMesh = FLEngine::Instance().Get<FLNavigationMesh>();


	//if (!mPath.empty())
	//{
	//	for (auto node : mPath)
	//	{
	//		NavNode& path = navMesh->GridLocation().GridLocation(node);
	//		path.mAddedCost = 0;
	//	}
	//}
	mPath.clear();
}
