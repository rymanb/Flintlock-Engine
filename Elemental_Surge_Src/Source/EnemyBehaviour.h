//------------------------------------------------------------------------------
//
// Filename: EnemyBehaviour.h
// Authors : Anthon Reid
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

#pragma once

//------------------------------------------------------------------------------
// Include Files:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------

#ifdef __cplusplus
extern "C" {
	/* Assume C declarations for C++ */
#endif

//------------------------------------------------------------------------------
// Forward References:
//------------------------------------------------------------------------------
	typedef struct  Player Player;

//------------------------------------------------------------------------------
// Public Constants:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Structures:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Variables:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------

	void EnemyDetectionResolve(Enemy* enemy, Player* player, Behaviour newBehaviour);
	bool EnemyDetectionCheck(Enemy* enemy, GameObjectPtr obj);
	void EnemyDetectionStage(Enemy* enemy, Player* player, float);
	void CheckEnemyNextCollision(Enemy* enemy, GameObjectPtr tile);
	void AlertStatus(Enemy* enemy, Player* player, EnemyAlertStatus newStatus, float dt);
	void EnemySpecialActionController(Enemy* enemy, Player* player);


//------------------------------------------------------------------------------

#ifdef __cplusplus
}                       /* End of extern "C" { */
#endif

