//------------------------------------------------------------------------------
//
// File Name:	Sight.cpp
// Author(s):	Anthon Ried
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "Component.h"
#include "Sight.h"
#include "Collider.h"
#include "FLGraphics.h"
#include "ColliderEnvironment.h"
#include "Vector.h"
#include "FLGraphics.h"
#include "FLNavigationMesh.h"
#include "Physics.h"
#include "Animation.h"

using namespace std::chrono_literals;

//algorithm from https://alemil.com/field-of-view-in-tile-based-games

Sight::Sight(EntityID parent)
	: Component(parent) // Type can be set only during construction.
	, mFOV()
	, mUpdateFOV(false)
	, mDraw(false)
	, mUpdateRate(1.0f)
	, mUpdate(false)
{
}


Sight::Sight(const Sight& other) : Component(other)
{
	*this = other;
}

Sight& Sight::operator=(const Sight& other)
{
	// TODO: insert return statement here
	mUpdateRate = other.mUpdateRate;
	mUpdate = other.mUpdate;
	mDraw = other.mDraw;
	mUpdateFOV = other.mUpdateFOV;
	return *this;
}

ComponentPtr Sight::Clone() const
{
	return new Sight(*this);
}

void Sight::Init()
{
	std::function<void(void)>func = std::bind(&Sight::CalculateFoV, this);
	mWait = std::async(func);
}

void Sight::Update(float dt)
{
	mUpdate = true;
	mOrientation = Orientation();
	if (mUpdateFOV)
	{
		auto status = mWait.wait_for(0ms);

		if (status == std::future_status::ready)
		{

			std::function<void(void)>func = std::bind(&Sight::CalculateFoV, this);
			mWait = std::async(func);

			mUpdateRate = 1.0f;
		}

	}
	else
	{
		if (!mFOV.empty())
		{
			mFOV.clear();
		}
	}
	
	mDraw = FLEngine::Instance().Get<FLGfx>()->SightDebugDrawEnabled();
	
}

void Sight::Draw() const
{
	if (mDraw)
	{

		FLNavigationMesh* navMesh = FLEngine::Instance().Get<FLNavigationMesh>();

		for (auto node : mFOV)
		{

			glm::mat4 matrix = glm::mat4(1.0f);


			glm::vec2 pos = navMesh->Grid().GridToWorld(node);

			matrix[3][0] = pos.x;
			matrix[3][1] = pos.y;

			matrix[0][0] = 64;
			matrix[1][1] = 64;

			FLEngine::Instance().Get<FLGfx>()->AddDebugRenderCall(matrix, ColliderType::Square, glm::vec4(0.20f, 0.1f, 0.10f, .3f));

		}
	}
}

void Sight::CalculateFoV()
{
	FLNavigationMesh* navMesh = FLEngine::Instance().Get<FLNavigationMesh>();
	if (navMesh)
	{

		if (navMesh->GetInit() && mUpdate)
		{

			ColliderEnvironment& col = ParentHas<ColliderEnvironment>();

			// These multipliers are used when transforming to other octants

			// glm::ivec2 is a 2d vector that just contains x, y integers.

			std::array x = {

				glm::ivec2(1, 0), glm::ivec2(0, 1), glm::ivec2(0, -1), glm::ivec2(-1, 0),

				glm::ivec2(-1, 0), glm::ivec2(0, -1), glm::ivec2(0, 1), glm::ivec2(1, 0) };

			std::array y = {

				glm::ivec2(0, 1), glm::ivec2(1, 0), glm::ivec2(1, 0), glm::ivec2(0, 1),

				glm::ivec2(0, -1), glm::ivec2(-1, 0), glm::ivec2(-1, 0), glm::ivec2(0, -1) };



			navMesh->GridLocation().ClearVisible();


			// Mark player position as visible
			if (!navMesh->GridLocation().Data().empty())
			{
				if (navMesh->Grid().NodeInGrid(col.TilePosition()))// RILEY NOTE: If you get a vector error, put this line around the area where it's triggered (if whatevers in grid location, when put in node in grid function, is true)
				{
					NavNode& mTilePos = navMesh->GridLocation().GridLocation(col.TilePosition());

					mTilePos.mInLOS = true;

					glm::ivec2 center(col.TilePosition().x, col.TilePosition().y);


					// Add visible and seen flags to glyphs in the area, for every octant around the player

					mFOV.clear();

					if (mStationary)
					{
						for (unsigned int i = 0; i < 8; i++) {

							this->CastLight(center, 5, 1, 1.0, 0.0, x[i], y[i]);

						}
					}
					else
					{
						for (unsigned int i = 0; i < 8; i++) {

							this->CastLight(center, 10, 1, 1.0, 0.0, x[i], y[i]);

						}
					}

				}

				// Finished calculating FoV
			}
		}
	}
}

