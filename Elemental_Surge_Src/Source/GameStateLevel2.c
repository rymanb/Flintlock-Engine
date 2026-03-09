//------------------------------------------------------------------------------
//
// File Name:	GameStateLevel2.c
// Author(s):	Cyrus Bozorgzad (cyrus.bozorgzad)
// Project:		Project 2
// Course:		CS230S22
//
// Copyright © 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "GameStateManager.h"
#include "GameStateLevel2.h"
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





float loadTime = 1.0f;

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
void GameStateLevel2Load()
{
	EnemyCreate(&enemy, "Assets/enemy/enemy.png");
	PlayerCreate(&player);
	Enemy_GoombaCreate(&goomba);
	LightningCreate();
	//elementLoad();

	MapManagerLoad(&map, "king");
}

// Initialize the memory associated with the Stub game state.
void GameStateLevel2Init()
{
	
	PlayerInit(&player);
	elementInit();
	CollisionInit(player.playerObject);
	CollisionInit(enemy.enemyObject);
	EnemyInit(&enemy, "Enemy");
	Enemy_GoombaInit(&goomba);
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
	AEGfxSetBlendMode(AE_GFX_BM_BLEND);
}

// Update the Stub game state.
// Params:
//	 dt = Change in time (in seconds) since the last game loop.
void GameStateLevel2Update(float dt)
{	
	ElementsUpdate(&player, dt);

	playerMovementController(&player, dt);
	//playerAbilitiesController(&player);
//
	//MapManagerUpdate(&map);

	AudioManagerUpdate(audio, dt);

	EnemyDetectionStage(&enemy,&player, dt);

	EnemyDetectionStage(&goomba, &player, dt);

	CollisionUpdate(player.playerObject);
	GameObjectUpdate(player.playerObject, dt);

	CollisionUpdate(enemy.enemyObject);
	GameObjectUpdate(enemy.enemyObject, dt);
	

	CollisionUpdate(goomba.enemyObject);
	GameObjectUpdate(goomba.enemyObject, dt);
	

	playerManaUpdate(&player);
	playerHealthUpdate(player.playerObject);


	//LightningUpdate(dt);
	


	if (map.tile)
	{
		MapCollisionCheck(player.playerObject, &map);
		EnvironnementCollisionResolve(player.playerObject);

		MapCollisionCheck(enemy.enemyObject, &map);
		EnvironnementCollisionResolve(enemy.enemyObject);

		MapCollisionCheck(goomba.enemyObject, &map);
		EnvironnementCollisionResolve(goomba.enemyObject);
	}


	AbilitiesCollisionResolve(GetLightningGameObject(), enemy.enemyObject);
	AbilitiesCollisionResolve(GetLightningGameObject(), goomba.enemyObject);
	
	//AbilitiesCollisionResolve(GetBulletGameObject(&), enemy.enemyObject);
	//AbilitiesCollisionResolve(GetBulletGameObject(), goomba.enemyObject);



	MapManagerDrawBackground(&map, player.playerObject, camera);
	//MapManagerDrawForeground(&map, camera);

	//ElementsDraw(player.playerObject, NULL);
	GameObjectDraw(player.playerObject, NULL);

	GameObjectDraw(enemy.enemyObject, NULL);

	GameObjectDraw(goomba.enemyObject, NULL);

	//BulletManagerDraw(&player.bullet,camera);

	//LightningDraw(NULL);

	drawMana(GameObjectGetMana(player.playerObject));
	drawHearts(GameObjectGetLives(player.playerObject), GameObjectGetMaxLives(player.playerObject));


	EnemyCheckIfAlive(&enemy);
	EnemyCheckIfAlive(&goomba);
	
	if (*GameObjectGetLives(player.playerObject) <= 0) {

		GameStateManagerSetNextState(GSGameOver);
		TraceMessage("GO Called");
	}

	if (AEInputCheckTriggered('R'))
		GameStateManagerSetNextState(GsRestart);

	if (AEInputCheckTriggered('5'))
		GameStateManagerSetNextState(GsLevel1);
}

// Free any memory associated with the Stub game state.
void GameStateLevel2Shutdown()
{
	GameObjectFree(&player.playerObject);
	GameObjectFree(&enemy.enemyObject);
	GameObjectFree(&goomba.enemyObject);

	if (audio)
	{
		AudioManagerFree(&audio);
	}

	MapManagerShutdown(&map);
	ElementShutdown();

	PlayerShutdown(&player);
}

// Unload the resources associated with the Stub game state.
void GameStateLevel2Unload()
{
//	MapManagerUnload(&map);
//	ElementsUnload();
//
//	SpriteSourceFree(&enemy.spriteSrc);
//	SpriteSourceFree(&goomba.spriteSrc);
//
//	AEGfxTextureUnload(enemy.texture);
//	AEGfxTextureUnload(goomba.texture);
//
//	AEGfxMeshFree(enemy.vertexList);
//	AEGfxMeshFree(goomba.vertexList);
//
//	PlayerUnload(&player);
}


/*
*	Vector2D mouse = getMouseXY();
	char buffer[64]; sprintf_s(buffer, 64, "x: %f y: %f\n", mouse.x, mouse.y);
	AESysPrintf(buffer);
*/
//Vector2D getMouseXY()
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

//------------------------------------------------------------------------------
// Private Functions:
//------------------------------------------------------------------------------



