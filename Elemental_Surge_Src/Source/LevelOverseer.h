//------------------------------------------------------------------------------
//
// Filename: LevelOverseer.h
// Authors : Anthon Reid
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
	typedef struct EnemyManager EnemyManager;
	typedef struct MapManager MapManager;
	typedef struct Map* MapPtr;
	typedef struct PropManager PropManager;
	typedef struct AudioController* AudioControllerPtr;
	typedef struct Camera* CameraPtr;
	typedef struct Transform* TransformPtr;

//------------------------------------------------------------------------------
// Public Constants:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Structures:
//------------------------------------------------------------------------------
	typedef enum Level
	{
		MENU,
		INTRO,
		LEVEL_1,
		lEVEL_2,
		Level_Castle,
		Level_Boss,
		LEVELS
	}Level;
//------------------------------------------------------------------------------
// Public Variables:
//------------------------------------------------------------------------------
	Level level;
//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------

	void LevelOverseerLoad(EnemyManager* enemyManager, PropManager* ,MapManager* map, const char* mapname, CameraPtr camera);
	void LevelOverseerInit(EnemyManager* enemyManager, PropManager* ,MapManager* map, CameraPtr camera);
	void LevelOverseerUpdate(EnemyManager* enemyManager, PropManager* ,MapManager* map, AudioControllerPtr audio, CameraPtr camera, float dt);
	void LevelOverseerUnload(EnemyManager* enemyManager, PropManager* ,MapManager* map, CameraPtr camera);
	void LevelOverseerShutdown(EnemyManager* enemyManager, PropManager* ,MapManager* map, AudioControllerPtr audio);

	bool IsPaused();
	void PauseGame();
	void SetPaused(bool UnePetitePause);
	MapPtr getMapPtr();
	bool InMinimap();

	bool LevelOverseerGetGodMode(void);
	int LevelOverseerGetLevel(void);
	int LevelOverseerHideUI(void);

//------------------------------------------------------------------------------

#ifdef __cplusplus
}                       /* End of extern "C" { */
#endif

