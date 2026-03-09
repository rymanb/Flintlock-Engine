//------------------------------------------------------------------------------
//
// File Name:	CollisionTypes.cpp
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
#include "CollisionTypes.h"
#include "Entity.h"
#include "ColliderEnvironment.h"
#include "Tag.h"
#include "Physics.h"
//******************************************************************************//
// Function Declarations												        //
//******************************************************************************//

bool LineLine(glm::vec2 p1, glm::vec2 p2, vector2D p3, vector2D p4, float width);

bool cType::CircleCircle(ColliderPtr obj1, ColliderPtr obj2)
{
	if (obj1->ComponentExists<Transform>() && obj2->ComponentExists<Transform>())
	{
		/*Transform tran = obj1->ParentHas<Transform>();
		Transform tran2 = obj2->ParentHas<Transform>();*/

		vector2D position1 = obj1->Translation();
		vector2D position2 = obj2->Translation();

		float r1 = obj1->Scale()._x;
		float r2 = obj2->Scale()._x;
		float radius = r1 + r2; //Calc total radius

		float deltaX = position1._x - position2._x;
		float deltaY = position1._y - position2._y;

		//Check if the objects are within the hit radius
		if (((deltaX * deltaX) + (deltaY * deltaY)) <= (radius * radius))
		{
			return true; //Objects are hitting
		}
	}

	return false;
}

bool cType::PointSquare(ColliderPtr obj1, ColliderPtr obj2)
{
	if (obj1->ComponentExists<Transform>() && obj2->ComponentExists<Transform>())
	{
		/*Transform tran = obj1->ParentHas<Transform>();
		Transform tran2 = obj2->ParentHas<Transform>();*/

		vector2D center1 = obj1->Translation(); //center of the square
		vector2D position2 = obj2->Translation(); //the point's positionition

		vector2D scale = obj1->Scale();

		vector2D TopLeft = { center1._x - scale._x , center1._y + scale._y };
		vector2D BotRight = { center1._x + scale._x , center1._y - scale._y };

		if (TopLeft._x < position2._x && position2._x < BotRight._x) //if the x positionition is between the square's x values
		{
			if (TopLeft._y > position2._y && position2._y > BotRight._y) //if the y positionition is between the square's y values
			{
				return true; //hit
			}
		}
	}

	return false; //miss
}

bool cType::PointCircle(ColliderPtr obj1, ColliderPtr obj2)
{
	if (obj1->ComponentExists<Transform>() && obj2->ComponentExists<Transform>())
	{
		/*Transform& point = obj1->ParentHas<Transform>();
		Transform& circle = obj2->ParentHas<Transform>();*/

		vector2D position = obj1->Translation(); //the point's positionition
		vector2D cposition = obj2->Translation(); //center of the circle

		float radius = obj2->Scale()._x / 2; //radius of circle

		float deltaX = position._x - cposition._x;
		float deltaY = position._y - cposition._y;

		//Check if the point is within the hit radius
		if (((deltaX * deltaX) + (deltaY * deltaY)) <= (radius * radius))
		{
			return true; //Objects are hitting
		}
	}

	return false;
}

bool cType::SquareSquare(ColliderPtr obj1, ColliderPtr obj2)
{
	if (obj1->ComponentExists<Transform>() && obj2->ComponentExists<Transform>())
	{
		/*Transform tran = obj1->ParentHas<Transform>();
		Transform tran2 = obj2->ParentHas<Transform>();*/

		vector2D center1 = obj1->Translation(); //center of the square
		vector2D center2 = obj2->Translation();

		vector2D scale = obj1->Scale();
		vector2D scale2 = obj2->Scale();

		float side1 = scale._x; //calc the length of a side
		float side2 = scale2._x;

		vector2D TopLeft1 = { center1._x - scale._x , center1._y + scale._y };
		vector2D TopLeft2 = { center2._x - scale2._x , center2._y + scale2._y };

		if (TopLeft1._x + side1 >= TopLeft2._x &&
			TopLeft1._x <= TopLeft2._x + side2 &&
			TopLeft1._y - side1 >= TopLeft2._y &&
			TopLeft1._y <= TopLeft2._y - side2)
		{
			return true;
		}
	}

	return false;
}

//! Collision between circle and square
bool cType::CircleSquare(ColliderPtr obj1, ColliderPtr obj2)
{
	if (obj1->ComponentExists<Transform>() && obj2->ComponentExists<Transform>())
	{
		vector2D circCent = obj1->Translation(); //	center of the circle 
		vector2D rectCent = obj2->Translation(); //	center of the square

		vector2D diameter = obj1->Scale(); //	diameter of circle
		vector2D scale = obj2->Scale();

		vector2D relCenter = circCent - rectCent;
		vector2D offsetFromCorner;
		offsetFromCorner._x = abs(relCenter._x) - (scale._x * .5) - (diameter._x / 2);
		offsetFromCorner._y = abs(relCenter._y) - (scale._y * .5) - (diameter._x / 2);

		float min;
		if (offsetFromCorner._x > offsetFromCorner._y)
		{
			min = offsetFromCorner._x;
		}
		else
		{
			min = offsetFromCorner._y;
		}

		if (min > 0)
		{
			min = 0;
		}

		float length = 0; //default to zero vector length

		if (offsetFromCorner._x > 0 || offsetFromCorner._y > 0)
		{
			length = sqrtf((offsetFromCorner._x * offsetFromCorner._x) + (offsetFromCorner._y * offsetFromCorner._y));
		}

		float judge = min + length - (diameter._x / 2);

		if (judge <= 0) //if negative or zero, collision
		{
			return true;
		}
	}

	return false;
}


