//------------------------------------------------------------------------------
//
// File Name:	ColliderEnvironment.cpp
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
#include "ColliderEnvironment.h"
#include "Physics.h"
#include "FLNavigationMesh.h"
#include "FLEngine.h"
#include "Vector.h"
#include "FLGraphics.h"
#include "CollisionTypes.h"
#include "Tag.h"
//******************************************************************************//
// Public Variables															    //
//******************************************************************************//

//******************************************************************************//
// Function Declarations												        //
//******************************************************************************//

ColliderEnvironment::ColliderEnvironment(EntityID id)
	:Collider(id)
	, mClosestPoint()
	, mColliding()
	, mImplicitPos()
 {
}


ColliderEnvironment::~ColliderEnvironment()
{
}


ColliderEnvironment::ColliderEnvironment(const ColliderEnvironment& other) : Collider (other)
{
	*this = other;
}


ColliderEnvironment& ColliderEnvironment::operator=(const ColliderEnvironment& other)
{
	Collider::operator=(other);
	mColliding = other.mColliding;
	return *this;
}


ComponentPtr ColliderEnvironment::Clone() const
{
	return new ColliderEnvironment(*this);
}

void ColliderEnvironment::Read(rapidjson::Value& Collider)
{
	Collider::Read(Collider);


}


void ColliderEnvironment::Update(float dt)
{
	Collider::Update(dt);
	FLNavigationMesh* navMesh = FLEngine::Instance().Get<FLNavigationMesh>();

	NavNode start = navMesh->Grid().WorldToGrid(Translation().glm(), Scale().glm());

	if (navMesh->Grid().NodeInGrid(start))// RILEY NOTE: Added this check for if it is in the grid, but it seems weird to have a check this high up. Or at lead weird to add it, so make sure it doesn't cause problems
	{
		mTilePosition = navMesh->Grid().GridLocation(start);
	}
	else
	{
		mTilePosition(-1, -1);
	}
}


void ColliderEnvironment::Check(ColliderPtr other)
{
	Collider::Check(other);
}


void ColliderEnvironment::Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer)
{
	Collider::Write(writer);
}

void ColliderEnvironment::CheckMapCollision()
{
	if (!ParentECS()->EntityIsDestroyed(ID()))
	{
		FLNavigationMesh* navMesh = FLEngine::Instance().Get<FLNavigationMesh>();

		vector2D& position = Translation();

		vector2D& scale = Scale();

		vector2D& velocity = ParentHas<Physics>().Velocity();

		vector2D vel = velocity;



		vel.Normalize();

		vel.Scale(scale._x*2);


		vector2D pos;
		//Tag& tag = ParentHas<Tag>();
	
		//if (tag.ETag() == "Player")
		//{
		//	pos = position + vel;
		//}
		//else
		//{
		//	pos = position;
		//}
		
		pos = position + vel;

		//vector2D pos = position+(velocity*Time::DeltaTime());

		NavNode node = navMesh->Grid().WorldToGrid(pos.glm(), scale.glm());
		NavNode oldNode = navMesh->Grid().WorldToGrid(position.glm(), scale.glm()); // Old position

		if (navMesh->Grid().NodeInGrid(oldNode))
		{
			oldNode = navMesh->Grid().GridLocation(oldNode);

			if (navMesh->Grid().NodeInGrid(node))
			{
				node = navMesh->Grid().GridLocation(node);
			}
		}

		Tag& tag = ParentHas<Tag>();


		// Check nodes around destination
		for (int i =-1; i <= 1; i++)
		{
			for (int j = -1; j <= 1; j++)
			{
				NavNode dest(node.x + i, node.y + j);

				if (navMesh->Grid().NodeInGrid(dest))
				{
					dest = navMesh->Grid().GridLocation(dest);
				}

				/*glm::vec2 p = navMesh->Grid().GridToWorld(dest);
				glm::mat4 matrix = glm::mat4(1.0f);
				matrix[3][0] = p.x;
				matrix[3][1] = p.y;
				matrix[0][0] = 64;
				matrix[1][1] = 64;
				navMesh->GetParent()->Get<FLGfx>()->AddDebugRenderCall(matrix, ColliderType::Square, glm::vec4(1.0f, 0.1f, 0.1f, 0.5f));*/
				if (tag.ETag() == "Player")
				{
					if (dest.isObstacle || dest.mBossArea)
					{
						glm::vec2 tilePos = navMesh->Grid().GridToWorld(dest);

						if (cType::ColliderTile(this, position, tilePos))
						{
							mColliding = true;
							CollisionEvent().Invoke(this);
						}
					}
				}
				else
				{
					if (dest.isObstacle)
					{
						glm::vec2 tilePos = navMesh->Grid().GridToWorld(dest);

						if (cType::ColliderTile(this, position, tilePos))
						{
							mColliding = true;
							CollisionEvent().Invoke(this);
						}
					}
				}
			}
		}
	}
}

//
//
//vector2D vel = velocity;
//
//
//
//vel.Normalize();
//
//vel.Set(vel._x* scale._x, vel._y* scale._y);
//
//std::vector<vector2D> hotSpots;
//
//vector2D forward = position + vel * Time::DeltaTime();
//
//hotSpots.push_back(forward);
//
//vector2D normalX = vel.NormalVecX();
//
//normalX = position + normalX;
//
//hotSpots.push_back(normalX);
//
//
//vector2D normalY = vel.NormalVecY();
//
//normalY = position + normalY;
//
//hotSpots.push_back(normalY);
//
//
//vector2D diagUp = forward + normalY;
//
//diagUp.Normalize();
//
//diagUp.Set(diagUp._x* scale._x, diagUp._y* scale._y);
//
//diagUp = position + diagUp;
//
//hotSpots.push_back(diagUp);
//
//
//vector2D diagDown = forward + normalX;
//
//diagDown.Normalize();
//
//diagDown.Set(diagUp._x* scale._x, diagUp._y* scale._y);
//
//diagDown = position + diagDown;
//
//hotSpots.push_back(diagDown);
//
//
////for (auto& vector : hotSpots)
////{
////	glm::vec2 tilePos;
////	if (navMesh->IsColliding(vector, scale, tilePos))
////	{
////	
//
//
//
////	
////	}
////}
////
////