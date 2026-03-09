//------------------------------------------------------------------------------
//
// File Name:	flenemymanager.cpp
// Author(s):	Anthon Ried
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#pragma once
#include "stdafx.h"
#include "FLEnemyManager.h"
#include "Transform.h"
#include "BehaviourEnemy.h"

#include "Physics.h"
#include "Entity.h"
#include "FLNavigationMesh.h"
#include "ColliderEnvironment.h"
#include "Tag.h"
#include "FLEvent.h" // Resetting swarm clump count
#include "FLEventList.h"
#include "FLSound.h"
#include "Random.h"

using namespace std::chrono_literals;

static bool HasSwarmEnemy(const BehaviourEnemyPtr enemy) 
{
	if (enemy->ComponentExists<Tag>())
	{
		Tag& tag = enemy->ParentHas<Tag>();
	
		return tag.HasTag("Swarm");
	}

	return false;
}

void FLEnemyManager::Init()
{
	mFlowFieldTimer = 5.0f;
	mNumSwarmEnemiesClumped = 0;
	EventList::StartMainGameEvent().SubscribeMember(FLEnemyManager, ResetSwarmClumpCount, "ResetSwarmClumpCount");
	EventList::RestartMainGameEvent().SubscribeMember(FLEnemyManager, ResetSwarmClumpCount, "ResetSwarmClumpCount");

	// Swarm enemy count
	EventList::RestartMainGameEvent().SubscribeMember(FLEnemyManager, ResetSwarmEnemyActiveTracker, "ResetSwarmEnemyActiveTracker");
	EventList::StartMainGameEvent().SubscribeMember(FLEnemyManager, ResetSwarmEnemyActiveTracker, "ResetSwarmEnemyActiveTracker");

	mReservedPointItr = 0;
}

void FLEnemyManager::Update()
{
	FLNavigationMesh* navMesh = GetParent()->Get<FLNavigationMesh>();
	auto enemy = std::find_if(mActiveEnemies.begin(), mActiveEnemies.end(), HasSwarmEnemy);

	if (enemy != mActiveEnemies.end())
	{
		navMesh->SetFLowfieldFlag(true);

		Separate();

		if (mFlowFieldTimer > 0)
		{
			mFlowFieldTimer -= Time::DeltaTime();
		}

		if (mFlowFieldTimer < 0)
		{
			for (auto& node : navMesh->GridLocation().Data())
			{
				node.second.mTempObstacle = false;
			}

			mFlowFieldTimer = 3.0f;
		}
	}
	else
	{
		navMesh->SetFLowfieldFlag(false);
	}


	// SFX
	if (enemy != mActiveEnemies.end()) // If there is an active swarm enemy
	{
		if (mSwarmEnemiesActive == false)
		{
			FLSound::PostEvent("PLAY_" + mSfxSwarmEnemyIdle_Handle); // Plays idle
			mSwarmEnemiesActive = true;
		}
	}
	else // no active swarm enemies
	{
		if (mSwarmEnemiesActive == true)
		{
			FLSound::PostEvent("STOP_" + mSfxSwarmEnemyIdle_Handle); // Stops idle
			mSwarmEnemiesActive = false;
		}
	}
	// TODO: Update swarm clump count RTPC
	FLSound::UpdateRTPC("ENEMY_SWARM_SIZE", mNumSwarmEnemiesClumped);
	mNumSwarmEnemiesClumped = 0; // Resets swarm enemy clump count

	if (mBoss)
	{
		if (!mHidingPointsCalculated)
		{
			CalculateHidingSpots();
			mHidingPointsCalculated = true;
		}
	}
}

void FLEnemyManager::Shutdown()
{

		mActiveEnemies.clear();
		EventList::StartMainGameEvent().Unsubscribe("ResetSwarmClumpCount");
		EventList::RestartMainGameEvent().Unsubscribe("ResetSwarmClumpCount");

		EventList::StartMainGameEvent().Unsubscribe("ResetSwarmEnemyActiveTracker");
		EventList::RestartMainGameEvent().Unsubscribe("ResetSwarmEnemyActiveTracker");

}


