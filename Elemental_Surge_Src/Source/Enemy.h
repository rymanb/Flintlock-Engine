//------------------------------------------------------------------------------
//
// Filename: Enemy.h
// Authors : Anthon Reid
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

#pragma once

//------------------------------------------------------------------------------
// Include Files:
//------------------------------------------------------------------------------
#include "Vector2D.h"
#include "TextManager.h"
#include "BulletManager.h"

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
	typedef struct AEGfxVertexList AEGfxVertexList;
	typedef struct AEGfxTexture AEGfxTexture;
	typedef struct AEGfxTexture* AEGfxTexturePtr;
	typedef struct Camera* CameraPtr;
	typedef struct Sprite* SpritePtr;
	typedef struct Transform* TransformPtr;
	typedef int Health;
//------------------------------------------------------------------------------
// Public Constants:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Structures:
//------------------------------------------------------------------------------
	typedef enum EnemyTypes
	{
		ENEMYINVALID = -1,
		GRUNT,
		GOOMBA,
		BRUTE,
		RANGED,
		EMPTY4,
		EMPTY5,
		EGOOMBA,
		FGOOMBA,
		LGOOMBA,
		EGRUNT,
		FGRUNT,
		LGRUNT,
		EBRUTE,
		FBRUTE,
		LBRUTE,
		ERANGED,
		FRANGED,
		LRANGED,
		BOSS,
		TYPE
	}EnemyTypes; 
		
	typedef enum MoveDir
	{
		left,
		right,
		none,
		EDir
	}MoveDir;
	
	enum Mesh
	{
		_2x1,
		_2x2,
		_3x2,
		_3x3,
		_4x3,
		_4x4,
		_1x1,
		_5x4,
		_5x5,
		MESH
	};

	
	typedef enum EnemyAlertStatus
	{
		WHO = -1,
		Sighted,
		Contact,
		Searching,
		AreaSecure,

	}EnemyAlertStatus;

	typedef enum Behaviour
	{
		Chillin = -1,
		Break,
		Patrolling,
		Investigating,
		Rushing,
		Attacking,
		Dying,
		SpecialBehaviour,

	}Behaviour;

	typedef enum EnemyAnimation
	{
		HostileAnim,
		MovingAnim,
		InactiveAnim,
		SlainAnim,
		SpecialAnim,
	}EnemyAnimation;

	enum ElementCollision
	{
		NOCOLLISION,
		LCOLLISION,
		FCOLLISION,
		ECOLLISION,
	};

	typedef enum EnemyState
	{
		SADGE = -1,
		HOSTILE,
		INACTIVE,
		MOVING,
		SLAIN,
		SPECIALACTION,
		STATE

	}EnemyState;

	typedef struct EnemySprite
	{
		AEGfxVertexList* vertexList[MESH];
		AEGfxTexture* texture[STATE];
		SpriteSourcePtr spriteSrc[STATE];

	}EnemySprite;

	typedef struct EnemyHealthSprite
	{

		AEGfxVertexList* healthVertex;
		AEGfxTexture* healthTexture[2];
		SpriteSourcePtr healthSpriteSrc[2];
		GameObjectPtr healthObject[2];
		SpritePtr healthSpr[2];
		TransformPtr healthTrans[2];

	}EnemyHealthSprite;

	typedef struct EnemyBehviourTimer
	{
		float enemyWaitTimer;
		float enemyAttackTimer;
		float searchTimer;
		float deathTimer;
		float specialActionTimer;
	}Timer;

	typedef struct enemyDetectionCollider
	{
		float angleOfSight;
		float contactRange;
		float detectionRange;
		float attackRange;
		float chaseRange;
		float fieldOfView;
		float objApproachAngle;
		float dist;
		float Speed;
		bool PlayerDetected;
		bool canChase;
		bool canMove[EDir];

		int collidingAbility;
		int actionChance;
		Vector2D lastKnowPos;
	}DetectionCollider;

	typedef struct Enemy
	{
		Timer timer;
		EnemySprite sprite;
		EnemyHealthSprite healthSprite;
		GameObjectPtr enemyObject;
		EnemyTypes type;
		DetectionCollider detectionCol;
		Behaviour behaviour;
		MoveDir moveDir;
		EnemyAlertStatus alertStatus;
		EnemyState state;
		EnemyAnimation anim;

		textManager text;

		Projectile arrows;

	}Enemy;
//------------------------------------------------------------------------------
// Public Variables:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------

// Initialize the ...
void EnemyInit(Enemy* enemy, const char* name);
void EnemyCreate(Enemy* enemy, const char* texturepath);
void EnemyCheckIfAlive(Enemy* enemy);

bool EnemyIsGoomba(int type);
bool EnemyIsGrunt(int type);
bool EnemyIsBrute(int type);
bool EnemyIsRanged(int type);


bool EnemyIsEarthType(int type);
bool EnemyIsFireType(int type);
bool EnemyIsLightningType(int type);
bool EnemyIsDefaultType(int type);
int EnemyGetElementTypeForMapManager(int type);

void EnemyDrawHealth(Enemy* enemy, CameraPtr cam);
void EnemyHealthShutdown(Enemy* enemy);
void EnemyHealthUnload(Enemy* enemy);
//------------------------------------------------------------------------------

#ifdef __cplusplus
}                       /* End of extern "C" { */
#endif

