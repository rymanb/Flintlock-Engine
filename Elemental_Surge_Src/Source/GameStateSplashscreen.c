//------------------------------------------------------------------------------
//
// Filename: GameStateSplashscreen.c
// Authors : Alireza Mozaffari
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "GameStateManager.h"
#include "GameStateSplashscreen.h"
#include "Animation.h"
#include "Trace.h"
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
#include "AudioManager.h"
#include "SoundEffects.h"
#include "TextManager.h"
#include "System.h"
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
enum splashscreens
{
	DIGIPEN,
	FMOD,
	NIMBUS,
};

static AEGfxVertexList* vertexlist[4];
static AEGfxTexture* texture[4];
static SpriteSourcePtr spriteSrc[4];
static GameObjectPtr gameObject[4];

bool Play;

AudioControllerPtr audio;
textManager copyrightText;
//------------------------------------------------------------------------------
// Private Function Declarations:
//------------------------------------------------------------------------------
float timer = 0;
float alpha = 0;
float alpha1 = 0;
float alpha2 = 1.0f;
//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------

// Load the resources associated with the Splashscreen game state.
void GameStateSplashscreenLoad()
{
	vertexlist[DIGIPEN] = MeshCreateQuad(0.5f, 0.5f, 1.0f, 1.0f, "Mesh1x1");
	texture[DIGIPEN] = AEGfxTextureLoad("Assets/Splash/DigiPen.png");
	AE_ASSERT_MESG(texture[DIGIPEN], "Failed to create DIGIPEN texture!")
	spriteSrc[DIGIPEN] = SpriteSourceCreate(1, 1, texture[DIGIPEN]);

	vertexlist[FMOD] = MeshCreateQuad(0.5f, 0.5f, 1.0f, 1.0f, "Mesh1x1");
	texture[FMOD] = AEGfxTextureLoad("Assets/Splash/FMOD.png");
	AE_ASSERT_MESG(texture[FMOD], "Failed to create FMOD texture!")
	spriteSrc[FMOD] = SpriteSourceCreate(1, 1, texture[FMOD]);

	vertexlist[NIMBUS] = MeshCreateQuad(0.5f, 0.5f, 1.0f/5, 1.0f/5, "Mesh1x1");
	texture[NIMBUS] = AEGfxTextureLoad("Assets/Splash/Nimbus.png");
	AE_ASSERT_MESG(texture[NIMBUS],"Failed to create NIMBUS texture!")
	spriteSrc[NIMBUS] = SpriteSourceCreate(5, 5, texture[NIMBUS]);

	TextManagerLoad(&copyrightText, WHITE);
}

// Initialize the memory associated with the Splashscreen game state.
void GameStateSplashscreenInit()
{
	Vector2D location;
	Vector2D scale;
	gameObject[DIGIPEN] = GameObjectFactoryBuild("Splash");
	location.x = 0;
	location.y = 0;
	TransformSetTranslation(GameObjectGetTransform(gameObject[DIGIPEN]), &location);
	
	gameObject[FMOD] = GameObjectFactoryBuild("Splash");
	location.x = 0;
	location.y = 0;
	TransformSetTranslation(GameObjectGetTransform(gameObject[FMOD]), &location);
	scale.x = 728;
	scale.y = 192;
	TransformSetScale(GameObjectGetTransform(gameObject[FMOD]), &scale);

	gameObject[NIMBUS] = GameObjectFactoryBuild("Splash");
	location.x = 0;
	location.y = 0;
	TransformSetTranslation(GameObjectGetTransform(gameObject[NIMBUS]), &location);
	scale.x = 600;
	scale.y = 500;
	TransformSetScale(GameObjectGetTransform(gameObject[NIMBUS]), &scale);

	for (int i = 0; i < 3; i++)
	{
		SpritePtr SplashSprite = GameObjectGetSprite(gameObject[i]);
		SpriteSetSpriteSource(SplashSprite,spriteSrc[i]);
		SpriteSetMesh(SplashSprite, vertexlist[i]);
		SpriteSetFrame(SplashSprite, 0);
	}
	AEGfxSetBackgroundColor(0.0f, 0.0f, 0.0f);
	AEGfxSetBlendMode(AE_GFX_BM_BLEND);

	if (!audio)
	{
		audio = AudioManagerCreate();
	}
	AudioManagerSetSound(audio, "Assets/Music/Thunder.mp3", SFX);

	TextManagerInit(&copyrightText, "Text");

	TransformPtr transfromText4 = GameObjectGetTransform(copyrightText.object);
	Vector2D scaleText;
	Vector2DSet(&scaleText, 15, 15);
	TransformSetScale(transfromText4, &scaleText);
}

