//------------------------------------------------------------------------------
//
// Filename: BulletManager.c
// Authors : Cyrus Bozorgzad
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "AEEngine.h"
#include "Bullet.h"
#include "BulletManager.h"
#include "GameObject.h"
#include "Vector2D.h"
#include <stdlib.h>
#include "Mesh.h"
#include "SpriteSource.h"
#include "Transform.h"
#include "Sprite.h"
#include "GameObjectFactory.h"
#include "Physics.h"
#include "Particles.h"
#include "Collision.h"
#include "MapManager.h"
#include "Animation.h"
#include "LightingManager.h"
#include "ParticleEmitter.h"
#include "player.h"
#include "SoundEffects.h"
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
// 
//------------------------------------------------------------------------------
// Private Function Declarations:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------
void fireballDeath(Projectile* projectile, BulletType type, int currbullet);

void BulletmanagerLoad(Projectile* projectile, BulletType type)
{
	projectile->bulletType = type;
	if (type == BT_FIRE)
	{
		// loads one texture per bullet type
		projectile->bulletTextures[BT_FIRE] = AEGfxTextureLoad("Assets/player/FireballAnimation.png");
		projectile->bulletTextures[BT_FIREHIT] = AEGfxTextureLoad("Assets/player/FireballHit.png");
	}
	if (type == BT_ARROWS)
	{
		projectile->bulletTextures[BT_ARROWS] = AEGfxTextureLoad("Assets/enemy/Arrows.png");
		projectile->bulletTextures[BT_ARROWSHIT] = AEGfxTextureLoad("Assets/enemy/ArrowsHit.png");
	}
	if (type == BT_HELLFIRE)
	{
		projectile->bulletTextures[BT_HELLFIRE] = AEGfxTextureLoad("Assets/enemy/Boss/fireAttack.png");
		projectile->bulletTextures[BT_HELLFIREHIT] = AEGfxTextureLoad("Assets/enemy/Boss/fireDeath.png");
	}

	//creats one mesh for all bullets
	projectile->bulletMesh = MeshCreateQuad(0.5f, 0.5f, 1.0f / 3, 1.0f / 3, "BulletMesh");
	
	//creats one mesh for all bullets
	projectile->bossVar.bossBulletMesh = MeshCreateQuad(0.5f, 0.5f, 1.0f / 4, 1.0f / 4, "BulletMesh4x4");


	

	for (int i = 0; i < BT_MAXTYPES; i++)
	{	
		if (i == BT_HELLFIREHIT)
		{
			if (projectile->bulletTextures[i])
				projectile->bulletSpriteSources[i] = SpriteSourceCreate(4, 4, projectile->bulletTextures[i]);
		}
		else
		{
			if (projectile->bulletTextures[i])
				projectile->bulletSpriteSources[i] = SpriteSourceCreate(3, 3, projectile->bulletTextures[i]);
		}
	}
}
// Initialize the ...
void BulletManagerInit(Projectile* projectile, BulletType type)
{
	for (int i = 0; i < MAX_BULLETS; i++)
	{
		if (type == BT_ARROWS)
		{
			projectile->bulletList[i] = GameObjectFactoryBuild("Arrows");
		}
		if (type == BT_FIRE)
		{
			projectile->bulletList[i] = GameObjectFactoryBuild("Bullet");
		}
		if (type == BT_HELLFIRE)
		{
			projectile->bulletList[i] = GameObjectFactoryBuild("HellFire");
		}

		if (projectile->bulletList[i])
		{
			GameObjectSetAlive(projectile->bulletList[i], FALSE);
			GameObjectSetCollidable(projectile->bulletList[i], true);
		}
	}
}

void BulletManagerReset(Projectile* projectile)
{
	for (int i = 0; i < MAX_BULLETS; i++)
	{
		GameObjectSetAlive(projectile->bulletList[i], FALSE);
	}
}

