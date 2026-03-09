//------------------------------------------------------------------------------
//
// File Name:	GameStateLevel1.c
// Author(s):	Cyrus Bozorgzad (cyrus.bozorgzad)
// Project:		Project 2
// Course:		CS230S22
//
// Copyright © 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "GameStateManager.h"
#include "GameStateLevel1.h"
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
#include "EnemyManager.h"
#include "Camera.h"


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
static int numLives1 = 0;





EnemyManager enemyManager;
MapManager map;
Enemy enemy;
Enemy goomba;
Player player;
AudioControllerPtr audio;
CameraPtr camera;

//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Private Function Declarations:

//Vector2D getMouseXY();
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------

// Load the resources associated with the Stub game state.
void GameStateLevel1Load()
{
	PlayerCreate(&player);
	LightningCreate();
	//elementLoad();
	MapManagerLoad(&map, "castle");
	EnemyManagerLoad(&enemyManager, map.map);
}

// Initialize the memory associated with the Stub game state.
void GameStateLevel1Init()
{
	
	PlayerInit(&player);
	elementInit();
	CollisionInit(player.playerObject);
	CollisionInit(enemy.enemyObject);
	EnemyManagerInit(&enemyManager);

	LightningInit();

	if (!audio)
	{
		audio = AudioManagerCreate();
	}

	AudioManagerSetSound(audio, "Level 1 Music", "Assets/Music/LVL_Music.mp3", BackgroundMusic);
	//AudioManagerPlay(audio);


	HealthInitPlayer();
	ManaInit();
	
	
	MapManagerInit(&map);

	AEGfxSetBackgroundColor(0.0f, 0.0f, 0.0f);
	AEGfxSetTextureMode(AE_GFX_TM_PRECISE);
	AEGfxSetBlendMode(AE_GFX_BM_BLEND);
}

// Update the Stub game state.
// Params:
//	 dt = Change in time (in seconds) since the last game loop.
void GameStateLevel1Update(float dt)
{	
	ElementsUpdate(&player, dt);
	
	playerMovementController(&player, dt);
	///playerAbilitiesController(&player);

	AudioManagerUpdate(audio, dt);

	
	CollisionUpdate(player.playerObject);
	GameObjectUpdate(player.playerObject, dt);
	
	EnemyManagerUpdate(&enemyManager, &player, dt);

	playerManaUpdate(&player);
	playerHealthUpdate(player.playerObject);


	//LightningUpdate(dt);
	



	if (map.tile)
	{
		MapCollisionCheck(player.playerObject, &map);
		EnvironnementCollisionResolve(player.playerObject);
		//EnemyManagerResolveCollisions(&enemyManager, &map, camera);
	}

	
	AbilitiesCollisionResolve(GetLightningGameObject(), enemy.enemyObject);
	AbilitiesCollisionResolve(GetLightningGameObject(), goomba.enemyObject);
	
	//AbilitiesCollisionResolve(GetBulletGameObject(), enemy.enemyObject);
	//AbilitiesCollisionResolve(GetBulletGameObject(), goomba.enemyObject);

	MapManagerDrawBackground(&map, player.playerObject, camera);
	//MapManagerDrawForeground(&map, camera);

	//ElementsDraw(player.playerObject, NULL);
	GameObjectDraw(player.playerObject, NULL);

	//EnemyManagerDraw(&enemyManager, camera);

	//BulletManagerDraw(camera);

	//LightningDraw(camera);

	drawMana(GameObjectGetMana(player.playerObject));
	drawHearts(GameObjectGetLives(player.playerObject), GameObjectGetMaxLives(player.playerObject));
	
	EnemyManagerDeleteDeadEnemies(&enemyManager);
	HealthPtr lives = GameObjectGetLives(player.playerObject);
	if (lives) {
		if (*lives <= 0)
		{
			GameStateManagerSetNextState(GSGameOver);
			TraceMessage("GO Called");
		}
	}

	if (AEInputCheckTriggered('R'))
		GameStateManagerSetNextState(GsRestart);

	if (AEInputCheckTriggered('6'))
		GameStateManagerSetNextState(GsLevel2);
}

// Free any memory associated with the Stub game state.
void GameStateLevel1Shutdown()
{
	GameObjectFree(&player.playerObject);
	EnemyManagerShutdown(&enemyManager);

	if (audio)
	{
		AudioManagerFree(&audio);
	}

	MapManagerShutdown(&map);
	//ElementShutdown();
	PlayerShutdown(&player);
}

// Unload the resources associated with the Stub game state.
void GameStateLevel1Unload()
{
	MapManagerUnload(&map);
	//ElementsUnload();

	PlayerUnload(&player);
	
	EnemyManagerUnload(&enemyManager);
}

//------------------------------------------------------------------------------
// Private Functions:
//------------------------------------------------------------------------------

/*
*	Vector2D mouse = getMouseXY();
	char buffer[64]; sprintf_s(buffer, 64, "x: %f y: %f\n", mouse.x, mouse.y);
	AESysPrintf(buffer);
*/
//static Vector2D getMouseXY()
//{
//	Vector2D mouse;
//	signed long mouseX, mouseY;
//	float mouseInWorldX, mouseInWorldY;
//	AEInputGetCursorPosition(&mouseX, &mouseY);
//	AEGfxConvertScreenCoordinatesToWorld((float)mouseX, (float)mouseY, &mouseInWorldX, &mouseInWorldY);
//	mouse.x = mouseInWorldX;
//	mouse.y = mouseInWorldY;
//
//	return mouse;
//}


