//------------------------------------------------------------------------------
//
// File Name:	raycasting.cpp
// Author(s):	Anthon Ried
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

//Raycasting Algorithm from javidx9 https://www.youtube.com/watch?v=NbSee-XM7WA

//******************************************************************************//
// Includes																        //
//******************************************************************************//
#include "stdafx.h"
#include "Raycasting.h"
#include "FLGraphics.h"

//******************************************************************************//
// Public Variables															    //
//******************************************************************************//

//******************************************************************************//
// Function Declarations												        //
//******************************************************************************//

Raycasting::Raycasting()
{
}

Raycasting::~Raycasting()
{
}

glm::vec2 Raycasting::CastRay(glm::vec2 source, glm::vec2 dest, NavigationGrid& grid)
{
	glm::vec2 dir = dest - source;
	dir = glm::normalize(dir);

	glm::vec2 ray_start = source;

	mSource = source;

	glm::vec2 step_size(std::sqrtf(1 + (dir.y / dir.x) * (dir.y / dir.x)), std::sqrtf(1 + (dir.x / dir.y) * (dir.x / dir.y)));

	// translate position to grid
	NavNode gridPos = grid.WorldToGrid(source, glm::vec2(64, 64));

	glm::ivec2 mapCheck = grid.GridToWorld(gridPos);

	glm::vec2 ray_length;

	glm::ivec2 step;

	if (dir.x < 0)
	{
		step.x = -1;
		ray_length.x = (ray_start.x - mapCheck.x) * step_size.x;

	}
	else
	{
		step.x = 1;
		ray_length.x = ((mapCheck.x + 64) - ray_start.x) * step_size.x;
	}

	if (dir.y < 0)
	{
		step.y = -1;
		ray_length.y = (ray_start.y - mapCheck.y) * step_size.y;

	}
	else
	{
		step.y = 1;
		ray_length.y = ((mapCheck.y + 64) - ray_start.y) * step_size.y;
	}

	bool found = false;
	float max_dist = 500000.0f;
	float dist = 0.0f;
	while (!found && dist != max_dist)
	{
		if (ray_length.x < ray_length.y)
		{
			mapCheck.x += step.x;
			dist = ray_length.x;
			ray_length.x += step_size.x;
		}
		else
		{
			mapCheck.y += step.y;
			dist = ray_length.y;
			ray_length.y += step_size.y;
		}
		NavNode node = grid.WorldToGrid(mapCheck, glm::vec2(64, 64));

		if (grid.NodeInGrid(node))
		{
			node = grid.GridLocation(node);
		}

		if (node.isObstacle)
		{
			found = true;
		}
	}

	if (found)
	{
		mIntersection = source + dir * dist;

		return mIntersection;
	}
	else
	{
		mIntersection = source + dir * dist;

		return mIntersection;
	}

	return mIntersection;
}

void Raycasting::Draw() const
{
	//glm::vec4 pos = glm::vec4(mSource, 0, 1);
	//glm::vec4 next = glm::vec4(mIntersection, 0, 1);


	//if (pos != next)
	//	FLEngine::Instance().Get<FLGfx>()->AddLineRenderCall(pos, next, glm::vec4(1.0f, 1, 0.0f, .5f), 6.9f, false);
}