//void FLEnemyManager::Update()
//{
//
//	FLNavigationMesh* navMesh = GetParent()->Get<FLNavigationMesh>();
//
//	if (mTimer > 0)
//	{
//		mTimer -= Time::DeltaTime();
//	}
//
//	if (mTimer <= 0)
//	{
//		auto status = mSensational.wait_for(0ms);
//
//		if (status == std::future_status::ready)
//		{
//			std::function<void(NavNode&)>func = std::bind(&FLNavigationMesh::CalculateIntegrationField, navMesh, std::ref(mDestination));
//			mSensational = std::async(func, std::ref(mDestination));
//		}
//
//		mTimer = 2.0f;
//	}
//}

void FLEnemyManager::Separate(BehaviourEnemyPtr enemy)
{

	vector2D target;
	int total = 0;
	for (auto other : mActiveEnemies)
	{
		if (enemy->ID() != other->ID())
		{

			Transform& transform = enemy->ParentHas<Transform>();
			Transform& otherTransform = other->ParentHas<Transform>();

			vector2D& pos = transform.Translation();
			vector2D& otherPos = otherTransform.Translation();

			vector2D diff = pos - otherPos;

			float dist = diff.Length();


			if (dist < enemy->mAttackingRange / 4)
			{
				diff.Scale(1 / (dist));

				target += diff;

				++total;
			}


		}

	}

	Physics& physics = enemy->ParentHas<Physics>();
	vector2D& velocity = physics.Velocity();

	if (total == 0) return;

	float scale = 1.0f / total;
	target.Scale(scale);

	target.Scale(enemy->mSpeed);

	vector2D force = target - velocity;

	force.Scale(mSeparationCoeff * 75);

	physics.AddImpulse(force);
}

void FLEnemyManager::SeparateSwarm(BehaviourEnemyPtr enemy)
{

	Physics& physics = enemy->ParentHas<Physics>();
	vector2D& velocity = physics.Velocity();

	if (enemy->mTotalFriends == 0) return;

	float scale = 1.0f / enemy->mTotalFriends;
	enemy->mTargetFriend.Scale(scale);

	enemy->mTargetFriend.Scale(enemy->mSpeed);


	vector2D force = enemy->mTargetFriend - velocity;

	force.Scale(mSeparationCoeff * 1000);
	force._x = std::clamp(force._x, -50000.0f, 50000.0f);
	force._y = std::clamp(force._y, -50000.0f, 50000.0f);
	physics.AddImpulse(force);

	//vector2D force = enemy->mTargetFriend - velocity;

	//force.Scale(mSeparationCoeff * 75);

	//physics.AddImpulse(force);
}

bool FLEnemyManager::HasEnemy(BehaviourEnemyPtr enemy)
{
	auto itr = std::find(mActiveEnemies.begin(), mActiveEnemies.end(), enemy);

	if (itr != mActiveEnemies.end())
	{
		return true;
	}

	return false;
}

void FLEnemyManager::AddEnemy(BehaviourEnemyPtr enemy)
{
	if (!HasEnemy(enemy))
	{
		mActiveEnemies.push_back(enemy);
	}
}

void FLEnemyManager::RemoveEnemy(BehaviourEnemyPtr enemy)
{
	if (HasEnemy(enemy))
	{
		auto itr = std::find(mActiveEnemies.begin(), mActiveEnemies.end(), enemy);
		int index = itr - mActiveEnemies.begin();

		mActiveEnemies.erase(mActiveEnemies.begin() + index);
	}
}

std::vector<BehaviourEnemyPtr> FLEnemyManager::EnemyList() const
{
	return mActiveEnemies;
}

void FLEnemyManager::CheckAlliyAproachPlan(BehaviourEnemyPtr _enemy)
{
	int size = mActiveEnemies.size();

	float percent = size * 0.2f;

	int count = 0;
	int flankcount = 0;
	for (auto enemy : mActiveEnemies)
	{
		if (enemy != _enemy)
		{

			if (enemy->mPlan == EnemyPlan::FrontalAssault)
			{
				++count;
			}
			else
			{
				++flankcount;
			}
		}
	}

	if (flankcount < percent)
	{
		if (count > percent)
		{
			_enemy->mPlan = EnemyPlan::FlankingManeuver;
			_enemy->mFlankPlayer = true;
		}
	}
}

