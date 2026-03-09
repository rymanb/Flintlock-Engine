//------------------------------------------------------------------------------
//
// Filename: LevelOverseer.c
// Authors : Anthon Reid
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "LevelOverseer.h"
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
#include "BulletManager.h"
#include "GameStateIntro.h"
#include "PropManager.h"
#include "LightingManager.h"
#include "Random.h"
#include "Boss.h"
#include "BossBehaviour.h"
#include "VolumeManager.h"
#include "Particles.h"
#include "WispBehaviour.h"
#include "GameStateMenu.h"
#include "MenuManager.h"
#include "Minimap.h"
#include "ParticleEmitter.h"
#include "ControllerManager.h"
#include <Xinput.h>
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
//------------------------------------------------------------------------------
Player player;
Boss Gabriel;
TransformPtr playerTransform;
Vector2D playerTranslation;

/// <summary>
///  i need the boss to access it so lol im doing some scuffed stuff
/// </summary>
MapPtr PlaceHolderMap;



textManager text;

int updateCount;
float frameTimer = 0;
bool frameCounterOn;

bool paused = 0;
bool minimap = false;

bool godmode = false;
bool hideUI = false;
//------------------------------------------------------------------------------
// Private Function Declarations:
//------------------------------------------------------------------------------
void drawPlayerLighting(MapManager* map, CameraPtr camera);
void getPlayerTransform(); 

//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------

void LevelOverseerLoad(EnemyManager* enemyManager, PropManager* propManager, MapManager* map, const char* mapname, CameraPtr camera)
{
	TextManagerLoad(&text, 1);
	MenuManagerLoad();
	PlayerCreate(&player);
	LightningCreate();
	//elementLoad();
	MapManagerLoad(map, mapname);
	if (level == Level_Boss)
		BossLoad(&Gabriel, map->map);
	Vector2D initLocation = { 0,0 };
	Vector2D initZoom = { 1,1 };
	float rotation = 0;
	CameraCreate(camera, initLocation, initZoom, rotation);
	EnemyManagerLoad(enemyManager, map->map);
	PropsManagerLoad(propManager, map->map);
}

// Initialize the ...
void LevelOverseerInit(EnemyManager* enemyManager, PropManager* propManager, MapManager* map, CameraPtr camera)
{
	frameCounterOn = false;
	Vector2D textTranslation;
	textTranslation.x = 256.0f;
	textTranslation.y = 20.0f;
	VolumeInit();
	
	if (level == Level_Boss)	
		BossInit(&Gabriel, "Boss");

	(enemyManager);
	(propManager);
	(map);
	(camera);

	PlayerObjInit(&player, map->map);

	RainParticleInit();
	CollisionInit(player.playerObject);

	EnemyManagerInit(enemyManager);
	PropManagerInit(propManager);

	LightningInit();

	MenuManagerInit();

	CameraInitFollow(camera,map->map, .04f);
	MapManagerInit(map);


	Vector2D playerloc = *TransformGetTranslation(GameObjectGetTransform(player.playerObject));
	CameraSetLocation(camera, playerloc.x, playerloc.y);

	AEGfxSetBackgroundColor(0.01f, 0.01f, 0.01f);
	AEGfxSetTextureMode(AE_GFX_TM_PRECISE);
	AEGfxSetBlendMode(AE_GFX_BM_NONE);
}

// Update the ...
// Params:
//	 dt = Change in time (in seconds) since the last game loop.

