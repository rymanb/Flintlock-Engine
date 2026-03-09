//------------------------------------------------------------------------------
//
// Filename: Boss.h
// Authors : Cyrus Bozorgzad
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

#pragma once

//------------------------------------------------------------------------------
// Include Files:
//------------------------------------------------------------------------------
#include "BulletManager.h"
#include "Enemy.h"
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
	typedef struct AudioController* AudioControllerPtr;
	typedef struct Camera* CameraPtr;
	typedef struct Boss Boss;
	typedef struct Map* MapPtr;
	typedef enum BossState BossState;
	typedef struct Player Player;
	typedef enum Vertical Vertical;
	typedef int Health;
//------------------------------------------------------------------------------
// Public Constants:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Structures:
//------------------------------------------------------------------------------
	typedef enum BossState
	{
		ROYALINVALID =-1,
		SPELLCASTING,
		HOVERING,
		IDLING,
		FALLING,
		RESTING,
		PERISHING,
		UNDRESSING,
		DRESSING,
		BOSS_STATE
	}BossState;

	typedef enum CastingState
	{
		CASTING,
		CHARGING,

	}CastingState;

	typedef enum Vertical
	{
		FLY,
		FALL,
		LAND,

	}Vertical;


	typedef enum BossDirection
	{
		HOVER_LEFT,
		HOVER_RIGHT,
		HOVER_AWAY,
		HOVER_TOWARDS,

	}BossDirection;
	
	typedef enum SPELL
	{
		ROCKSPIKES,
		LIGHTNINGTRAPS,
		FIREVOLLEYS,
		VOIDBLAST,
	}SPELL;

	typedef enum BossSpriteType
	{
		Move,
		Stop,
		SpellCharged,
		SpellWindUp,
		Perish,
		RoyalUnressing,
		Dressing,
		Drop,
		Vulnerable,
		BOSSSPRITE
	}BossSpriteType;

	typedef enum BossOrientation
	{
		ROYALNONE = -1,
		FRONT,
		SIDE,
		_3_4,
		BOSS_ORIENTATION
	}BossOrientation;
	typedef struct BossMovement
	{
		Vector2D moveDir;

		float angle;
		float actionTimer;
		float SpellTimer;
		float UndressTimer;
		float vulnerableTimer;
		float speechTimer;
		float speed;
		float distance;
		float orientationAngle;

		int nextAction;
		int nextSpell;
		int dir;
		int actionOnWallCollision;
		int spellOnWallCollision;

		int lastAction;

		int idleCounter;
		int HoverCounter;
		int SpellCounter;

		bool canMove;
		bool encounterSpeech;
		bool winSpeech;
		bool looseSpeech;


	
		
	}BossMovement;
	typedef struct BossSprite
	{
		AEGfxTexture* Texture[BOSS_ORIENTATION][BOSSSPRITE];

		AEGfxVertexList* mesh[MESH];

		SpriteSourcePtr SpriteSrc[BOSS_ORIENTATION][BOSSSPRITE];

	}BossSprite;

	typedef struct BossHealth {

		AEGfxTexture* healthTexture;
		AEGfxVertexList* healthMesh;
		SpriteSourcePtr healthSrc;
		GameObjectPtr healthObj;
		SpritePtr healthSprite;
		TransformPtr healthTrans;

		Health currentHealthCap;

	}BossHealth;

	typedef struct BossSheild {

		AEGfxTexture* sheildTexture;
		AEGfxVertexList* sheildMesh;
		SpriteSourcePtr sheildSrc;
		GameObjectPtr sheildObj;
		SpritePtr sheildSprite;
		TransformPtr sheildTrans;

	}BossSheild;

	typedef struct Boss
	{
		BossMovement movement;
		DetectionCollider visionCollider;
		GameObjectPtr Object;
		BossSprite sprite;
		Projectile SoulFire;
		BossOrientation orientation;
		BossDirection direction;
		BossState state;
		AttackingStance stance;
		CastingState castState;
		MoveDir dir;
		Vertical verticalPos;
		BossHealth health;
		BossSheild sheild;
		EnemyTypes type;
		Vector2D spawnLoc;
		textManager speech;
	}Boss;
//------------------------------------------------------------------------------
// Public Variables:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------
	void BossLoad(Boss* Gabriel, MapPtr map);

// Initialize the ...
	void BossInit(Boss* Gabriel, const char* name);

	// Update the ...
	// Params:
	//	 dt = Change in time (in seconds) since the last game loop.
	void BossUpdate(Boss* Gabriel,float dt);

	void BossDraw(Boss* Gabriel, MapManager* map, CameraPtr camera);

	void BossCollisionChecks(MapManager* map, Boss* Gabriel);

	// Shutdown the ...
	void BossShutdown(Boss* Gabriel);

	void BossUnLoad(Boss* Gabriel);

	BossState getBossState();

	void BossHealthDraw(Boss* Gabriel, CameraPtr cam);

	void SetBossVerticalPosition(Vertical vert);

	void BossDeathResolve(Boss* Gabriel, Player* player, AudioControllerPtr audio, float dt);


	Vertical GetBossVerticalPosition();

//------------------------------------------------------------------------------

#ifdef __cplusplus
}                       /* End of extern "C" { */
#endif

