//------------------------------------------------------------------------------
//
// Filename: BulletManager.h
// Authors : Cyrus Bozorgzad
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

#pragma once

//------------------------------------------------------------------------------
// Include Files:
//------------------------------------------------------------------------------
#include "Bullet.h"
#define MAX_BULLETS 20
//------------------------------------------------------------------------------

#ifdef __cplusplus
extern "C" {
	/* Assume C declarations for C++ */
#endif

//------------------------------------------------------------------------------
// Forward References:
//------------------------------------------------------------------------------
	typedef enum BulletType BulletType;
	typedef struct GameObject* GameObjectPtr;
	typedef struct Camera* CameraPtr;
	typedef struct MapManager MapManager;

	typedef struct SpriteSource* SpriteSourcePtr;
	typedef struct Vector2D Vector2D;

	typedef enum SOUNDFX SOUNDFX;


	typedef struct AEGfxVertexList AEGfxVertexList;
	typedef struct AEGfxTexture AEGfxTexture;
	typedef struct AEGfxTexture* AEGfxTexturePtr;
//------------------------------------------------------------------------------
// Public Constants:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Structures:
//------------------------------------------------------------------------------
	typedef struct BossProjectile
	{
		float homingTimer[MAX_BULLETS];
		float lifetimer[MAX_BULLETS];
		float motionAngle[MAX_BULLETS];
		float distance[MAX_BULLETS];

		Vector2D targetLoc[MAX_BULLETS];
		Vector2D newVelocity[MAX_BULLETS];
		Vector2D velocity[MAX_BULLETS];
		Vector2D position[MAX_BULLETS];

		AEGfxVertexList* bossBulletMesh;

	}BossSpecificVariables;

	typedef struct Projectile
	{
		GameObjectPtr parent;
		GameObjectPtr bulletList[MAX_BULLETS];
		AEGfxTexture* bulletTextures[BT_MAXTYPES];
		AEGfxVertexList* bulletMesh;
		SpriteSourcePtr bulletSpriteSources[BT_MAXTYPES];
		int currentBullet;
		BulletType bulletType;

		BossSpecificVariables bossVar;

	}Projectile;
//------------------------------------------------------------------------------
// Public Variables:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------

// Initialize the ...

void BulletmanagerLoad(Projectile* projectile, BulletType type);

void BulletManagerInit(Projectile* projectile, BulletType type);

void BulletManagerReset(Projectile* projectile);

void BulletManagerSpawn(Projectile* projectile, Vector2D positon, Vector2D velocity);

void BulletManagerPlaySound(GameObjectPtr projectile);

void BulletManagerDraw(Projectile* projectile, CameraPtr camera);
// Update the ...
// Params:
//	 dt = Change in time (in seconds) since the last game loop.
void BulletManagerUpdate(Projectile* projectile, float dt);

void BulletManagerCheckMapCollisions(Projectile* projectile, MapManager* map);

// Shutdown the ...
void BulletManagerShutdown(Projectile* projectile);
void BulletManagerUnload(Projectile* projectile);


GameObjectPtr GetBulletGameObject(Projectile* projectile);


void BulletManagerCheckCollisions(Projectile* projectile, GameObjectPtr obj);

void BulletManagerSetParent(Projectile* projectile, GameObjectPtr parent);
//------------------------------------------------------------------------------

#ifdef __cplusplus
}                       /* End of extern "C" { */
#endif

