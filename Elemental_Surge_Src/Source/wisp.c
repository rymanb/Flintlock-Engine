//------------------------------------------------------------------------------
//
// Filename: wisp.c
// Authors : Cyrus Bozorgzad
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "Wisp.h"
#include "WispBehaviour.h"
#include "AEEngine.h"
#include "player.h"
#include "GameObject.h"
#include "GameObjectFactory.h"
#include "Physics.h"
#include "Transform.h"
#include "Vector2D.h"
#include "elements.h"
#include "Mesh.h"
#include "SpriteSource.h"
#include "Transform.h"
#include "Sprite.h"
#include "BulletManager.h"
#include "LightningManager.h"
#include "Bullet.h"
#include "Health.h"
#include "Mana.h"
#include "Collision.h"
#include "GameStateManager.h"
#include "GameStateDeath.h"
#include "Animation.h"
#include "ParticleEmitter.h"
#include "TileSet.h"
#include "MapManager.h"
#include "Matrix2D.h"
#include "Map.h"
#include "LightingManager.h"
#include "Dialogue.h"
#include "LevelOverseer.h"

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

//------------------------------------------------------------------------------
// Private Function Declarations:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------

void WispLoad(Wisp* wisp)
{
	if (wisp)
	{
		wisp->mesh = MeshCreateQuad(0.5f, 0.5f, 1.0f / 2, 1.0f / 2, "Mesh2x2");

		wisp->Texture = AEGfxTextureLoad("Assets/player/Wisp.png");
		AE_ASSERT_MESG(wisp->Texture, "Failed to create texture1!!");

		wisp->SpriteSrc = SpriteSourceCreate(2, 2, wisp->Texture);

		TextManagerLoad(&wisp->text, WHITE);
	}
}
// Initialize the ...
void WispInit(Wisp* wisp)
{
	if (wisp)
	{
		wisp->wispObject = GameObjectFactoryBuild("Wisp");

		TextManagerInit(&wisp->text, "Dialogue");
		TextManagerUpdateText(&wisp->text, " ");

		if (wisp->wispObject)
		{
			GameObjectSetAlive(wisp->wispObject, true);

			GameObjectSetCollidable(wisp->wispObject, true);


			SpritePtr sprite = GameObjectGetSprite(wisp->wispObject);
			AnimationPtr animation = GameObjectGetAnimation(wisp->wispObject);
			SpriteSetMesh(sprite, wisp->mesh);
			SpriteSetSpriteSource(sprite, wisp->SpriteSrc);
			AnimationPlay(animation, 4, 0.1f, true);

			TransformPtr transform = GameObjectGetTransform(wisp->wispObject);
			Vector2D scale = *TransformGetScale(transform);


			wisp->scale = scale;
		}

		for (int i = 0; i < DIALOGUECOUNT; i++)
		{
			wisp->tutorialTimer[i] = 1.0f;
		}
	}
}

// Update the ...
// Params:
//	 dt = Change in time (in seconds) since the last game loop.
void WispUpdate(Wisp* wisp, LightingManagerPtr lightingManager, float dt)
{
	if (wisp)
	{
		WispFollowPlayer(wisp);
		GameObjectUpdate(wisp->wispObject, dt);
		TransformPtr transform = GameObjectGetTransform(wisp->wispObject);
		Vector2D translation = *TransformGetTranslation(transform);
		LightingManagerAddWispEntry(lightingManager, translation, 450, 1.0f, 0, 0);
		ParticleEmittterSpawn(GameObjectGetParticleEmitter(wisp->wispObject), ParticleEmitterSpawnFloatRandom, ParticleEmitterUpdateReverseGravity, 1.0f, .03f);
		TextManagerUpdate(&wisp->text,dt);
	}
}

void WispDraw(Wisp* wisp, CameraPtr camera)
{
	if (wisp)
	{
		GameObjectDraw(wisp->wispObject, camera);
		if(!LevelOverseerHideUI())
			TextManagerDraw(&wisp->text, camera);
	}
}

void WispSetParent(Wisp* wisp, GameObjectPtr parent)
{
	if (wisp && parent)
	{
		wisp->parent = parent;
	}
}
// Shutdown the ...
void WispShutdown(Wisp* wisp)
{
	if (wisp)
	{
		GameObjectFree(&wisp->wispObject);
		wisp->parent = NULL;
		TextManagerShutdown(&wisp->text);
	}
}

void WispUnload(Wisp* wisp)
{
	if (wisp)
	{
		SpriteSourceFree(&wisp->SpriteSrc);
		AEGfxTextureUnload(wisp->Texture);
		AEGfxMeshFree(wisp->mesh);

		TextManagerUnload(&wisp->text);
	}
}

//------------------------------------------------------------------------------
// Private Functions:
//------------------------------------------------------------------------------