void FLEnemyManager::RemoveReservedPoints(std::unordered_map<int, NavNode>& points)
{
	for (auto& node : points)
	{
		mFlankPoints.erase(node.second);
	}
}

void FLEnemyManager::RemoveReservedHidingPoints()
{
	if (!mInitiateBigLazerProtocol)
	{
		mReservedPointItr = 0;
		mReservedPoints.clear();
	}
}

void FLEnemyManager::UpdateFlowField(NavNode& destination)
{
	FLNavigationMesh* navMesh = GetParent()->Get<FLNavigationMesh>();
	navMesh->SetFlowFieldDestination(destination);
	//navMesh->CalculateIntegrationField(destination);
}

std::unordered_map<int, NavNode> FLEnemyManager::CalculateFlankPath(BehaviourEnemyPtr enemy, EntityID playerID)
{
	FLNavigationMesh* navMesh = GetParent()->Get<FLNavigationMesh>();

	ColliderEnvironment& playerPos = enemy->ParentHas<ColliderEnvironment>(playerID);
	ColliderEnvironment& enemyPos = enemy->ParentHas<ColliderEnvironment>();

	std::unordered_map<NavNode, NavNode>& grid = navMesh->GridLocation().Data();

	NavNode player = navMesh->Grid().WorldToGrid(playerPos.Translation().glm(), playerPos.Scale().glm());

	std::unordered_map<int, NavNode> FlankPoints;

	if (navMesh->Grid().NodeInGrid(player))
	{

		player = navMesh->Grid().GridLocation(player);

		NavNode target = navMesh->Grid().WorldToGrid(enemyPos.Translation().glm(), enemyPos.Scale().glm());

		if (navMesh->Grid().NodeInGrid(target))
		{
			target = navMesh->Grid().GridLocation(target);


			//To flank the enemy, the algorithm does the following :
			//  1. find a navmesh vector(A) closest to the player. this vector needs to be able to raycast to the player, but not the target
			//	2. find a navmesh vector(B) closest to the target. this vector needs to be able to raycast to the target, but not the player
			//	3. find a navmesh vector(C) that can't raycast to either player nor target, but can raycast to vector A and B
			//	4. calculate path in this order : player->A->B->C->target
			for (auto& node : grid)
			{
				if (!node.second.isObstacle)
				{
					if (!mFlankPoints.contains(node.second))
					{
						vector2D n(node.second.x, node.second.y);
						vector2D p(player.x, player.y);
						vector2D t(target.x, target.y);

						vector2D dist;

						if (navMesh->LineOfSight(node.second, player) && !navMesh->LineOfSight(node.second, target))
						{
							dist = t - n;
							float len = dist.Length();
							if (len < 15)
							{
								mFlankPoints.emplace(node.second, node.second);
								FlankPoints.emplace(2, node.second);
							}
						}
						if (!navMesh->LineOfSight(node.second, player) && navMesh->LineOfSight(node.second, target))
						{
							dist = p - n;
							float len = dist.Length();
							if (len < 15)
							{
								mFlankPoints.emplace(node.second, node.second);

								FlankPoints.emplace(0, node.second);
							}
						}

						if (FlankPoints.count(0) && FlankPoints.count(2))
						{
							break;
						}
					}
				}
			}


			NavNode dst = FlankPoints[2] - FlankPoints[0];

			vector2D dist = vector2D((float)dst.x, (float)dst.y);


			int len = dist.Length();


			for (int i = -(len); i <= (len); i++)
			{
				for (int j = -(len); j <= (len); j++)
				{
					NavNode dest(FlankPoints[2].x + i, FlankPoints[2].y + j);
					int k = -i;
					int l = -j;
					NavNode dest2(FlankPoints[0].x + k, FlankPoints[0].y + l);
					
					if (navMesh->Grid().NodeInGrid(dest) && navMesh->Grid().NodeInGrid(dest2))
					{
						dest = navMesh->Grid().GridLocation(dest);
						dest2 = navMesh->Grid().GridLocation(dest2);

						if (!dest.isObstacle && !dest2.isObstacle)
						{
							if (!navMesh->LineOfSight(dest, player) && !navMesh->LineOfSight(dest, target) &&
								!navMesh->LineOfSight(dest2, player) && !navMesh->LineOfSight(dest2, target))
							{
								if (dest == dest2)
								{
									mFlankPoints.emplace(dest, dest);
									FlankPoints.emplace(1, dest);
									return FlankPoints;
								}
							}
						}
					}
				}
			}

			//for (auto node : grid)
			//{
			//	if (!mFlankPoints.contains(node.second))
			//	{
			//		if (!navMesh->LineOfSight(node.second, player) && !navMesh->LineOfSight(node.second, target) &&
			//			navMesh->LineOfSight(node.second, FlankPoints[0]) && navMesh->LineOfSight(node.second, FlankPoints[2]))
			//		{
			//			mFlankPoints.emplace(node.second, node.second);
			//			FlankPoints.emplace(1, node.second);
			//			break;
			//		}
			//	}
			//}
		}
	}




	return FlankPoints;
}