// Update the ...
// Params:
//	 dt = Change in time (in seconds) since the last game loop.
void BulletManagerUpdate(Projectile* projectile, float dt)
{
	for (int i = 0; i < MAX_BULLETS; i++)
	{

		if (projectile->bulletType == BT_ARROWS)
		{
			if (!GameObjectGetAlive(projectile->bulletList[i]))
			{
				TransformSetTranslation(GameObjectGetTransform(projectile->bulletList[i]), TransformGetTranslation(GameObjectGetTransform(projectile->parent)));
				projectile->bossVar.homingTimer[i] = 0;
			}
		}
		if (GameObjectGetAlive(projectile->bulletList[i]))
		{
			if (projectile->bulletType == BT_FIRE)
			{
				ParticleEmittterSpawn(GameObjectGetParticleEmitter(projectile->bulletList[i]), ParticleEmitterSpawnFollow, ParticleEmitterUpdateDefault, .25f, .5f);
			}
			if (projectile->bulletType == BT_HELLFIRE)
			{
				ParticleEmittterSpawn(GameObjectGetParticleEmitter(projectile->bulletList[i]), ParticleEmitterSpawnFollow, ParticleEmitterUpdateLerp, .55f, .2f);
			}
			if (GameObjectisDying(projectile->bulletList[i]) && !GameObjectGetHitTimer(projectile->bulletList[i]))
			{
				if (projectile->bulletType == BT_ARROWS)
				{
					fireballDeath(projectile, BT_ARROWSHIT, i);
				}
				if (projectile->bulletType == BT_HELLFIRE)
				{
					fireballDeath(projectile, BT_HELLFIREHIT, i);
					projectile->bossVar.homingTimer[i] = 0;
				}
				if (projectile->bulletType == BT_FIRE)
				{
					fireballDeath(projectile, BT_FIREHIT, i);
				}

				SoundEffectsStopAdvanced(projectile->bulletList[i]);
			}
		}

//		ParticleEmittterUpdate(GameObjectGetParticleEmitter(projectile->bulletList[i]), dt);
		GameObjectUpdate(projectile->bulletList[i], dt);
	}




	if (projectile->currentBullet >= MAX_BULLETS)
	{
		projectile->currentBullet = 0;

		//for (int i = 0; i < MAX_BULLETS; i++)
		//{
		//	if (GameObjectGetAlive(projectile->bulletList[i]))
		//	{
		//		GameObjectSetAlive(projectile->bulletList[i], FALSE);
		//	}
		//}
	}
	// for loop over all the bullets - from  0 to MAX_BULLETS 
	// check if the bullet is not BT_DEAD 
	// then do the update (just move position based on velocity)
	// Other cool behaviors could go here in the future
	//update all of the
	// add check, if bullet is off screen set position and velocity to zero and type to BT_DEAD
	// later, you'll also check for collisions with enemies and stuff and set the bullet to BT_DEAD
}

void BulletManagerDraw(Projectile* projectile, CameraPtr camera)
{
	if (camera)
	{
		// walk through the bullet list (forloop)

		for (int i = 0; i < MAX_BULLETS; i++)
		{
			if (projectile->bulletList[i])
			{
				if (GameObjectGetAlive(projectile->bulletList[i]))
				{
					ParticleEmitterDraw(GameObjectGetParticleEmitter(projectile->bulletList[i]), camera);
					GameObjectDraw(projectile->bulletList[i], camera);
				}
			}
		}
		// call draw on all bullets (textures can be based on type)
	}
}

// Shutdown the ...
void BulletManagerShutdown(Projectile* projectile)
{
	for (int i = 0; i < MAX_BULLETS; i++)
	{
		GameObjectFree(&projectile->bulletList[i]);
	}
}


