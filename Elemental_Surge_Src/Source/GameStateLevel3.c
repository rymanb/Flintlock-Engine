//------------------------------------------------------------------------------
//
// Filename: GameStateLevel3.c
// Authors : Cyrus Bozorgzad
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "GameStateManager.h"
#include "GameStateLevel3.h"
#include "Trace.h"
#include "Stream.h"
#include "Vector2D.h"
#include "AEEngine.h"
#include "Sprite.h"
#include "Mesh.h"
#include "SpriteSource.h"
#include "GameObject.h"
#include "GameObjectFactory.h"
#include "Physics.h"
#include "Transform.h"
#include "MapGenerator.h"
#include "player.h"
#include "elements.h"
#include "Collision.h"
#include "Map.h"
#include "System.h"
#include "Enemy.h"
#include "Health.h"
#include "Bullet.h"
#include "BulletManager.h"
#include "Mana.h"
#include "Enemy_Goomba.h"
#include "LightningManager.h"
#include "AudioManager.h"
#include "MapManager.h"
#include "EnemyBehaviour.h"
#include "LevelOverseer.h"
#include "EnemyManager.h"
#include "Camera.h"
#include "PropManager.h"
#include "BGMusic.h"

//------------------------------------------------------------------------------
// Private Constants:

//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Private Structures:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Variables:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Private Variables:

MapManager map;
EnemyManager enemyManager;
PropManager propManager;
AudioControllerPtr audio;
Camera camera;


//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Private Function Declarations:

//Vector2D getMouseXY();
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------

// Load the resources associated with the Stub game state.
void GameStateLevel3Load()
{
	LevelOverseerLoad(&enemyManager,&propManager, &map, "Level1", &camera);
}

// Initialize the memory associated with the Stub game state.
void GameStateLevel3Init()
{
	level = LEVEL_1;

	if (!audio)
	{
		BGMusicInit(&audio, "Level", "LevelLoop");

		AudioManagerInitAdvanced(audio, NOLOOP, LOOP);
	}


	LevelOverseerInit(&enemyManager, &propManager, &map, &camera);
}

// Update the Stub game state.
// Params:
//	 dt = Change in time (in seconds) since the last game loop.
void GameStateLevel3Update(float dt)
{

	LevelOverseerUpdate(&enemyManager, &propManager, &map, audio, &camera, dt);


}

// Free any memory associated with the Stub game state.
void GameStateLevel3Shutdown()
{
	LevelOverseerShutdown(&enemyManager, &propManager, &map, audio);

}

// Unload the resources associated with the Stub game state.
void GameStateLevel3Unload()
{
	LevelOverseerUnload(&enemyManager, &propManager, &map, &camera);


	if (audio)
	{
		AudioManagerFree(&audio);
	}
}

//------------------------------------------------------------------------------
// Private Functions:
//------------------------------------------------------------------------------