bool cType::RectRect(ColliderPtr obj1, ColliderPtr obj2)
{
	vector2D offset = obj1->Translation() - obj2->Translation();

	vector2D overlap((obj1->Scale()._x + obj2->Scale()._x) / 2, (obj1->Scale()._y + obj2->Scale()._y) / 2);

	vector2D absOffset(fabsf(offset._x), fabs(offset._y));

	vector2D separationVector = absOffset - overlap;

	if (separationVector._x > 0 || separationVector._y > 0)
	{
		return FALSE;
	}
	else
	{
		return TRUE;
	}
}

vector2D foo(const vector2D& position, const glm::vec2& tile, const vector2D& scale, const float s)
{
	vector2D closestPoint;
	closestPoint._x = position._x;
	closestPoint._y = position._y;

	//check one tile forward and backward
	closestPoint._x = std::max(closestPoint._x, tile.x - s);
	closestPoint._x = std::min(closestPoint._x, tile.x + s);

	//check one tile above and below
	closestPoint._y = std::max(closestPoint._y, tile.y - s);
	closestPoint._y = std::min(closestPoint._y, tile.y + s);

	float y = (position._y - closestPoint._y) * (position._y - closestPoint._y);
	float x = (position._x - closestPoint._x) * (position._x - closestPoint._x);

	if ((y + x) < (scale._x * scale._x)) // collision detected at halfway point
	{
		return closestPoint;
	}

	return vector2D(NULL, NULL);
}


bool cType::ColliderTile(ColliderPtr obj, const vector2D pos, glm::vec2 tile)
{

	if (obj->ComponentExists<Physics>())
	{
		vector2D position = pos;

		vector2D& scale = obj->Scale();

		Tag& tag = obj->ParentHas<Tag>();

		float s = 64;

		vector2D oldPos = obj->ParentHas<Physics>().OldTranslation();

		vector2D dist = position - oldPos; // calc dist traveled

		int TileSize = 80; // size(?) of one tile

		// at low framerates the enemy might jump
		if (std::fabs(dist._x) > TileSize || std::fabs(dist._y) > TileSize)
		{
			// Goal: check the tiles between the old and new position to make sure they aren't solid
			vector2D halfPos = position + oldPos;
			halfPos *= .5;

			vector2D result = foo(halfPos, tile, scale, s);
			if (result._x && result._y)
			{
				vector2D& cP = ((ColliderEnvironment*)(obj))->ClosestPoint();
				//vector2D& iP = ((ColliderEnvironment*)(obj))->ImplicitPos();
				cP = result;
				//iP = position;
				return true;
			}

		}

		vector2D result = foo(position, tile, scale, s);
		if (result._x && result._y)
		{
			vector2D& cP = ((ColliderEnvironment*)(obj))->ClosestPoint();
			cP = result;
			return true;
		}
	}

	return false;
}

bool cType::SquareLine(ColliderPtr obj, glm::vec2 pt1, glm::vec2 pt2, float width)
{
	if (obj->ComponentExists<Transform>())
	{
		if (obj->ParentHas<Tag>().ETag() == "Enemy" && width != 0)
		{
			int w = static_cast<int>(width);
		}

		vector2D center = obj->Translation(); //center of the square
		vector2D scale = obj->Scale();

		vector2D testL = center; //	test against
		vector2D testR = center; //	test against

		vector2D TL = { center._x - scale._x / 2.0f , center._y + scale._y / 2.0f };
		vector2D TR = { center._x + scale._x / 2.0f , center._y + scale._y / 2.0f };
		vector2D BR = { center._x + scale._x / 2.0f , center._y - scale._y / 2.0f };
		vector2D BL = { center._x - scale._x / 2.0f , center._y - scale._y / 2.0f };

		bool Top = LineLine(pt1, pt2, TL, TR, width);
		bool Bot = LineLine(pt1, pt2, BL, BR, width);
		bool Right = LineLine(pt1, pt2, TR, BR, width);
		bool Left = LineLine(pt1, pt2, TL, BL, width);

		if ((Top || Bot) && (Right || Left))
		{
			return true;
		}
	}

	return false;
}

bool LineLine(glm::vec2 p1, glm::vec2 p2, vector2D p3, vector2D p4, float width)
{
	float x1x2 = (p1.x - p2.x);
	float y1y2 = (p1.y - p2.y);

	float x1x3 = (p1.x - p3._x);
	float y1y3 = (p1.y - p3._y);

	float x3x4 = (p3._x - p4._x);
	float y3y4 = (p3._y - p4._y);

	float t = ((x1x3 * y3y4) - (y1y3 * x3x4)) / ((x1x2 * y3y4)-(y1y2 * x3x4));
	float u = ((x1x3 * y1y2) - (y1y3 * x1x2)) / ((x1x2 * y3y4) - (y1y2 * x3x4));
	
	// There will be an intersection if 0 ≤ t ≤ 1 and 0 ≤ u ≤ 1
	if (0 <= t && t <= 1 && 0 < u && 0 <= 1)
	{
		return true;
	}

	return false;
}