void BulletManagerUnload(Projectile* projectile)
{

	for (int i = 0; i < BT_MAXTYPES; i++)
	{
		SpriteSourceFree(&projectile->bulletSpriteSources[i]);
		AEGfxTextureUnload(projectile->bulletTextures[i]);
		if (projectile->bulletMesh)
		{
			AEGfxMeshFree(projectile->bulletMesh);
			projectile->bulletMesh = NULL;
		}
	}
}

void BulletManagerSpawn(Projectile* projectile, Vector2D positon , Vector2D velocity)
{
	projectile->currentBullet = 0;
	for (/*empty*/; projectile->currentBullet < MAX_BULLETS; projectile->currentBullet++)
	{
		if (!GameObjectGetAlive(projectile->bulletList[projectile->currentBullet]))
		{
			GameObjectSetDying(projectile->bulletList[projectile->currentBullet], FALSE);
			break;
		}
	}

	

	if (projectile->bulletList[projectile->currentBullet])
	{
		GameObjectSetAlive(projectile->bulletList[projectile->currentBullet], TRUE);
		GameObjectSetBulletType(projectile->bulletList[projectile->currentBullet], projectile->bulletType);

		if (projectile->bulletType == BT_HELLFIRE)
		{
			projectile->bossVar.homingTimer[projectile->currentBullet] = 2.0f;
			Vector2DCopy(&projectile->bossVar.targetLoc[projectile->currentBullet], GetPlayerPos());
		}

		// search for first available bullet position in the list
		// forloop from 0 to MAX_BULLETS
		// inside the loop, if you find a BT_DEAD bullet, set the input values and then break out of the forloop
		SpritePtr pSprite = GameObjectGetSprite(projectile->bulletList[projectile->currentBullet]);
		AnimationPtr animation = GameObjectGetAnimation(projectile->bulletList[projectile->currentBullet]);
		SpriteSetSpriteSource(pSprite, projectile->bulletSpriteSources[projectile->bulletType]);
		SpriteSetMesh(pSprite, projectile->bulletMesh);
		if (projectile->bulletType == BT_HELLFIRE)
		{
			AnimationPlay(animation, 7, 0.05f, true);
		}
		else
		{
			AnimationPlay(animation, 8, 0.05f, true);
		}

		Vector2D BulletSize;
		
		if (projectile->bulletType == BT_ARROWS)
		{
			positon.y -= 25;
		}
		TransformPtr bulletTransform = GameObjectGetTransform(projectile->bulletList[projectile->currentBullet]);
		if (velocity.x > 0)
		{
			positon.x += 25;

			if (projectile->bulletType == BT_ARROWS)
			{
				Vector2DSet(&BulletSize, -100, 50);
			}
			if (projectile->bulletType == BT_FIRE)
			{
				Vector2DSet(&BulletSize, -80, 50);
			}
			if (projectile->bulletType == BT_HELLFIRE)
			{
				Vector2DSet(&BulletSize, 150, 150);
			}

			TransformSetScale(bulletTransform, &BulletSize);

		}
		if (velocity.x < 0)
		{
			positon.x -= 25;

			if (projectile->bulletType == BT_ARROWS)
			{
				Vector2DSet(&BulletSize, 100, 50);
			}
			if (projectile->bulletType == BT_FIRE)
			{
				Vector2DSet(&BulletSize, 80, 50);
			}
			if (projectile->bulletType == BT_HELLFIRE)
			{
				Vector2DSet(&BulletSize, -150, 150);
			}

			TransformSetScale(bulletTransform, &BulletSize);
		}

		BulletManagerPlaySound(projectile->bulletList[projectile->currentBullet]);
		TransformSetTranslation(bulletTransform, &positon);
		//TODO : IN THE FUTURE FIX THE ROTAION BASED ON VELOCITY DIRECTION (-Xleft , +Xright)
		PhysicsPtr BulletPhysics = GameObjectGetPhysics(projectile->bulletList[projectile->currentBullet]);
		PhysicsSetVelocity(BulletPhysics, &velocity);
	}
}