NavNode FLEnemyManager::FindValidCover()
{
	//bool found = false;
	// = Random::RangeInt(0, mHidingSpots.size() - 1);
	//while ()
	//{

	//	if (!mReservedPoints.contains(no))
	//	{
	//		mReservedPoints.emplace(node, node);
	//		return node;
	//	}


	//}

	if (mReservedPointItr >= mHidingSpots.size())
	{
		mReservedPointItr = 0;
	}

	NavNode node = mHidingSpots[mReservedPointItr];
	++mReservedPointItr;
	return node;
}

void FLEnemyManager::CalculateHidingSpots()
{
	FLNavigationMesh* navMesh = GetParent()->Get<FLNavigationMesh>();
	if (mBoss)
	{
		ColliderEnvironment& enemyPos = mBoss->ParentHas<ColliderEnvironment>();
		NavNode bossPos = navMesh->Grid().WorldToGrid(enemyPos.Translation().glm(), enemyPos.Scale().glm());

		if (navMesh->Grid().NodeInGrid(bossPos))
		{
			NodeList neighbors = navMesh->Grid().BossAdjacentNodes(bossPos);

			for (auto& node : navMesh->GridLocation().Data())
			{
				bool found = false;
				for (auto& neighbor : neighbors)
				{
					vector2D pos(node.second.x, node.second.y);
					vector2D end(neighbor.x, neighbor.y);
					vector2D dist = pos - end;
					if (!node.second.isObstacle)
					{
						if (!navMesh->GridLocation().LazerLineOfSight(node.second, neighbor))
						{
							if (dist.Length() <= 20)
							{
								found = true;
							}
						}
					}
				}

				if(found)
					mHidingSpots.push_back(node.second);
			}
		}
	}
}

void FLEnemyManager::AddBoss(BehaviourBossPtr boss)
{
	if (mBoss == nullptr || mBoss != boss)
	{
		mBoss = boss;
	}
}

void FLEnemyManager::RemoveBoss()
{
	mBoss = nullptr;
}

void FLEnemyManager::EnemyIdealRange(BehaviourEnemyPtr enemy, EntityID player)
{
	vector2D target;
	int total = 0;


	Transform& transform = enemy->ParentHas<Transform>();
	Transform& otherTransform = enemy->ParentHas<Transform>(player);

	vector2D& pos = transform.Translation();
	vector2D& otherPos = otherTransform.Translation();

	vector2D diff = pos - otherPos;

	float dist = diff.Length();


	if (dist < enemy->mAttackingRange)
	{
		diff.Scale(1 / (dist));

		target += diff;

		++total;
	}


	Physics& physics = enemy->ParentHas<Physics>();
	vector2D& velocity = physics.Velocity();

	if (total == 0) return;

	float scale = 1.0f / total;
	target.Scale(scale);

	target.Scale(enemy->mSpeed);

	vector2D force = target - velocity;

	force.Scale(mSeparationCoeff * 125.0f);

	physics.AddImpulse(force);
}