// Update the Splashscreen game state.
// Params:
//	 dt = Change in time (in seconds) since the last game loop.
void GameStateSplashscreenUpdate(float dt)
{
	timer += dt;

	if (timer >= 1.0f && timer < 7.0f)
	{
		if (timer < 5.0f)
		{
			float scale = getWindowScale();
			SpriteSetAlpha(GameObjectGetSprite(gameObject[DIGIPEN]), alpha += dt /3);
			GameObjectDraw(gameObject[DIGIPEN], NULL);
			TextManagerSetTranslation(&copyrightText, -650 * scale, -250 * scale);
			TextManagerUpdateText(&copyrightText, "All content © 2021 DigiPen (USA) Corporation, all rights reserved.");
			GameObjectUpdate(copyrightText.object, dt);
			TextManagerDrawWithoutScaling(&copyrightText);
		}
		else
		{
			SpriteSetAlpha(GameObjectGetSprite(gameObject[DIGIPEN]), alpha -= dt);
			SpriteSetAlpha(GameObjectGetSprite(copyrightText.object), alpha -= dt);
			GameObjectDraw(gameObject[DIGIPEN], NULL);
			TextManagerDrawWithoutScaling(&copyrightText);
		}
	}

	else if (timer >= 7.0f && timer < 13.0f)
	{
		if (timer < 11.0f)
		{
			SpriteSetAlpha(GameObjectGetSprite(gameObject[FMOD]), alpha1 += dt / 3);
			GameObjectDraw(gameObject[FMOD], NULL);
		}
		else
		{
			SpriteSetAlpha(GameObjectGetSprite(gameObject[FMOD]), alpha1 -= dt);
			GameObjectDraw(gameObject[FMOD], NULL);
		}
	}

	else if (timer >= 13.0f && timer < 22.0f)
	{
		//SoundEffectsPlay(THUNDERSFX);
		if (timer < 20.0f)
		{
			AnimationPtr animation = GameObjectGetAnimation(gameObject[NIMBUS]);

			if (!Play)
			{
				Play = true;
				AnimationPlay(animation, 24, 4.0f/24, false);
			}

			GameObjectUpdate(gameObject[NIMBUS], dt);
			GameObjectDraw(gameObject[NIMBUS], NULL);
		}		
		else
		{
			SpriteSetAlpha(GameObjectGetSprite(gameObject[NIMBUS]), alpha2 -= dt);
			SpriteSetFrame(GameObjectGetSprite(gameObject[NIMBUS]), 24);
			GameObjectUpdate(gameObject[NIMBUS], dt);
			GameObjectDraw(gameObject[NIMBUS], NULL);
		}	
	}

	if (timer > 22.0f )
	{
		GameStateManagerSetNextState(GsMenu);
	}
	if (AEInputCheckTriggered(' '))
	{
		GameStateManagerSetNextState(GsMenu);
	}
}

// Free any memory associated with the Splashscreen game state.
void GameStateSplashscreenShutdown()
{
	for (int i = 0; i < 3; i++)
	{
		GameObjectFree(&gameObject[i]);
	}
	if (audio)
	{
		AudioManagerFree(&audio);
	}
}

// Unload the resources associated with the Splashscreen game state.
void GameStateSplashscreenUnload()
{
	for (int i = 0; i < 3; i++)
	{
		SpriteSourceFree(&spriteSrc[i]);

		// Unload all textures.
		AEGfxTextureUnload(texture[i]);

		// Free all meshes.
		AEGfxMeshFree(vertexlist[i]);
	}
}

//------------------------------------------------------------------------------
// Private Functions:
//------------------------------------------------------------------------------

