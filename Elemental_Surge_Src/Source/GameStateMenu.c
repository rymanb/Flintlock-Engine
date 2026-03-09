//------------------------------------------------------------------------------
//
// Filename: GameStateMenu.c
// Authors : Cyrus Bozorgzad
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "GameStateManager.h"
#include "GameStateMenu.h"
#include "Trace.h"
#include "Stream.h"
#include "Vector2D.h"
#include "AEEngine.h"
#include "Sprite.h"
#include "Mesh.h"
#include "SpriteSource.h"
#include "System.h"
#include "Animation.h"
#include "GameObject.h"
#include "GameObjectFactory.h"
#include "Physics.h"
#include "Transform.h"
#include "MapGenerator.h"
#include "Particles.h"
#include "TextManager.h"
#include "player.h"
#include "elements.h"
#include "Collision.h"
#include "AudioManager.h"
#include "MenuManager.h"
#include "VolumeManager.h"
#include "BGMusic.h"
#include  "LevelOverseer.h"
#include "ControllerManager.h"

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

static AEGfxVertexList* vertexListBackground;
static AEGfxTexture* textureBackground;
static SpriteSourcePtr spriteSrcBackground;
static GameObjectPtr gameObjectBackground;

static AEGfxVertexList* vertexListTitle;
static AEGfxTexture* textureTitle;
static SpriteSourcePtr spriteSrcTitle;
static GameObjectPtr gameObjectTitle;



AudioControllerPtr audio;




//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Private Function Declarations:

//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------

// Load the resources associated with the Stub game state.
void GameStateMenuLoad()
{
	//TextManagerLoad(&text, 1);
	vertexListBackground = MeshCreateQuad(0.5f, 0.5f, 1.0f, 1.0f, "Mesh1x1");
	textureBackground = AEGfxTextureLoad("Assets/Splash/Splash.png");
	spriteSrcBackground = SpriteSourceCreate(1, 1, textureBackground);


	vertexListTitle = MeshCreateQuad(0.5f, 0.5f, 1.0f, 1.0f, "Mesh1x1");
	textureTitle = AEGfxTextureLoad("Assets/menu/titlesquished.png");
	spriteSrcTitle = SpriteSourceCreate(1, 1, textureTitle);

	MenuManagerLoad();
	
}

// Initialize the memory associated with the Stub game state.
void GameStateMenuInit()
{
	Vector2D location;
	menu = DEFAULTPANE;
	level = MENU;

	//TextManagerInit(&text, "Text");
	//---------------------BACK GROUNDS------------------//
	gameObjectTitle = GameObjectFactoryBuild("Title");
	location.x = 300;
	location.y = 225;
	TransformSetTranslation(GameObjectGetTransform(gameObjectTitle), &location);

	SpritePtr TitleSprite = GameObjectGetSprite(gameObjectTitle);
	SpriteSetSpriteSource(TitleSprite, spriteSrcTitle);
	SpriteSetMesh(TitleSprite, vertexListTitle);
	SpriteSetFrame(TitleSprite, 0);

	gameObjectBackground = GameObjectFactoryBuild("MenuBackground");
	
	SpritePtr BackgroundSprite = GameObjectGetSprite(gameObjectBackground);
	SpriteSetSpriteSource(BackgroundSprite, spriteSrcBackground);
	SpriteSetMesh(BackgroundSprite, vertexListBackground);
	SpriteSetFrame(BackgroundSprite, 0);

	MenuManagerInit();
	VolumeInit();

	BGMusicInit(&audio, "Menu", NULL);
	AudioManagerInit(audio, LOOP);




	AEGfxSetTextureMode(AE_GFX_TM_PRECISE);
	AEGfxSetBlendMode(AE_GFX_BM_NONE);

}

// Update the Stub game state.
// Params:
//	 dt = Change in time (in seconds) since the last game loop.
void GameStateMenuUpdate(float dt)
{
	GameObjectDraw(gameObjectBackground, NULL);
	GameObjectDraw(gameObjectTitle, NULL);

	VolumeUpdate();
	ControllerManagerUpdate(dt);
	AudioManagerPlay(audio);

	AudioManagerUpdate(audio, dt);

	MenuManagerUpdate(dt);
}

// Free any memory associated with the Stub game state.
void GameStateMenuShutdown()
{
	MenuManagerShutdown();

	if (gameObjectBackground)
	{
		GameObjectFree(&gameObjectBackground);
	}
	if (gameObjectTitle)
	{
		GameObjectFree(&gameObjectTitle);
	}

}

// Unload the resources associated with the Stub game state.
void GameStateMenuUnload()
{

	if (audio)
	{
		AudioManagerFree(&audio);
	}

	MenuManagerUnload();

	if (vertexListBackground)
	{
		AEGfxMeshFree(vertexListBackground);
	}
	if (textureBackground)
	{
		AEGfxTextureUnload(textureBackground);
	}
	if (spriteSrcBackground)
	{
		SpriteSourceFree(&spriteSrcBackground);
	}
	if (vertexListTitle)
	{
		AEGfxMeshFree(vertexListTitle);
	}
	if (textureTitle)
	{
		AEGfxTextureUnload(textureTitle);
	}
	if (spriteSrcTitle)
	{
		SpriteSourceFree(&spriteSrcTitle);
	}
}



//------------------------------------------------------------------------------
// Private Functions:
//------------------------------------------------------------------------------


