#pragma once
//------------------------------------------------------------------------------
//
// File Name:	CollisionTypes.h
// Author(s):	David Porter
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
#include "Collider.h"
#include "Transform.h"
#include "Vector.h"

//******************************************************************************//
// Definitions  														        //
//******************************************************************************//

namespace cType
{
	//! Collision between two circle hitboxes
	bool CircleCircle( ColliderPtr  obj1, ColliderPtr obj2);

	//! Collision between point and square
	bool PointSquare(ColliderPtr obj1, ColliderPtr obj2);

	//! Collision between point and Circle
	bool PointCircle(ColliderPtr obj1, ColliderPtr obj2);

	//! Collision between square and square
	bool SquareSquare(ColliderPtr obj1, ColliderPtr obj2);

	//! Collision between square and square
	bool CircleSquare(ColliderPtr obj1, ColliderPtr obj2);


	bool RectRect(ColliderPtr obj1, ColliderPtr obj2);

	bool ColliderTile(ColliderPtr obj, const vector2D pos, glm::vec2 tile);

	bool SquareLine(ColliderPtr obj, glm::vec2 pt1, glm::vec2 pt2, float width);
}

//******************************************************************************//
// Public constants														        //
//******************************************************************************//

//******************************************************************************//
// Public structures													        //
//******************************************************************************//