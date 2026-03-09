//------------------------------------------------------------------------------
//
// File Name:	FLEnemyManager.h
// Author(s):	Anthon Ried
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "Core.h"
#include "Module.h"
#include <vector>
#include <unordered_map>
#include "NodeBase.h"
#include "ThreadPool.h"
#include <future>

typedef class BehaviourEnemy* BehaviourEnemyPtr;
typedef class BehaviourBoss* BehaviourBossPtr;
using EntityID = uint32_t;

// For swarm enemy idle sfx
// Find a  place to initailly play it
// Keep track of how many there are
// when there are no swarm enemies, stop


// Stub Class
class FL_API FLEnemyManager : public Module
{
public:
	enum class EnemyEnum // Used to tell the enemy defeated event which enemy type was killed
	{
		Swarm = 0,
		Melee = 1,
		Ranged = 2
	};
	void Init() override;
	void Update() override;
	void Shutdown() override;

	void Separate(BehaviourEnemyPtr enemy);
	void SeparateSwarm(BehaviourEnemyPtr enemy);

	bool HasEnemy(BehaviourEnemyPtr enemy);

	void AddEnemy(BehaviourEnemyPtr enemy);

	void RemoveEnemy(BehaviourEnemyPtr enemy);

	std::vector<BehaviourEnemyPtr> EnemyList() const;

	void CheckAlliyAproachPlan(BehaviourEnemyPtr enemy);

	void RemoveReservedPoints(std::unordered_map<int, NavNode>& points);
	void RemoveReservedHidingPoints();

	void UpdateFlowField(NavNode& destination);

	std::unordered_map<int, NavNode> CalculateFlankPath(BehaviourEnemyPtr enemy, EntityID player);

	// Resetting variables
	void ResetSwarmClumpCount(int placeholder) { mNumSwarmEnemiesClumped = 0; }

	NavNode FindValidCover();

	void CalculateHidingSpots();

	void AddBoss(BehaviourBossPtr boss);
	void RemoveBoss();

	void EnemyIdealRange(BehaviourEnemyPtr enemy, EntityID player);

	BehaviourBossPtr GetBoss();

	void SetCoverFlag(bool flag);

	bool GetLazerProtocolStatus();

	void ResetSwarmEnemyActiveTracker(int placeholder) { mSwarmEnemiesActive = false; }


	void CollisionAvoidance(int placeholder) { mSwarmEnemiesActive = false; }

	//void DecreaseSwarmEnemyCount() { mNumSwarmEnemies--; }

	//void ResetSwarmEnemyCount(int placeholder) { mNumSwarmEnemies = 0; }

	static std::string_view Name() { return "FLEnemyManager"; }
private:
	//// helper functions
	//void UpdateSwarmEnemyIdleSFX();
	void Separate();
	void ResetData();

	std::vector<BehaviourEnemyPtr> mActiveEnemies;

	std::unordered_map<NavNode, NavNode> mFlankPoints;
	std::unordered_map<NavNode, NavNode> mReservedPoints;

	std::vector<NavNode> mHidingSpots;

	BehaviourBossPtr mBoss;

	float mSeparationCoeff = 0.15f;

	float mFlowFieldTimer;

	int mNumSwarmEnemiesClumped;

	int mNumSwarmEnemies;

	int mLastNumSwarmEnemies;

	bool mSwarmEnemiesActive = false;

	// RILEY NOTE: Make these wwise names read from a file in audio
	std::string mSfxSwarmEnemyIdle_Handle = "ENE_SWARM_IDLE";

	std::string mRtpcSwarmEnemyIdle = "ENEMY_SWARM_SIZE";

	bool mInitiateBigLazerProtocol;

	bool mHidingPointsCalculated;

	int mReservedPointItr;
};