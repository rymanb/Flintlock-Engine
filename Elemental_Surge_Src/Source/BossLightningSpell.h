//------------------------------------------------------------------------------
//
// Filename: BossLightningSpell.h
// Authors : Cyrus Bozorgzad
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

#pragma once

//------------------------------------------------------------------------------
// Include Files:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------

#ifdef __cplusplus
extern "C" {
	/* Assume C declarations for C++ */
#endif

//------------------------------------------------------------------------------
// Forward References:
//------------------------------------------------------------------------------
	typedef struct GameObject* GameObjectPtr;
	typedef struct SpriteSource* SpriteSourcePtr;
	typedef struct Vector2D Vector2D;
	typedef enum CollisionType CollisionType;
	typedef enum Direction Direction;
	typedef enum State State;
	typedef enum VerticalDisplacement VerticalDisplacement;
	typedef enum HorizontalDisplacement HorizontalDisplacement;
	typedef enum AttackingStance AttackingStance;
	typedef enum AnimationType AnimationType;
	typedef struct AEGfxVertexList AEGfxVertexList;
	typedef struct AEGfxTexture AEGfxTexture;
	typedef struct AEGfxTexture* AEGfxTexturePtr;
	typedef struct Camera* CameraPtr;
	typedef struct Boss Boss;
	typedef struct Map* MapPtr;
	typedef struct LightningTraps LightningTraps;
	typedef enum BossState BossState;
//------------------------------------------------------------------------------
// Public Constants:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Structures:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Variables:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------
	void LightningTrapSpawn(int num);

	void LightningTrapLoad();

	void LightningTrapInit(Boss* Gabriel);

	void LightningTrapUpdate(float dt);

	void  LightningTrapDraw(CameraPtr camera);

	void LightningTrapShutdown();

	void LightningTrapUnload();

	void LightningTrapSetParent(LightningTraps* traps, GameObjectPtr parent);

	void LighningAbilityCollision();
//------------------------------------------------------------------------------

#ifdef __cplusplus
}                       /* End of extern "C" { */
#endif