BehaviourBossPtr FLEnemyManager::GetBoss()
{
	return mBoss;
}

void FLEnemyManager::SetCoverFlag(bool flag)
{
	mInitiateBigLazerProtocol = flag;
}

bool FLEnemyManager::GetLazerProtocolStatus()
{
	return mInitiateBigLazerProtocol;
}

void FLEnemyManager::Separate()
{
	ResetData();

	for (auto enemy1 = mActiveEnemies.begin(); enemy1 != mActiveEnemies.end(); ++enemy1)
	{
		for (auto enemy2 = std::next(enemy1, 1); enemy2 != mActiveEnemies.end(); ++enemy2)
		{
			if ((*enemy1)->ID() != (*enemy2)->ID())
			{
				BehaviourEnemyPtr enemy = (*enemy1);
				BehaviourEnemyPtr other = (*enemy2);

				Transform& transform = enemy->ParentHas<Transform>();
				Transform& otherTransform = other->ParentHas<Transform>();

				vector2D& pos = transform.Translation();
				vector2D& otherPos = otherTransform.Translation();

				vector2D diff = pos - otherPos;

				float dist = diff.Length();


				if (dist < enemy->mAttackingRange / 4)
				{
					diff.Scale(1 / (dist));

					enemy->TargetFriend() += diff;
					other->TargetFriend() += diff;

					enemy->IncrementTotal();
					other->IncrementTotal();
				}

				// Swarm enemy grouping check
				if (enemy->ComponentExists<Tag>() && other->ComponentExists<Tag>()) // If enemies are both swarm enemies
				{
					Tag& enemyTag = enemy->ParentHas<Tag>();
					Tag& otherTag = other->ParentHas<Tag>();

					if (enemyTag.HasTag("Swarm") && otherTag.HasTag("Swarm"))
					{
						if (dist < enemy->mAttackingRange / 3)
						{
							mNumSwarmEnemiesClumped++;
						}
					}

				}

			}

		}
	}


	//int total = 0;
	//for (auto other : mActiveEnemies)
	//{
	//	if (enemy->ID() != other->ID())
	//	{

	//		Transform& transform = enemy->ParentHas<Transform>();
	//		Transform& otherTransform = other->ParentHas<Transform>();

	//		vector2D& pos = transform.Translation();
	//		vector2D& otherPos = otherTransform.Translation();

	//		vector2D diff = pos - otherPos;

	//		float dist = diff.Length();


	//		if (dist < enemy->mAttackingRange / 4)
	//		{
	//			diff.Scale(1 / (dist));

	//			target += diff;

	//			++total;
	//		}

	//		// Swarm enemy grouping check
	//		if (enemy->ComponentExists<Tag>() && other->ComponentExists<Tag>()) // If enemies are both swarm enemies
	//		{
	//			Tag& enemyTag = enemy->ParentHas<Tag>();
	//			Tag& otherTag = other->ParentHas<Tag>();

	//			if (enemyTag.HasTag("Swarm") && otherTag.HasTag("Swarm"))
	//			{
	//				if (dist < enemy->mAttackingRange / 3)
	//				{
	//					mNumSwarmEnemiesClumped++;
	//				}
	//			}

	//		}


	//	}

	//}
}

void FLEnemyManager::ResetData()
{
	for (auto other : mActiveEnemies)
	{
		other->ResetTotal();
		other->TargetFriend().Set(0, 0);
	}
}

//void FLEnemyManager::UpdateSwarmEnemyIdleSFX()
//{
//	if (mNumSwarmEnemies == 0 && mLastNumSwarmEnemies != 0) // If there are no swarm enemies
//	{
//		FLSound::PostEvent("STOP_" + mSfxSwarmEnemyIdle_Handle); // Stops idle
//	}
//
//	if (mNumSwarmEnemies > 1 && mLastNumSwarmEnemies <= 0) // If swarm enemies
//	{
//		FLSound::PostEvent("PLAY_" + mSfxSwarmEnemyIdle_Handle); // Plays idle
//	}
//
//	mLastNumSwarmEnemies = mNumSwarmEnemies;
//}
