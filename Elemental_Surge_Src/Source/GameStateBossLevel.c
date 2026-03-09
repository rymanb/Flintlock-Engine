//------------------------------------------------------------------------------
//
// Filename: GameStateBossLevel.c
// Authors : Cyrus Bozorgzad
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "GameStateManager.h"
#include "GameStateBossLevel.h"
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
#include "BGMusic.h"
#include "PropManager.h"
#include "Boss.h"
#include "BossBehaviour.h"
#include "LightingManager.h"	
#include "MenuManager.h"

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


TransformPtr windowScalingTransform1;
Vector2D windowScale1 = { 1.35f,1.35f };
textManager kingTitle;
float changeScale1;
int updateCount1;
float frameTimer1 = 0;
bool frameCounterOn1;

TransformPtr playerTransform;
Vector2D playerTranslation;
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Private Function Declarations:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------

// Load the resources associated with the Stub game state.
void GameStateBossLevelLoad()
{
	level = Level_Boss;
	LevelOverseerLoad(&enemyManager,&propManager, &map, "BossLevel", &camera);
	TextManagerLoad(&kingTitle, WHITE);
}

// Initialize the memory associated with the Stub game state.
void GameStateBossLevelInit()
{

	level = Level_Boss;

	//AudioManagerSetSound(audio, "Assets/Music/Boss_LVL_Music.mp3", BGM);

	//AudioManagerInit(audio, LOOP);

	if (!audio)
	{
		BGMusicInit(&audio, "Boss", "BossLoop");

		AudioManagerInitAdvanced(audio, NOLOOP, LOOP);
	}



	LevelOverseerInit(&enemyManager, &propManager, &map, &camera);

	TextManagerInit(&kingTitle, "Text");

	Vector2D scale;
	Vector2DSet(&scale, 20, 20);
	TransformSetScale(GameObjectGetTransform(kingTitle.object), &scale);
	TextManagerSetTranslation(&kingTitle, 100, 350);
}

// Update the Stub game state.
// Params:
//	 dt = Change in time (in seconds) since the last game loop.
void GameStateBossLevelUpdate(float dt)
{
	level = Level_Boss;
	LevelOverseerUpdate(NULL, &propManager, &map, audio, &camera, dt);
	if (!IsPaused())
	{
		Vector2D windims = getWindowDimensions();


		TextManagerUpdateText(&kingTitle, "Gabriel: The Soul King");
		TextManagerSetTranslation(&kingTitle, (windims.x * .5f) - 530, (windims.y * .5f) - 64);
		TextManagerUpdate(&kingTitle, dt);

		if (!LevelOverseerHideUI())
			TextManagerDrawWithoutScaling(&kingTitle);

	}


	if (getPlayerState() == 7) 
	{
		DeathMenu(dt);
		MenuManagerUpdate(dt);
	}

}


//char buffer[FILENAME_MAX] = "";
//sprintf_s(buffer, FILENAME_MAX, "Action Timer: %f", Gabriel.movement.actionTimer);
//TextManagerUpdateText(&text, buffer);

// Free any memory associated with the Stub game state.
void GameStateBossLevelShutdown()
{
	LevelOverseerShutdown(&enemyManager, &propManager, &map, audio);


}

// Unload the resources associated with the Stub game state.
void GameStateBossLevelUnload()
{
	if (audio)
	{
		AudioManagerFree(&audio);
	}

	LevelOverseerUnload(&enemyManager, &propManager, &map, &camera);
}

//------------------------------------------------------------------------------
// Private Functions:
//------------------------------------------------------------------------------