void Sight::CastLight(const glm::ivec2& center, unsigned int radius, unsigned int row, float startSlope, float endSlope, glm::ivec2 x, glm::ivec2 y)
{
	// If start of the slope is lower than the end slope, scan of the octant is completed.
	FLNavigationMesh* navMesh = FLEngine::Instance().Get<FLNavigationMesh>();

	if (startSlope < endSlope) return;



	// Start slope value at the beginning of the row scan is 1.0 and as cells are being processed 

	// it drops to the value of endSlope (0.0)

	float nextStartSlope = startSlope;

	// Radius squared

	const unsigned int radius2 = radius * radius;



	// We want to process as many rows as our range of vision allows. Keep in mind that every octant

	// will have it's row calculated from different cell toward another cell. Row here is another 

	// set of checks, each time started further from the starting position up until range is hit

	for (unsigned int distance = row; distance <= radius; distance++) {

		bool blocked = false;

		for (int deltaX = -((int)distance), deltaY = -((int)distance); deltaX <= 0; deltaX++) {

			const float lSlope = (deltaX - 0.5f) / (deltaY + 0.5f);

			const float rSlope = (deltaX + 0.5f) / (deltaY - 0.5f);



			if (startSlope < rSlope) continue;

			if (endSlope > lSlope) break;



			glm::ivec2 currentPosition = glm::ivec2(deltaX * x.x + deltaY * x.y, deltaX * y.x + deltaY * y.y);

			vector2D vec((float)currentPosition.x, (float)currentPosition.y);

			float angle = 0;
			angle = -vec.VectorToAngleDeg();


			/*		if (vec.VectorToAngleDeg() < 0)
					{
						angle = fabsf(vec.VectorToAngleDeg()) -;
					}
					else
					{
						angle = vec.VectorToAngleDeg() - 90;
					}*/
			float max = mOrientation + 30.0f;
			float min = mOrientation - 30.0;

			if ((angle < max && angle > min) || mStationary)
			{

				if ((currentPosition.x < 0 && std::abs(currentPosition.x) > center.x) || (currentPosition.y < 0 && std::abs(currentPosition.y) > center.y)) {

					continue;

				}


				NavNode pos(center.x, center.y);
				glm::ivec2 mapPosition = glm::ivec2(center.x + currentPosition.x, center.y + currentPosition.y);

				NavNode node(mapPosition.x, mapPosition.y);

				if (navMesh->LineOfSight(pos, node))
				{
					if (navMesh->Grid().NodeInGrid(node))
					{
						NavNode& mapPos = navMesh->GridLocation().GridLocation(node);

						const auto currentDistance = (deltaX * deltaX) + (deltaY * deltaY);

						// If distance from the starting position is lower than squared radius, we mark the spot as visible

						if (currentDistance < radius2) {

							if (!mapPos.isObstacle)
							{
								mapPos.mInfluenceValue = 0;
								mFOV.push_back(mapPos);
							}
							mapPos.mInLOS = true;

						}




						// Previously processed cell blocked the light

						if (blocked) {

							if (mapPos.isObstacle) {

								nextStartSlope = rSlope;

								continue;

							}

							blocked = false;

							startSlope = nextStartSlope;

						}

						else if (mapPos.isObstacle) {

							blocked = true;

							nextStartSlope = rSlope;

							CastLight(center, radius, distance + 1, startSlope, lSlope, x, y);

						}
					}

					// If light is completely blocked, don't try to go this path


					if (blocked) break;

				}
			}
		}
	}
}



Sight::~Sight()
{
}


void Sight::Read(rapidjson::Value& component)
{
}

void Sight::Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer)
{
}

float Sight::Orientation()
{
	if (ComponentExists<Physics>())
	{
		vector2D& velocity = ParentHas<Physics>().Velocity();

		vector2D vel = velocity;

		if (vel._x == 0 && vel._y == 0)
		{
			mStationary = true;;
		}
		else
		{
			mStationary = false;
		}

		vel.Normalize();

		//int index = ParentHas<Animation>().FrameOffset()/16;

		//if (Input::KeyPressed(GLFW_KEY_PAGE_UP))
		//{
		//	++ index;
		//}


		float angle = vel.VectorToAngleDeg();


		return angle;
	}

	return 0.0f;
}