void LevelOverseerUpdate(EnemyManager* enemyManager, PropManager* propManager, MapManager* map, AudioControllerPtr audio, CameraPtr camera, float dt)
{

		PauseGame();

		ControllerManagerUpdate(dt);


		if (AEInputCheckTriggered(VK_RCONTROL))
		{
			frameCounterOn = !frameCounterOn;
		}

		if (AEInputCheckTriggered('I'))
		{
			SystemToggleFullscreen();
		}


		MapUpdateCheckPoint(&player, map->map);

		if (level == Level_Boss)
		{
			CameraBossLevel(camera, map->map, &player, &Gabriel);
		}
		else
		{
			CameraFollowPlayer(camera, map->map, &player);
		}

		
		AudioManagerPlay(audio);
		AudioManagerUpdate(audio, dt);

		VolumeUpdate();

		if (!IsPaused())
		{
			LightingManagerUpdate(map->lightingManager, dt);


			if (level != LEVEL_1)
				RainParticleSpawn();

			//--------------UPDATES--------------------
			ElementsUpdate(&player, dt);
			LightningUpdate(map, dt);
			playerMovementController(&player, dt);

			if (level == Level_Boss)
				BossSetState(&Gabriel, &player, dt);

			if(level != LEVEL_1)
				RainParticleUpdate(dt);
			BulletManagerUpdate(&player.bullet, dt);
			EnemyManagerUpdate(enemyManager, &player, dt);
			PropManagerUpdate(map, propManager, dt);

			CollisionUpdate(player.playerObject);
			if (level == Level_Boss)
				CollisionUpdate(Gabriel.Object);
			PlayerUpdate(map, &player, dt);
			if (level == Level_Boss)
			{
				BossUpdate(&Gabriel, dt);
				BossDeathResolve(&Gabriel, &player, audio, dt);
			}
			playerManaUpdate(&player, camera);
			playerHealthUpdate(player.playerObject, camera);
			if (level != Level_Boss)
			{
				WispTutorialController(&player.wisp, map->map);
			}
			MinimapUpdate(map, &player);
			RainParticleFollowCamera(camera);


			//--------------COLLISIONS--------------------
			MapUpdateDialogueManager(map->map, player.wisp.wispObject);
			BulletManagerCheckMapCollisions(&player.bullet, map);
			MapCollisionCheck(player.playerObject, map);

			if (level == Level_Boss)
			{
				BossCollisionChecks(map, &Gabriel);
			}

			EnvironnementCollisionResolve(player.playerObject);
			if (level == Level_Boss)
			{
				EnvironnementCollisionResolve(Gabriel.Object);
				TransformPtr Gtransform = GameObjectGetTransform(Gabriel.Object);
				Vector2D Gtranslation = *TransformGetTranslation(Gtransform);
				LightingManagerAddSoulFireEntry(map->lightingManager, Gtranslation, 350, .4f, 350, .5);
			}

			EnemyManagerResolveCollisions(enemyManager, &player, map, camera);
			PropManagerCollision(propManager, map->map);



			//--------------DRAW--------------------
			getPlayerTransform();
			MapManagerDrawBackdrop(map, camera);
			
			if (level != LEVEL_1)
				RainParticleDraw(camera);
			
			MapManagerDrawBackground(map, player.playerObject, camera);
			MapManagerDrawForeground(map, player.playerObject, camera);

			PropsManagerDraw(propManager, map, camera);
			drawPlayerLighting(map, camera);
			PlayerDraw(&player, camera, map);
			if (level == Level_Boss)
				BossDraw(&Gabriel, map, camera);
			EnemyManagerDraw(enemyManager, camera, map);
			BulletManagerDraw(&player.bullet, camera);
			LightningDraw(map, camera);
			drawMana(GameObjectGetMana(player.playerObject), NULL);
			drawHearts(GameObjectGetLives(player.playerObject), GameObjectGetMaxLives(player.playerObject), NULL);

			if (minimap && !hideUI)
				MinimapDraw(map, &player, camera);

			//--------------MISC--------------------
			EnemyManagerDeleteDeadEnemies(enemyManager);
			if (frameCounterOn)
			{
				++updateCount;
				frameTimer = AEClamp(frameTimer - dt, 0, 1);
				if (!frameTimer)
				{
					char buffer[FILENAME_MAX] = "";
					sprintf_s(buffer, FILENAME_MAX, "Frames: %d", updateCount);
					TextManagerUpdateText(&text, buffer);
					updateCount = 0;
					frameTimer = 1.0f;
				}
				Vector2D cameraloc = CameraGetLocation(camera);
				TextManagerSetTranslation(&text, cameraloc.x - 600, cameraloc.y + 200);
				TextManagerUpdate(&text, dt);
			}

			MapManagerLightingManagerClearList(map);

			PlaceHolderMap = map->map;

			

			if (AEInputCheckTriggered('0'))
				GameStateManagerSetNextState(GsRestart);

			if (AEInputCheckTriggered(VK_F1))
				GameStateManagerSetNextState(GsIntro);

			if (AEInputCheckTriggered(VK_F2))
			{
				GameStateManagerSetNextState(GsLevel3);
			}

			if (AEInputCheckTriggered(VK_F3))
			{
				GameStateManagerSetNextState(GsLevelCastle);
				//if (FireElement != UNLOCKED)
				//	FireElement = UNLOCKED;
				//if (EarthElement != UNLOCKED)
				//	EarthElement = UNLOCKED;
				//if (LightningElement != UNLOCKED)
				//	LightningElement = UNLOCKED;
			}


			if (AEInputCheckTriggered(VK_F4))
				GameStateManagerSetNextState(GsBossLevel);


			if (AEInputCheckTriggered(VK_F5))
			{
				godmode = !godmode;
				for (int i = 0; i < 20; i++)
				{
					if(!godmode)
						ParticleEmittterSpawn(GameObjectGetParticleEmitter(player.playerObject), ParticleEmitterSpawnJet, ParticleEmitterUpdateReverseGravity, .75f, 1);
					if(godmode)
						ParticleEmittterSpawn(GameObjectGetParticleEmitter(PlayerGetParticle(FIRE)), ParticleEmitterSpawnJet, ParticleEmitterUpdateReverseGravity, .75f, 1);

				}
			}
			

			if (AEInputCheckTriggered(VK_F6))
			{
				giveAllElements();
				for (int i = 0; i < 20; i++)
				{
						ParticleEmittterSpawn(GameObjectGetParticleEmitter(PlayerGetParticle(LIGHTNING)), ParticleEmitterSpawnJet, ParticleEmitterUpdateLerp, .75f, 1);
				}
			}

			if (AEInputCheckTriggered(VK_F7))
			{
				hideUI = !hideUI;
			}



		}
		else
		{
			PauseMenu(dt);
			MenuManagerUpdate(dt);
		}

}

