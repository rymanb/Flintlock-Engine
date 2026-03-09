//------------------------------------------------------------------------------
//
// Filename: GamestateCredits.c
// Authors : Cyrus Bozorgzad
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "GamestateCredits.h"
#include "Trace.h"
#include "Stream.h"
#include "Vector2D.h"
#include "AEEngine.h"
#include "GameStateManager.h"
#include "Sprite.h"
#include "Mesh.h"
#include "SpriteSource.h"
#include "System.h"
#include "Animation.h"
#include "GameObject.h"
#include "GameObjectFactory.h"
#include "Physics.h"
#include "AudioManager.h"
#include "BGMusic.h"
#include "Transform.h"
#include "TextManager.h"
#include <AEEngine.h>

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
float CreditsTimer = 0;
bool cPlay;
textManager cTexts;
static AEGfxVertexList* vertexListTitle;
static AEGfxTexture* textureTitle;
static SpriteSourcePtr spriteSrcTitle;
static GameObjectPtr gameObjectTitle;


static AEGfxVertexList* vertexListLogo;
static AEGfxTexture* textureLogo;
static SpriteSourcePtr spriteSrcLogo;
static GameObjectPtr gameObjectLogo;

AudioControllerPtr audio;

//------------------------------------------------------------------------------
// Private Function Declarations:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------

void GameStateCreditsLoad()
{
	vertexListTitle = MeshCreateQuad(0.5f, 0.5f, 1.0f, 1.0f, "Mesh1x1");
	textureTitle = AEGfxTextureLoad("Assets/menu/titlesquished.png");
	spriteSrcTitle = SpriteSourceCreate(1, 1, textureTitle);
	TextManagerLoad(&cTexts, WHITE);

	vertexListLogo = MeshCreateQuad(0.5f, 0.5f, 1.0f / 5, 1.0f / 5, "Mesh1x1");
	textureLogo = AEGfxTextureLoad("Assets/Splash/Nimbus.png");
	AE_ASSERT_MESG(textureLogo, "Failed to create NIMBUS texture!")
	spriteSrcLogo = SpriteSourceCreate(5, 5, textureLogo);
}

// Initialize the ...
void GameStateCreditsInit()
{
	Vector2D location;
	Vector2D scale;
	TextManagerInit(&cTexts, "Text");
	gameObjectTitle = GameObjectFactoryBuild("Title");
	location.x = 0;
	location.y = 0;
	TransformSetTranslation(GameObjectGetTransform(gameObjectTitle), &location);

	SpritePtr TitleSprite = GameObjectGetSprite(gameObjectTitle);
	SpriteSetSpriteSource(TitleSprite, spriteSrcTitle);
	SpriteSetMesh(TitleSprite, vertexListTitle);
	SpriteSetFrame(TitleSprite, 0);

	gameObjectLogo = GameObjectFactoryBuild("Splash");
	location.x = 0;
	location.y = 0;
	TransformSetTranslation(GameObjectGetTransform(gameObjectLogo), &location);
	scale.x = 600;
	scale.y = 500;
	TransformSetScale(GameObjectGetTransform(gameObjectLogo), &scale);

	SpritePtr SplashSprite = GameObjectGetSprite(gameObjectLogo);
	SpriteSetSpriteSource(SplashSprite, spriteSrcLogo);
	SpriteSetMesh(SplashSprite, vertexListLogo);
	SpriteSetFrame(SplashSprite, 0);

	BGMusicInit(&audio, "Credit", NULL);
	AudioManagerInit(audio, NOLOOP);

	AEGfxSetBackgroundColor(0.0f, 0.0f, 0.0f);
}

// Update the ...
// Params:
//	 dt = Change in time (in seconds) since the last game loop.
void GameStateCreditsUpdate(float dt)
{

	AudioManagerPlay(audio);

	AudioManagerUpdate(audio, dt);

	CreditsTimer += dt;
	TextManagerSetTranslation(&cTexts, -290, 180);

	TextManagerUpdate(&cTexts, dt);

	if (CreditsTimer >= 0.0f && CreditsTimer < 5.0f) {

		TextManagerUpdateText(&cTexts, "   Studio Nimbus\n\n  Cyrus Bozorgzad\n RubyKnickerbocker\n Alireza Mozaffari\n    Anthon Reid");
	 }

	if (CreditsTimer >= 5.0f && CreditsTimer < 10.0f) {

		TextManagerUpdateText(&cTexts, "    Professors\n\n  Justin Chambers\n   Andy Ellinger\n\n     President\n   Claude Comair");
	}

	if (CreditsTimer >= 10.0f && CreditsTimer < 15.0f) {
		TextManagerSetTranslation(&cTexts, -290, 220);
		TextManagerUpdateText(&cTexts, "   Special  Thanks\n\n     Joe  Daywalt \n    Riley Durbin \n    David Porter \n    Ryman Barnett\n      Joe Brace\n\n"
			"     All DigiPen\n  students, faculty,\n    and staff who\n   supported this\n       project");
	}

	if (CreditsTimer >= 15.0f && CreditsTimer < 20.0f) {

		TextManagerSetTranslation(&cTexts, -300, 100);
		TextManagerUpdateText(&cTexts, "  Made with FMOD\nStudio by Firelight\nTechnologies Pty Ltd");
	}
	
	if (CreditsTimer >= 20.0f && CreditsTimer < 25.0f) {

		AnimationPtr animation = GameObjectGetAnimation(gameObjectLogo);

		if (!cPlay)
		{
			cPlay = true;
			AnimationPlay(animation, 24, 4.0f / 24, false);
		}

		GameObjectUpdate(gameObjectLogo, dt);
		GameObjectDraw(gameObjectLogo, NULL);

		TextManagerUpdateText(&cTexts, " ");
	}

	if (CreditsTimer >= 25.0f && CreditsTimer < 30.0f) {


		TextManagerUpdateText(&cTexts, " ");
		GameObjectDraw(gameObjectTitle, NULL);
	}

	if (CreditsTimer > 30.0f)
	{
		GameObjectDraw(gameObjectTitle, NULL);
		if (CreditsTimer > 40.0f)
		{
			TextManagerUpdateText(&cTexts, "Press SPACE to Return to main Menu ");
			TextManagerSetTranslation(&cTexts, -500, -200);
		}
		if (AEInputCheckTriggered(VK_SPACE))
		{
			GameStateManagerSetNextState(GsMenu);
		}
		if (!AudioManagerIsPlaying(audio))
		{
			GameStateManagerSetNextState(GsMenu);
		}
	}



	TextManagerDrawWithoutScaling(&cTexts);
}

// Shutdown the ...
void GameStateCreditsShutdown()
{
}

void GameStateCreditsUnload()
{
	if (audio)
	{
		AudioManagerFree(&audio);
	}

}

//------------------------------------------------------------------------------
// Private Functions:
//------------------------------------------------------------------------------

