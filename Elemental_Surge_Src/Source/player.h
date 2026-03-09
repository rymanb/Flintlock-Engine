//------------------------------------------------------------------------------
//
// Filename: player.h
// Authors : Anthon Reid
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

#pragma once

//------------------------------------------------------------------------------
// Include Files:
//------------------------------------------------------------------------------
#include "elements.h"
#include "Enemy.h"
#include "BulletManager.h"
#include "Matrix2D.h"
#include "wisp.h"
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
	typedef struct Map* MapPtr;


//------------------------------------------------------------------------------
// Public Constants:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Structures:
//------------------------------------------------------------------------------
	enum playerSpriteType
	{
		Run,
		Idle,
		IdleAnimation,
		JumpWindup,
		Jump,
		Dash,
		Falling,
		AttackCharged,
		AttackWindUp,
		AttackRelease,
		Climbing,
		Death,
		Slide,
		Dodge,
		Pickup,
		SpriteType
	};

	typedef enum AttackingStance
	{
		OOF = -1,
		Relaxed,
		WindUp,
		Charged,
		Release,
		STANCE
	}AttackingStance;

	typedef enum Abilities
	{
		FIREBALL,
		EARTHPUNCH,
		LIGHNINGSTRIKE,
	}Abilities;

	typedef enum State
	{
		INVALID = -1,
		IDLE,
		IDLE2,
		RUNNING,
		JUMPING,
		DASHING,
		ATTACKING,
		CLIMBING,
		DYING,
		DODGING,
		INTERACTING,

	}State;

	typedef enum AnimationType
	{
		IDLEANIM,
		RUNNINGANIM,
		JUMPINGANIM,
		DASHINGANIM,
		ATTACKINGANIM,
		CLIMBINGANIM,
		DYINGANIM,
	}AnimationType;


	typedef enum VerticalDisplacement
	{
		SOMETHING = -1,
		RISING,
		FREEFALL,
		GROUNDED,

	}VerticalDisplacement;

	typedef enum HorizontalDisplacement
	{
		Another = -1,
		Moving,
		Stopping,
		stationary,
	}HorizontalDisplacement;

	typedef enum Direction
	{
		NONE,
		LEFT,
		RIGHT,

	}Direction;

	 typedef struct playerSprite
	 {
		 AEGfxTexture* Texture[ELEMENTS][SpriteType];

		 AEGfxVertexList* mesh[MESH];

		 SpriteSourcePtr SpriteSrc[ELEMENTS][SpriteType];

	 }sprite;

	 typedef struct Runes
	 {
		 ElementState Fire;
		 ElementState Earth;
		 ElementState Lightning;

		 float pickupTimer;
	 }Runes;

	typedef struct Player
	{
		 sprite sprite;

		 GameObjectPtr playerObject;

		 Elements currElement;
		 Elements prevElement;
		 Elements recentUnlocked;
		 VerticalDisplacement currVertPos;
		 HorizontalDisplacement currHoriPos;
		 Abilities CurrAbilities;
		 AttackingStance CurrStance;
		 State nextState;
		 State currState;

		 AnimationType currAnim;

		 Projectile bullet;

		 Wisp wisp;

		 Runes Runes;

	}Player;


//------------------------------------------------------------------------------
// Public Variables:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------
	void PlayerCreate(Player* player);
	void PlayerObjInit(Player* player, MapPtr map);
	void playerMovementController(Player*, float dt);
	void playerHealthUpdate(GameObjectPtr gameObject, CameraPtr cam);
	void playerManaUpdate(Player*, CameraPtr cam);
	const Vector2D* getGravity();
	const Vector2D* resetGravity();
	
	Direction GetPlayerDirection();
	void SetVerticalState(VerticalDisplacement vert);
	VerticalDisplacement GetVerticalPosition();
	void PlayerUnload(Player* player);
	void PlayerShutdown(Player* player);
	void SetPlayerState(Player* player, State newState);
	const Vector2D* getClimbingGravity();
	State getPlayerState();
	AttackingStance getPlayerStance();
	GameObjectPtr GetPlayerObj();

	void PlayerUpdate(MapManager* map, Player* player, float dt);


	void setHorizontalDisplacement(HorizontalDisplacement h);
	void PlayerDraw(Player* player, CameraPtr camera, MapManager* map);

	int getEarthStrength();
	HorizontalDisplacement GetHorizontalDisplacement();
	VerticalDisplacement GetVerticalDisplacement();

	float GetDt();
	const float GetDrag();
	void setPlayerStance(AttackingStance s);

	Direction GetPlayerDir();

	Player* getPlayerPtr();
	void PlayerInteracting(Player* player, float dt);

	const Vector2D* GetPlayerPos();

	GameObjectPtr PlayerGetParticle(Elements element);

	void switchDirections(Player* player);
	void SetPlayerDir(int newdir);
//------------------------------------------------------------------------------

#ifdef __cplusplus
}                       /* End of extern "C" { */
#endif