// Shutdown the ...

void LevelOverseerShutdown(EnemyManager* enemyManager, PropManager* propManager, MapManager* map, AudioControllerPtr audio)
{
	UNREFERENCED_PARAMETER(audio);
	PlayerShutdown(&player);
	EnemyManagerShutdown(enemyManager);
	PropManagerShutdown(propManager);
	RainParticleFree();
	MapManagerShutdown(map);
	ElementShutdown();
}

void LevelOverseerUnload(EnemyManager* enemyManager, PropManager* propManager, MapManager* map, CameraPtr camera)
{
	MapManagerUnload(map);
	EnemyManagerUnload(enemyManager);
	PropManagerUnload(propManager);
	PlayerUnload(&player);
	CameraFree(camera);
	MenuManagerUnload();
}


void PauseGame()
{
	if (!paused && 
		(AEInputCheckTriggered(VK_ESCAPE) ||
		 InputGetKeyTriggered(XINPUT_GAMEPAD_START)))
	{
		paused = true;
	}
	else if (paused && 
			(AEInputCheckTriggered(VK_ESCAPE) ||
			 InputGetKeyTriggered(XINPUT_GAMEPAD_START)))
	{
		paused = false;
	}

	if (!paused && 
		(AEInputCheckTriggered(VK_TAB) ||
		InputGetKeyTriggered(XINPUT_GAMEPAD_BACK)))
	{
		minimap = !minimap;
	}




	//if (paused)
	//{
	//	*dt = 0;

	//}
}

bool IsPaused()
{
	return paused;
}

bool InMinimap()
{
	return minimap;
}

void SetPaused(bool UnePetitePause)
{
	paused = UnePetitePause;
}

bool LevelOverseerGetGodMode(void)
{
	return godmode;
}

int LevelOverseerGetLevel(void)
{
	return level;
}

int LevelOverseerHideUI(void)
{
	return hideUI;
}

//------------------------------------------------------------------------------
// Private Functions:
//------------------------------------------------------------------------------

void drawPlayerLighting(MapManager* map, CameraPtr camera)
{
	(camera);
	(map);
	if (getElement() == EARTH)
	{
		
	}
	else
	{

	}
}

void getPlayerTransform()
{
	playerTransform = GameObjectGetTransform(player.playerObject);
	playerTranslation = *TransformGetTranslation(playerTransform);
}

MapPtr getMapPtr()
{
	return PlaceHolderMap;
}