void BulletManagerPlaySound(GameObjectPtr projectile)
{
	if (projectile)
	{
    	SoundEffectsPlayAdvanced(projectile);
	}
}



void BulletManagerCheckCollisions(Projectile* projectile, GameObjectPtr obj)
{
	for (int i = 0; i < MAX_BULLETS; ++i)
	{
		if (projectile->bulletList[i] && GameObjectGetAlive(projectile->bulletList[i]))
		{
			if (GameObjectisDying(projectile->bulletList[i]) == false)
			{
				AbilitiesCollisionResolve(projectile->bulletList[i], obj);
			}
		}
	}
}

void BulletManagerCheckMapCollisions(Projectile* projectile, MapManager* map)
{
	for (int i = 0; i < MAX_BULLETS; ++i)
	{
		if (projectile->bulletList[i] && GameObjectGetAlive(projectile->bulletList[i]))
		{
			MapCollisionCheck(projectile->bulletList[i], map);
			int type = GameObjectGetBulletType(projectile->bulletList[i]);
			int element = 0;
			TransformPtr transform = GameObjectGetTransform(projectile->bulletList[i]);
			Vector2D translation = *TransformGetTranslation(transform);
			if (type == BT_FIRE || type == BT_FIREHIT)
			{
				type = FIREBALLLT;
				element = FIREL;
				LightingManagerAddFireEntry(map->lightingManager, translation, 150, .4f, 150, .4f);
			}
			else if (type == BT_ARROWS || type == BT_ARROWSHIT)
			{
				type = ENEMYPROJLT;
				element = SOULFIREL;
				LightingManagerAddSoulFireEntry(map->lightingManager, translation, 150, .4f, 150, .4f);
			}
			else if (type == BT_HELLFIRE || type == BT_HELLFIREHIT)
			{
				type = FIREBALLLT;
				element = FIREL;
				LightingManagerAddFireEntry(map->lightingManager, translation, 150, .4f, 150, .4f);
			}
		}
	}
}

void BulletManagerSetParent(Projectile* projectile, GameObjectPtr parent)
{
	for (int i = 0; i < MAX_BULLETS; i++)
	{
		if (projectile->bulletList[i])
		{
			projectile->parent = parent;
		}
	}
}

GameObjectPtr GetBulletGameObject(Projectile* projectile)
{
	if (projectile->bulletList[projectile->currentBullet])
	{
		return projectile->bulletList[projectile->currentBullet];
	}

	return NULL;
}


//------------------------------------------------------------------------------
// Private Functions:
//------------------------------------------------------------------------------

void fireballDeath(Projectile* projectile, BulletType type, int currBullet)
{
	if (projectile->bulletList[currBullet])
	{
		SpritePtr sprite = GameObjectGetSprite(projectile->bulletList[currBullet]);
		AnimationPtr animation = GameObjectGetAnimation(projectile->bulletList[currBullet]);
		if (type == BT_HELLFIREHIT)
		{
			GameObjectSetHitTimer(projectile->bulletList[currBullet], 1.0f);
			SpriteSetMesh(sprite, projectile->bossVar.bossBulletMesh);
			SpriteSetSpriteSource(sprite, projectile->bulletSpriteSources[type]);
			AnimationPlay(animation, 13, 0.05f, false);

		}
		else
		{
			GameObjectSetHitTimer(projectile->bulletList[currBullet], .45f);
			SpriteSetSpriteSource(sprite, projectile->bulletSpriteSources[type]);
			AnimationPlay(animation, 8, 0.05f, false);
		}

		PhysicsPtr physics = GameObjectGetPhysics(projectile->bulletList[currBullet]);
		Vector2D velocity = *PhysicsGetVelocity(physics);
		Vector2DSet(&velocity, velocity.x * .15f, velocity.y * .15f);
		PhysicsSetVelocity(physics, &velocity);
	}
}