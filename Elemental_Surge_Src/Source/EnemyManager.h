//------------------------------------------------------------------------------
//
// Filename: EnemyManager.h
// Authors : Cyrus Bozorgzad
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

#pragma once

//------------------------------------------------------------------------------
// Include Files:
//------------------------------------------------------------------------------
#include "Vector2D.h"
//------------------------------------------------------------------------------

#ifdef __cplusplus
extern "C" {
	/* Assume C declarations for C++ */
#endif

//------------------------------------------------------------------------------
// Forward References:
//------------------------------------------------------------------------------
	typedef struct GameObject GameObject, * GameObjectPtr;
	typedef struct Enemy* EnemyPtr;
	typedef struct Player Player;
	typedef struct MapManager MapManager;
	typedef struct Map* MapPtr;
	typedef struct Vector2D Vector2D;
	typedef struct Camera* CameraPtr;
	typedef struct Player Player;
//------------------------------------------------------------------------------
// Public Constants:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Structures:
//------------------------------------------------------------------------------
	typedef struct EnemyManager
	{
		EnemyPtr* enemyArr;
		EnemyPtr currEnemy;
		Vector2D* spawnLoc;
		int count;
	}EnemyManager;
//------------------------------------------------------------------------------
// Public Variables:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------

	void EnemyManagerUnload(EnemyManager* enemyManager);
	void EnemyManagerShutdown(EnemyManager* enemyManager);
	void EnemyManagerUpdate(EnemyManager* enemyManager, Player* player, float dt);
	void EnemyManagerDraw(EnemyManager* enemyManager, CameraPtr camera, MapManager* map);
	void EnemyManagerInit(EnemyManager* enemyManager);
	void EnemyManagerLoad(EnemyManager* enemyManager, MapPtr map);
	void EnemyManagerDeleteDeadEnemies(EnemyManager* enemyManager);
	void EnemyManagerResolveCollisions(EnemyManager* enemyManager, Player* player, MapManager* map, CameraPtr camera);




//------------------------------------------------------------------------------

#ifdef __cplusplus
}                       /* End of extern "C" { */
#endif

