//------------------------------------------------------------------------------
//
// Filename: LightningManager.c
// Authors : Cyrus Bozorgzad
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "AEEngine.h"
#include "GameObject.h"
#include "LightningManager.h"
#include "Mesh.h"
#include "SpriteSource.h"
#include "GameObjectFactory.h"
#include "Sprite.h"
#include "Vector2D.h"
#include "Transform.h"
#include "Physics.h"
#include "player.h"
#include "Animation.h"
#include "MapManager.h"
#include "Random.h"
#include "LightingManager.h"
#include "ParticleEmitter.h"
#include "SoundEffects.h"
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
	GameObjectPtr LightningStrike;
	AEGfxTexture* LightingTexture;
	AEGfxVertexList* LightingVertexList;
	SpriteSourcePtr LightingSpriteSrc ;
	bool onScreen;
//------------------------------------------------------------------------------
// Private Function Declarations:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------

// Initialize the ...
void LightningCreate()
{
	LightingTexture = AEGfxTextureLoad("Assets/player/lightning.png");
	LightingVertexList = MeshCreateQuad(0.5f, 0.5f, 1.0f/3, 1.0f/3, "Mesh3x3");
	LightingSpriteSrc = SpriteSourceCreate(3, 3, LightingTexture);
}

void LightningInit()
{
	LightningStrike = GameObjectFactoryBuild("Lightning");

	if (LightningStrike)
	{
		GameObjectSetCollidable(LightningStrike, TRUE);
		GameObjectSetAlive(LightningStrike, FALSE);
		onScreen = false;
	}
}

void LightningSpawn(Vector2D positon)
{

	
	GameObjectSetAlive(LightningStrike, TRUE);

	if (onScreen != GameObjectGetAlive(LightningStrike))
	{
		onScreen = GameObjectGetAlive(LightningStrike);


		SpritePtr pSprite = GameObjectGetSprite(LightningStrike);
		AnimationPtr animation = GameObjectGetAnimation(LightningStrike);
		SpriteSetMesh(pSprite, LightingVertexList);
		SpriteSetSpriteSource(pSprite, LightingSpriteSrc);
		AnimationPlay(animation, 8, 0.1f, true);
	}


	TransformPtr transform = GameObjectGetTransform(LightningStrike);
	TransformPtr hitbox = GameObjectGetHitbox(LightningStrike);
	TransformSetTranslation(transform, &positon);
	TransformSetTranslation(hitbox, &positon);

	Vector2D scale = *TransformGetScale(transform);


	if (GetPlayerDirection() == 1)
	{
		if (scale.x > 0)
		{
			scale.x = -scale.x;
		}
		TransformSetScale(transform, &scale);
	}
	else if (GetPlayerDirection() == 2)
	{
		if (scale.x <= 0)
		{
			scale.x = -scale.x;
		}
		TransformSetScale(transform, &scale);
	}
}


void LightningDraw(MapManager* map, CameraPtr camera)
{
	if (GameObjectGetAlive(LightningStrike) && map)
	{
		GameObjectDraw(LightningStrike, camera);
	}
}

void LightningUpdate(MapManager* map, float dt)
{
	if (GameObjectGetAlive(LightningStrike))
	{
		GameObjectUpdate(LightningStrike, dt);
		TransformPtr transform = GameObjectGetTransform(LightningStrike);
		Vector2D translation = *TransformGetTranslation(transform);
		LightingManagerAddEntry(map->lightingManager, translation, LIGHTNINGL, 0, 0, 350, .6f, .3f, 40.0f, 0, 30.0f);
	}
	else
	{
		ParticleEmittterUpdate(GameObjectGetParticleEmitter(LightningStrike), dt);
	}
}


void lightingKill()
{
	GameObjectSetDying(LightningStrike, TRUE);
	onScreen = false;
}

void LightningShutdown()
{
	GameObjectFree(&LightningStrike);
}
// Shutdown the ...
void LightningUnload()
{
	if (LightingSpriteSrc)
	{
		SpriteSourceFree(&LightingSpriteSrc);
	}
	if (LightingTexture)
	{
		AEGfxTextureUnload(LightingTexture);
	}

	if (LightingVertexList)
	{
		AEGfxMeshFree(LightingVertexList);
	}
}

GameObjectPtr GetLightningGameObject()
{
	if (LightningStrike)
	{
		return LightningStrike;
	}

	return NULL;
}


//------------------------------------------------------------------------------
// Private Functions:
//------------------------------------------------------------------------------

