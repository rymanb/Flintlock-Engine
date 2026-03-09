//------------------------------------------------------------------------------
//
// Filename: GameStateIntro.c
// Authors : Ruby Knickerbocker
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "GameStateManager.h"
#include "GameStateIntro.h"
#include "Trace.h"
#include "MapGenerator.h"
#include "MapManager.h"
#include "player.h"
#include "Collision.h"
#include "GameObject.h"
#include <AEEngine.h>
#include "Particles.h"
#include "BulletManager.h"
#include "Camera.h"
#include "GameObjectFactory.h"
#include "LevelOverseer.h"
#include "ParticleEmitter.h"
#include "TextManager.h"
#include "Mesh.h"
#include "SpriteSource.h"
#include "Sprite.h"
#include "Physics.h"
#include "Transform.h"
#include "Animation.h"
#include "EnemyManager.h"
#include "PropManager.h"
#include "Particles.h"
#include "LevelOverseer.h"
#include "BGMusic.h"
#include "AudioManager.h"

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

MapManager introMap;
Camera camera;
//textManager text;
//textManager text2;
//GameObjectPtr door;
EnemyManager enemyManager; 
PropManager propManager;

AudioControllerPtr audio;

//static AEGfxVertexList* doorVertex;
//static AEGfxTexture* doorTexture;
//static SpriteSourcePtr doorSource;


//------------------------------------------------------------------------------
// Private Function Declarations:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------

// Load the resources associated with the Stub game state.
void GameStateIntroLoad()
{
	level = INTRO;
	//doorVertex = MeshCreateQuad(0.5f, 0.5f, 1.0f / 2, 1.0f, "2x1Mesh");
	//doorTexture = AEGfxTextureLoad("./Assets/Door-Sheet.png");
	//doorSource = SpriteSourceCreate(2, 1, doorTexture);
	//TextManagerLoad(&text, 1);
	//TextManagerLoad(&text2, 1);
	LevelOverseerLoad(&enemyManager, &propManager, &introMap, "Tutorial", &camera);
}

// Initialize the memory associated with the Stub game state.
void GameStateIntroInit()
{
	level = INTRO;

	//door = GameObjectFactoryBuild("Door");
	
	//TextManagerInit(&text, "YOU HAVE BEEN CHOSEN BY\nYOUR VILLAGE TO EXPLORE\n    THE DARK CASTLE.\nUse Arrow Keys to move.");
	//TextManagerSetTranslationAdvanced(&text, -800, -700);
	//
	//TextManagerInit(&text2, "     THE VILLEGRS WARNED YOU THAT\n  THE CASTLE IS FILLED WITH ENEMIES.\n   Use '1' to activate Fire Powers.\n         Use 'Q' to attack.");
	//TextManagerSetTranslationAdvanced(&text2, 300, -200);


	if (!audio)
	{
		BGMusicInit(&audio, "Intro", NULL);
		AudioManagerInit(audio, LOOP);
	}


	LevelOverseerInit(&enemyManager, &propManager, &introMap, &camera);
}

// Update the Stub game state.
// Params:
//	 dt = Change in time (in seconds) since the last game loop.
void GameStateIntroUpdate(float dt)
{

	level = INTRO;
	LevelOverseerUpdate(&enemyManager,&propManager, &introMap, audio, &camera, dt);
	//TextManagerUpdate(&text, &camera, dt);
	//TextManagerUpdate(&text2, &camera, dt);

	// daniel rasmussen
    // travis vinay
	
	//Vector2D playerPos = *TransformGetTranslation(GameObjectGetTransform(player.playerObject));
	//Vector2D doorPos = *TransformGetTranslation(GameObjectGetTransform(door));
	//Vector2D distance;


	//Vector2DSub(&distance, &playerPos, &doorPos);
	//if (fabs(distance.x) <= 500) {

	//	SpriteSetMesh(GameObjectGetSprite(door), doorVertex);
	//	SpriteSetSpriteSource(GameObjectGetSprite(door), doorSource);

	//	if (!doorOpen) {
	//		doorOpen = true;
	//		AnimationPlay(GameObjectGetAnimation(door), 2, 0.15f, false);
	//	}
	//}
	//else {

	//	doorOpen = false;
	//	SpriteSetMesh(GameObjectGetSprite(door), doorVertex);
	//	SpriteSetSpriteSource(GameObjectGetSprite(door), doorSource);
	//	AnimationPlay(GameObjectGetAnimation(door), 1, 0, false);
	//}

	//GameObjectUpdate(door, dt);
	//GameObjectDraw(door, &camera);


	


	if (AEInputCheckTriggered('R'))
		GameStateManagerSetNextState(GsRestart);

	//if (AEInputCheckTriggered('5'))
	//	GameStateManagerSetNextState(GsLevel1);

	//if (AEInputCheckTriggered('6'))
	//	GameStateManagerSetNextState(GsLevel2);

	//if (CollisionCheck(player.playerObject, door)) {

	//	GameStateManagerSetNextState(GsLevel3);
	//}

}

// Free any memory associated with the Stub game state.
void GameStateIntroShutdown()
{


	//TextManagerShutdown(&text);
	//TextManagerShutdown(&text2);
	LevelOverseerShutdown(&enemyManager, &propManager, &introMap, NULL);
}

// Unload the resources associated with the Stub game state.
void GameStateIntroUnload()
{
	//TextManagerUnload(&text);
	//TextManagerUnload(&text2);

	if (audio)
	{
		AudioManagerFree(&audio);
	}

	LevelOverseerUnload(&enemyManager, &propManager, &introMap, &camera);
}


//------------------------------------------------------------------------------
// Private Functions:
//------------------------------------------------------------------------------

