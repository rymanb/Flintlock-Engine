//------------------------------------------------------------------------------
//
// Filename: Enemy.c
// Authors : Anthon Reid
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "AEEngine.h"
#include "Enemy.h"
#include "Mesh.h"
#include "SpriteSource.h"
#include "Vector2D.h"
#include "Transform.h"
#include "GameObject.h"
#include "GameObjectFactory.h"
#include "Sprite.h"
#include "Stream.h"
#include "Trace.h"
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

// Initialize the ...
void EnemyCreate(Enemy* enemy, const char* texturepath) {
	char pathName[FILENAME_MAX] = "";

	TextManagerLoad(&enemy->text, WHITE);

	enemy->sprite.vertexList[_1x1] = MeshCreateQuad(0.5f, 0.5f, 1.0f, 1.0f, "Mesh1x1");
	enemy->sprite.vertexList[_2x2] = MeshCreateQuad(0.5f, 0.5f, 1.0f / 2, 1.0f / 2, "Mesh2x2");
	enemy->sprite.vertexList[_3x2] = MeshCreateQuad(0.5f, 0.5f, 1.0f / 3, 1.0f / 2, "Mesh3x3");
	enemy->sprite.vertexList[_3x3] = MeshCreateQuad(0.5f, 0.5f, 1.0f / 3, 1.0f / 3, "Mesh3x3");
	enemy->sprite.vertexList[_4x3] = MeshCreateQuad(0.5f, 0.5f, 1.0f / 4, 1.0f / 3, "Mesh4x3");

	enemy->healthSprite.healthVertex = MeshCreateQuadCorner(1.0f, 1.0f, 1.0f, 1.0f, "Mesh1x1");
	enemy->healthSprite.healthTexture[0] = AEGfxTextureLoad("./Assets/enemy/Enemy_Health.png");
	enemy->healthSprite.healthSpriteSrc[0] = SpriteSourceCreate(1, 1, enemy->healthSprite.healthTexture[0]);


	enemy->healthSprite.healthTexture[1] = AEGfxTextureLoad("./Assets/enemy/Enemy_Health_Yellow.png");
	enemy->healthSprite.healthSpriteSrc[1] = SpriteSourceCreate(1, 1, enemy->healthSprite.healthTexture[1]);


	if (EnemyIsGoomba(enemy->type))
	{
		switch (enemy->type)
		{
		case EGOOMBA:
			sprintf_s(pathName, _countof(pathName), "Assets/enemy/Goomba/E/Idle.png");
			enemy->sprite.texture[INACTIVE] = AEGfxTextureLoad(pathName);
			AE_ASSERT_MESG(enemy->sprite.texture[INACTIVE], "Failed to create texture1!!");


			sprintf_s(pathName, _countof(pathName), "Assets/enemy/Goomba/E/Running.png");
			enemy->sprite.texture[MOVING] = AEGfxTextureLoad(pathName);
			AE_ASSERT_MESG(enemy->sprite.texture[MOVING], "Failed to create texture1!!");


			sprintf_s(pathName, _countof(pathName), "Assets/enemy/Goomba/E/Dying.png");
			enemy->sprite.texture[SLAIN] = AEGfxTextureLoad(pathName);
			AE_ASSERT_MESG(enemy->sprite.texture[SLAIN], "Failed to create texture1!!");


			enemy->sprite.spriteSrc[INACTIVE] = SpriteSourceCreate(1, 1, enemy->sprite.texture[INACTIVE]);
			enemy->sprite.spriteSrc[MOVING] = SpriteSourceCreate(2, 2, enemy->sprite.texture[MOVING]);
			enemy->sprite.spriteSrc[SLAIN] = SpriteSourceCreate(3, 3, enemy->sprite.texture[SLAIN]);
			break;
			break;

		case FGOOMBA:
			sprintf_s(pathName, _countof(pathName), "Assets/enemy/Goomba/F/Idle.png");
			enemy->sprite.texture[INACTIVE] = AEGfxTextureLoad(pathName);
			AE_ASSERT_MESG(enemy->sprite.texture[INACTIVE], "Failed to create texture1!!");


			sprintf_s(pathName, _countof(pathName), "Assets/enemy/Goomba/F/Running.png");
			enemy->sprite.texture[MOVING] = AEGfxTextureLoad(pathName);
			AE_ASSERT_MESG(enemy->sprite.texture[MOVING], "Failed to create texture1!!");


			sprintf_s(pathName, _countof(pathName), "Assets/enemy/Goomba/F/Dying.png");
			enemy->sprite.texture[SLAIN] = AEGfxTextureLoad(pathName);
			AE_ASSERT_MESG(enemy->sprite.texture[SLAIN], "Failed to create texture1!!");


			enemy->sprite.spriteSrc[INACTIVE] = SpriteSourceCreate(1, 1, enemy->sprite.texture[INACTIVE]);
			enemy->sprite.spriteSrc[MOVING] = SpriteSourceCreate(2, 2, enemy->sprite.texture[MOVING]);
			enemy->sprite.spriteSrc[SLAIN] = SpriteSourceCreate(3, 3, enemy->sprite.texture[SLAIN]);
			break;
			break;

		case LGOOMBA:
			sprintf_s(pathName, _countof(pathName), "Assets/enemy/Goomba/L/Idle.png");
			enemy->sprite.texture[INACTIVE] = AEGfxTextureLoad(pathName);
			AE_ASSERT_MESG(enemy->sprite.texture[INACTIVE], "Failed to create texture1!!");

			
			sprintf_s(pathName, _countof(pathName), "Assets/enemy/Goomba/L/Running.png");
			enemy->sprite.texture[MOVING] = AEGfxTextureLoad(pathName);
			AE_ASSERT_MESG(enemy->sprite.texture[MOVING], "Failed to create texture1!!");


			sprintf_s(pathName, _countof(pathName), "Assets/enemy/Goomba/L/Dying.png");
			enemy->sprite.texture[SLAIN] = AEGfxTextureLoad(pathName);
			AE_ASSERT_MESG(enemy->sprite.texture[SLAIN], "Failed to create texture1!!");


			enemy->sprite.spriteSrc[INACTIVE] = SpriteSourceCreate(1, 1, enemy->sprite.texture[INACTIVE]);
			enemy->sprite.spriteSrc[MOVING] = SpriteSourceCreate(2, 2, enemy->sprite.texture[MOVING]);
			enemy->sprite.spriteSrc[SLAIN] = SpriteSourceCreate(3, 3, enemy->sprite.texture[SLAIN]);
			break;

		default:
			sprintf_s(pathName, _countof(pathName), "Assets/enemy/Goomba/%sIdle.png", texturepath);
			enemy->sprite.texture[INACTIVE] = AEGfxTextureLoad(pathName);
			AE_ASSERT_MESG(enemy->sprite.texture[INACTIVE], "Failed to create texture1!!");


			sprintf_s(pathName, _countof(pathName), "Assets/enemy/Goomba/%sRunning.png", texturepath);
			enemy->sprite.texture[MOVING] = AEGfxTextureLoad(pathName);
			AE_ASSERT_MESG(enemy->sprite.texture[MOVING], "Failed to create texture1!!");


			sprintf_s(pathName, _countof(pathName), "Assets/enemy/Goomba/%sDeath.png", texturepath);
			enemy->sprite.texture[SLAIN] = AEGfxTextureLoad(pathName);
			AE_ASSERT_MESG(enemy->sprite.texture[SLAIN], "Failed to create texture1!!");


			enemy->sprite.spriteSrc[INACTIVE] = SpriteSourceCreate(1, 1, enemy->sprite.texture[INACTIVE]);
			enemy->sprite.spriteSrc[MOVING] = SpriteSourceCreate(2, 2, enemy->sprite.texture[MOVING]);
			enemy->sprite.spriteSrc[SLAIN] = SpriteSourceCreate(3, 3, enemy->sprite.texture[SLAIN]);
			break;
		}

	}

	else if(EnemyIsGrunt(enemy->type))
	{
		switch (enemy->type)
		{
		case EGRUNT:
			sprintf_s(pathName, _countof(pathName), "Assets/enemy/Grunt/E/Idle.png");
			enemy->sprite.texture[INACTIVE] = AEGfxTextureLoad(pathName);
			AE_ASSERT_MESG(enemy->sprite.texture[INACTIVE], "Failed to create texture1!!");

			sprintf_s(pathName, _countof(pathName), "Assets/enemy/Grunt/E/Running.png");
			enemy->sprite.texture[MOVING] = AEGfxTextureLoad(pathName);
			AE_ASSERT_MESG(enemy->sprite.texture[MOVING], "Failed to create texture1!!");

			sprintf_s(pathName, _countof(pathName), "Assets/enemy/Grunt/E/Attacking.png");
			enemy->sprite.texture[HOSTILE] = AEGfxTextureLoad(pathName);
			AE_ASSERT_MESG(enemy->sprite.texture[HOSTILE], "Failed to create texture1!!");

			sprintf_s(pathName, _countof(pathName), "Assets/enemy/Grunt/E/Dying.png");
			enemy->sprite.texture[SLAIN] = AEGfxTextureLoad(pathName);
			AE_ASSERT_MESG(enemy->sprite.texture[SLAIN], "Failed to create texture1!!");
			
			sprintf_s(pathName, _countof(pathName), "Assets/enemy/Grunt/E/Parry.png");
			enemy->sprite.texture[SPECIALACTION] = AEGfxTextureLoad(pathName);
			AE_ASSERT_MESG(enemy->sprite.texture[SPECIALACTION], "Failed to create texture1!!");


			enemy->sprite.spriteSrc[INACTIVE] = SpriteSourceCreate(1, 1, enemy->sprite.texture[INACTIVE]);
			enemy->sprite.spriteSrc[MOVING] = SpriteSourceCreate(3, 3, enemy->sprite.texture[MOVING]);
			enemy->sprite.spriteSrc[HOSTILE] = SpriteSourceCreate(3, 2, enemy->sprite.texture[HOSTILE]);
			enemy->sprite.spriteSrc[SLAIN] = SpriteSourceCreate(3, 3, enemy->sprite.texture[SLAIN]);
			enemy->sprite.spriteSrc[SPECIALACTION] = SpriteSourceCreate(2, 2, enemy->sprite.texture[SPECIALACTION]);
			break;

		case FGRUNT:
			sprintf_s(pathName, _countof(pathName), "Assets/enemy/Grunt/F/Idle.png");
			enemy->sprite.texture[INACTIVE] = AEGfxTextureLoad(pathName);
			AE_ASSERT_MESG(enemy->sprite.texture[INACTIVE], "Failed to create texture1!!");

			sprintf_s(pathName, _countof(pathName), "Assets/enemy/Grunt/F/Running.png");
			enemy->sprite.texture[MOVING] = AEGfxTextureLoad(pathName);
			AE_ASSERT_MESG(enemy->sprite.texture[MOVING], "Failed to create texture1!!");

			sprintf_s(pathName, _countof(pathName), "Assets/enemy/Grunt/F/Attacking.png");
			enemy->sprite.texture[HOSTILE] = AEGfxTextureLoad(pathName);
			AE_ASSERT_MESG(enemy->sprite.texture[HOSTILE], "Failed to create texture1!!");

			sprintf_s(pathName, _countof(pathName), "Assets/enemy/Grunt/F/Dying.png");
			enemy->sprite.texture[SLAIN] = AEGfxTextureLoad(pathName);
			AE_ASSERT_MESG(enemy->sprite.texture[SLAIN], "Failed to create texture1!!");
			
			
			sprintf_s(pathName, _countof(pathName), "Assets/enemy/Grunt/F/Parry.png");
			enemy->sprite.texture[SPECIALACTION] = AEGfxTextureLoad(pathName);
			AE_ASSERT_MESG(enemy->sprite.texture[SPECIALACTION], "Failed to create texture1!!");


			enemy->sprite.spriteSrc[INACTIVE] = SpriteSourceCreate(1, 1, enemy->sprite.texture[INACTIVE]);
			enemy->sprite.spriteSrc[MOVING] = SpriteSourceCreate(3, 3, enemy->sprite.texture[MOVING]);
			enemy->sprite.spriteSrc[HOSTILE] = SpriteSourceCreate(3, 2, enemy->sprite.texture[HOSTILE]);
			enemy->sprite.spriteSrc[SLAIN] = SpriteSourceCreate(3, 3, enemy->sprite.texture[SLAIN]);
			enemy->sprite.spriteSrc[SPECIALACTION] = SpriteSourceCreate(2, 2, enemy->sprite.texture[SPECIALACTION]);

			break;

		case LGRUNT:
			sprintf_s(pathName, _countof(pathName), "Assets/enemy/Grunt/L/Idle.png");
			enemy->sprite.texture[INACTIVE] = AEGfxTextureLoad(pathName);
			AE_ASSERT_MESG(enemy->sprite.texture[INACTIVE], "Failed to create texture1!!");

			sprintf_s(pathName, _countof(pathName), "Assets/enemy/Grunt/L/Running.png");
			enemy->sprite.texture[MOVING] = AEGfxTextureLoad(pathName);
			AE_ASSERT_MESG(enemy->sprite.texture[MOVING], "Failed to create texture1!!");

			sprintf_s(pathName, _countof(pathName), "Assets/enemy/Grunt/L/Attacking.png");
			enemy->sprite.texture[HOSTILE] = AEGfxTextureLoad(pathName);
			AE_ASSERT_MESG(enemy->sprite.texture[HOSTILE], "Failed to create texture1!!");

			sprintf_s(pathName, _countof(pathName), "Assets/enemy/Grunt/L/Dying.png");
			enemy->sprite.texture[SLAIN] = AEGfxTextureLoad(pathName);
			AE_ASSERT_MESG(enemy->sprite.texture[SLAIN], "Failed to create texture1!!");
			
			sprintf_s(pathName, _countof(pathName), "Assets/enemy/Grunt/L/Parry.png");
			enemy->sprite.texture[SPECIALACTION] = AEGfxTextureLoad(pathName);
			AE_ASSERT_MESG(enemy->sprite.texture[SPECIALACTION], "Failed to create texture1!!");


			enemy->sprite.spriteSrc[INACTIVE] = SpriteSourceCreate(1, 1, enemy->sprite.texture[INACTIVE]);
			enemy->sprite.spriteSrc[MOVING] = SpriteSourceCreate(3, 3, enemy->sprite.texture[MOVING]);
			enemy->sprite.spriteSrc[HOSTILE] = SpriteSourceCreate(3, 2, enemy->sprite.texture[HOSTILE]);
			enemy->sprite.spriteSrc[SLAIN] = SpriteSourceCreate(3, 3, enemy->sprite.texture[SLAIN]);
			enemy->sprite.spriteSrc[SPECIALACTION] = SpriteSourceCreate(2, 2, enemy->sprite.texture[SPECIALACTION]);
			break;

		default:
			sprintf_s(pathName, _countof(pathName), "Assets/enemy/Grunt/%sIdle.png", texturepath);
			enemy->sprite.texture[INACTIVE] = AEGfxTextureLoad(pathName);
			AE_ASSERT_MESG(enemy->sprite.texture[INACTIVE], "Failed to create texture1!!");

			sprintf_s(pathName, _countof(pathName), "Assets/enemy/Grunt/%sRunning.png", texturepath);
			enemy->sprite.texture[MOVING] = AEGfxTextureLoad(pathName);
			AE_ASSERT_MESG(enemy->sprite.texture[MOVING], "Failed to create texture1!!");

			sprintf_s(pathName, _countof(pathName), "Assets/enemy/Grunt/%sAttack.png", texturepath);
			enemy->sprite.texture[HOSTILE] = AEGfxTextureLoad(pathName);
			AE_ASSERT_MESG(enemy->sprite.texture[HOSTILE], "Failed to create texture1!!");

			sprintf_s(pathName, _countof(pathName), "Assets/enemy/Grunt/%sDeath.png", texturepath);
			enemy->sprite.texture[SLAIN] = AEGfxTextureLoad(pathName);
			AE_ASSERT_MESG(enemy->sprite.texture[SLAIN], "Failed to create texture1!!");


			enemy->sprite.spriteSrc[INACTIVE] = SpriteSourceCreate(1, 1, enemy->sprite.texture[INACTIVE]);
			enemy->sprite.spriteSrc[MOVING] = SpriteSourceCreate(3, 3, enemy->sprite.texture[MOVING]);
			enemy->sprite.spriteSrc[HOSTILE] = SpriteSourceCreate(3, 2, enemy->sprite.texture[HOSTILE]);
			enemy->sprite.spriteSrc[SLAIN] = SpriteSourceCreate(3, 3, enemy->sprite.texture[SLAIN]);
			break;
		}
	}

	else if (EnemyIsBrute(enemy->type))
	{
		switch (enemy->type)
		{
		case EBRUTE:
			sprintf_s(pathName, _countof(pathName), "Assets/enemy/Brute/E/Idle.png");
			enemy->sprite.texture[INACTIVE] = AEGfxTextureLoad(pathName);
			AE_ASSERT_MESG(enemy->sprite.texture[INACTIVE], "Failed to create texture1!!");

			sprintf_s(pathName, _countof(pathName), "Assets/enemy/Brute/E/Running.png");
			enemy->sprite.texture[MOVING] = AEGfxTextureLoad(pathName);
			AE_ASSERT_MESG(enemy->sprite.texture[MOVING], "Failed to create texture1!!");

			sprintf_s(pathName, _countof(pathName), "Assets/enemy/Brute/E/Attacking.png");
			enemy->sprite.texture[HOSTILE] = AEGfxTextureLoad(pathName);
			AE_ASSERT_MESG(enemy->sprite.texture[HOSTILE], "Failed to create texture1!!");

			sprintf_s(pathName, _countof(pathName), "Assets/enemy/Brute/E/Dying.png");
			enemy->sprite.texture[SLAIN] = AEGfxTextureLoad(pathName);
			AE_ASSERT_MESG(enemy->sprite.texture[SLAIN], "Failed to create texture1!!");


			sprintf_s(pathName, _countof(pathName), "Assets/enemy/Brute/E/Blocking.png");
			enemy->sprite.texture[SPECIALACTION] = AEGfxTextureLoad(pathName);
			AE_ASSERT_MESG(enemy->sprite.texture[SPECIALACTION], "Failed to create texture1!!");


			enemy->sprite.spriteSrc[INACTIVE] = SpriteSourceCreate(1, 1, enemy->sprite.texture[INACTIVE]);
			enemy->sprite.spriteSrc[MOVING] = SpriteSourceCreate(3, 3, enemy->sprite.texture[MOVING]);
			enemy->sprite.spriteSrc[HOSTILE] = SpriteSourceCreate(3, 3, enemy->sprite.texture[HOSTILE]);
			enemy->sprite.spriteSrc[SLAIN] = SpriteSourceCreate(4, 3, enemy->sprite.texture[SLAIN]);
			enemy->sprite.spriteSrc[SPECIALACTION] = SpriteSourceCreate(3, 2, enemy->sprite.texture[SPECIALACTION]);
			break;

		case FBRUTE:
			sprintf_s(pathName, _countof(pathName), "Assets/enemy/Brute/F/Idle.png");
			enemy->sprite.texture[INACTIVE] = AEGfxTextureLoad(pathName);
			AE_ASSERT_MESG(enemy->sprite.texture[INACTIVE], "Failed to create texture1!!");

			sprintf_s(pathName, _countof(pathName), "Assets/enemy/Brute/F/Running.png");
			enemy->sprite.texture[MOVING] = AEGfxTextureLoad(pathName);
			AE_ASSERT_MESG(enemy->sprite.texture[MOVING], "Failed to create texture1!!");

			sprintf_s(pathName, _countof(pathName), "Assets/enemy/Brute/F/Attacking.png");
			enemy->sprite.texture[HOSTILE] = AEGfxTextureLoad(pathName);
			AE_ASSERT_MESG(enemy->sprite.texture[HOSTILE], "Failed to create texture1!!");

			sprintf_s(pathName, _countof(pathName), "Assets/enemy/Brute/F/Dying.png");
			enemy->sprite.texture[SLAIN] = AEGfxTextureLoad(pathName);
			AE_ASSERT_MESG(enemy->sprite.texture[SLAIN], "Failed to create texture1!!");

			sprintf_s(pathName, _countof(pathName), "Assets/enemy/Brute/F/Blocking.png");
			enemy->sprite.texture[SPECIALACTION] = AEGfxTextureLoad(pathName);
			AE_ASSERT_MESG(enemy->sprite.texture[SPECIALACTION], "Failed to create texture1!!");


			enemy->sprite.spriteSrc[INACTIVE] = SpriteSourceCreate(1, 1, enemy->sprite.texture[INACTIVE]);
			enemy->sprite.spriteSrc[MOVING] = SpriteSourceCreate(3, 3, enemy->sprite.texture[MOVING]);
			enemy->sprite.spriteSrc[HOSTILE] = SpriteSourceCreate(3, 3, enemy->sprite.texture[HOSTILE]);
			enemy->sprite.spriteSrc[SLAIN] = SpriteSourceCreate(4, 3, enemy->sprite.texture[SLAIN]);
			enemy->sprite.spriteSrc[SPECIALACTION] = SpriteSourceCreate(3, 2, enemy->sprite.texture[SPECIALACTION]);
			break;

		case LBRUTE:
			sprintf_s(pathName, _countof(pathName), "Assets/enemy/Brute/L/Idle.png");
			enemy->sprite.texture[INACTIVE] = AEGfxTextureLoad(pathName);
			AE_ASSERT_MESG(enemy->sprite.texture[INACTIVE], "Failed to create texture1!!");

			sprintf_s(pathName, _countof(pathName), "Assets/enemy/Brute/L/Running.png");
			enemy->sprite.texture[MOVING] = AEGfxTextureLoad(pathName);
			AE_ASSERT_MESG(enemy->sprite.texture[MOVING], "Failed to create texture1!!");

			sprintf_s(pathName, _countof(pathName), "Assets/enemy/Brute/L/Attacking.png");
			enemy->sprite.texture[HOSTILE] = AEGfxTextureLoad(pathName);
			AE_ASSERT_MESG(enemy->sprite.texture[HOSTILE], "Failed to create texture1!!");

			sprintf_s(pathName, _countof(pathName), "Assets/enemy/Brute/L/Dying.png");
			enemy->sprite.texture[SLAIN] = AEGfxTextureLoad(pathName);
			AE_ASSERT_MESG(enemy->sprite.texture[SLAIN], "Failed to create texture1!!");


			sprintf_s(pathName, _countof(pathName), "Assets/enemy/Brute/L/Blocking.png");
			enemy->sprite.texture[SPECIALACTION] = AEGfxTextureLoad(pathName);
			AE_ASSERT_MESG(enemy->sprite.texture[SPECIALACTION], "Failed to create texture1!!");


			enemy->sprite.spriteSrc[INACTIVE] = SpriteSourceCreate(1, 1, enemy->sprite.texture[INACTIVE]);
			enemy->sprite.spriteSrc[MOVING] = SpriteSourceCreate(3, 3, enemy->sprite.texture[MOVING]);
			enemy->sprite.spriteSrc[HOSTILE] = SpriteSourceCreate(3, 3, enemy->sprite.texture[HOSTILE]);
			enemy->sprite.spriteSrc[SLAIN] = SpriteSourceCreate(4, 3, enemy->sprite.texture[SLAIN]);
			enemy->sprite.spriteSrc[SPECIALACTION] = SpriteSourceCreate(3, 2, enemy->sprite.texture[SPECIALACTION]);
			break;

		default:
			sprintf_s(pathName, _countof(pathName), "Assets/enemy/Brute/%sIdle.png", texturepath);
			enemy->sprite.texture[INACTIVE] = AEGfxTextureLoad(pathName);
			AE_ASSERT_MESG(enemy->sprite.texture[INACTIVE], "Failed to create texture1!!");

			sprintf_s(pathName, _countof(pathName), "Assets/enemy/Brute/%sRunning.png", texturepath);
			enemy->sprite.texture[MOVING] = AEGfxTextureLoad(pathName);
			AE_ASSERT_MESG(enemy->sprite.texture[MOVING], "Failed to create texture1!!");

			sprintf_s(pathName, _countof(pathName), "Assets/enemy/Brute/%sAttack.png", texturepath);
			enemy->sprite.texture[HOSTILE] = AEGfxTextureLoad(pathName);
			AE_ASSERT_MESG(enemy->sprite.texture[HOSTILE], "Failed to create texture1!!");

			sprintf_s(pathName, _countof(pathName), "Assets/enemy/Brute/%sDeath.png", texturepath);
			enemy->sprite.texture[SLAIN] = AEGfxTextureLoad(pathName);
			AE_ASSERT_MESG(enemy->sprite.texture[SLAIN], "Failed to create texture1!!");


			enemy->sprite.spriteSrc[INACTIVE] = SpriteSourceCreate(1, 1, enemy->sprite.texture[INACTIVE]);
			enemy->sprite.spriteSrc[MOVING] = SpriteSourceCreate(3, 3, enemy->sprite.texture[MOVING]);
			enemy->sprite.spriteSrc[HOSTILE] = SpriteSourceCreate(3, 2, enemy->sprite.texture[HOSTILE]);
			enemy->sprite.spriteSrc[SLAIN] = SpriteSourceCreate(4, 3, enemy->sprite.texture[SLAIN]);
			break;
		}

	}
	else if (EnemyIsRanged(enemy->type))
	{
		switch (enemy->type)
		{
		case ERANGED:
			sprintf_s(pathName, _countof(pathName), "Assets/enemy/Ranged/E/Idle.png");
			enemy->sprite.texture[INACTIVE] = AEGfxTextureLoad(pathName);
			AE_ASSERT_MESG(enemy->sprite.texture[INACTIVE], "Failed to create texture1!!");

			sprintf_s(pathName, _countof(pathName), "Assets/enemy/Ranged/E/Running.png");
			enemy->sprite.texture[MOVING] = AEGfxTextureLoad(pathName);
			AE_ASSERT_MESG(enemy->sprite.texture[MOVING], "Failed to create texture1!!");

			sprintf_s(pathName, _countof(pathName), "Assets/enemy/Ranged/E/Attacking.png");
			enemy->sprite.texture[HOSTILE] = AEGfxTextureLoad(pathName);
			AE_ASSERT_MESG(enemy->sprite.texture[HOSTILE], "Failed to create texture1!!");

			sprintf_s(pathName, _countof(pathName), "Assets/enemy/Ranged/E/Dying.png");
			enemy->sprite.texture[SLAIN] = AEGfxTextureLoad(pathName);
			AE_ASSERT_MESG(enemy->sprite.texture[SLAIN], "Failed to create texture1!!");


			enemy->sprite.spriteSrc[INACTIVE] = SpriteSourceCreate(1, 1, enemy->sprite.texture[INACTIVE]);
			enemy->sprite.spriteSrc[MOVING] = SpriteSourceCreate(3, 2, enemy->sprite.texture[MOVING]);
			enemy->sprite.spriteSrc[HOSTILE] = SpriteSourceCreate(3, 3, enemy->sprite.texture[HOSTILE]);
			enemy->sprite.spriteSrc[SLAIN] = SpriteSourceCreate(4, 3, enemy->sprite.texture[SLAIN]);
			break;

		case FRANGED:
			sprintf_s(pathName, _countof(pathName), "Assets/enemy/Ranged/F/Idle.png");
			enemy->sprite.texture[INACTIVE] = AEGfxTextureLoad(pathName);
			AE_ASSERT_MESG(enemy->sprite.texture[INACTIVE], "Failed to create texture1!!");

			sprintf_s(pathName, _countof(pathName), "Assets/enemy/Ranged/F/Running.png");
			enemy->sprite.texture[MOVING] = AEGfxTextureLoad(pathName);
			AE_ASSERT_MESG(enemy->sprite.texture[MOVING], "Failed to create texture1!!");

			sprintf_s(pathName, _countof(pathName), "Assets/enemy/Ranged/F/Attacking.png");
			enemy->sprite.texture[HOSTILE] = AEGfxTextureLoad(pathName);
			AE_ASSERT_MESG(enemy->sprite.texture[HOSTILE], "Failed to create texture1!!");

			sprintf_s(pathName, _countof(pathName), "Assets/enemy/Ranged/F/Dying.png");
			enemy->sprite.texture[SLAIN] = AEGfxTextureLoad(pathName);
			AE_ASSERT_MESG(enemy->sprite.texture[SLAIN], "Failed to create texture1!!");


			enemy->sprite.spriteSrc[INACTIVE] = SpriteSourceCreate(1, 1, enemy->sprite.texture[INACTIVE]);
			enemy->sprite.spriteSrc[MOVING] = SpriteSourceCreate(3, 2, enemy->sprite.texture[MOVING]);
			enemy->sprite.spriteSrc[HOSTILE] = SpriteSourceCreate(3, 3, enemy->sprite.texture[HOSTILE]);
			enemy->sprite.spriteSrc[SLAIN] = SpriteSourceCreate(4, 3, enemy->sprite.texture[SLAIN]);
			break;

		case LRANGED:
			sprintf_s(pathName, _countof(pathName), "Assets/enemy/Ranged/L/Idle.png");
			enemy->sprite.texture[INACTIVE] = AEGfxTextureLoad(pathName);
			AE_ASSERT_MESG(enemy->sprite.texture[INACTIVE], "Failed to create texture1!!");

			sprintf_s(pathName, _countof(pathName), "Assets/enemy/Ranged/L/Running.png");
			enemy->sprite.texture[MOVING] = AEGfxTextureLoad(pathName);
			AE_ASSERT_MESG(enemy->sprite.texture[MOVING], "Failed to create texture1!!");

			sprintf_s(pathName, _countof(pathName), "Assets/enemy/Ranged/L/Attacking.png");
			enemy->sprite.texture[HOSTILE] = AEGfxTextureLoad(pathName);
			AE_ASSERT_MESG(enemy->sprite.texture[HOSTILE], "Failed to create texture1!!");

			sprintf_s(pathName, _countof(pathName), "Assets/enemy/Ranged/L/Dying.png");
			enemy->sprite.texture[SLAIN] = AEGfxTextureLoad(pathName);
			AE_ASSERT_MESG(enemy->sprite.texture[SLAIN], "Failed to create texture1!!");


			enemy->sprite.spriteSrc[INACTIVE] = SpriteSourceCreate(1, 1, enemy->sprite.texture[INACTIVE]);
			enemy->sprite.spriteSrc[MOVING] = SpriteSourceCreate(3, 2, enemy->sprite.texture[MOVING]);
			enemy->sprite.spriteSrc[HOSTILE] = SpriteSourceCreate(3, 3, enemy->sprite.texture[HOSTILE]);
			enemy->sprite.spriteSrc[SLAIN] = SpriteSourceCreate(4, 3, enemy->sprite.texture[SLAIN]);
			break;

		default:
			sprintf_s(pathName, _countof(pathName), "Assets/enemy/Ranged/%sIdle.png", texturepath);
			enemy->sprite.texture[INACTIVE] = AEGfxTextureLoad(pathName);
			AE_ASSERT_MESG(enemy->sprite.texture[INACTIVE], "Failed to create texture1!!");

			sprintf_s(pathName, _countof(pathName), "Assets/enemy/Ranged/%sRunning.png", texturepath);
			enemy->sprite.texture[MOVING] = AEGfxTextureLoad(pathName);
			AE_ASSERT_MESG(enemy->sprite.texture[MOVING], "Failed to create texture1!!");

			sprintf_s(pathName, _countof(pathName), "Assets/enemy/Ranged/%sAttack.png", texturepath);
			enemy->sprite.texture[HOSTILE] = AEGfxTextureLoad(pathName);
			AE_ASSERT_MESG(enemy->sprite.texture[HOSTILE], "Failed to create texture1!!");

			sprintf_s(pathName, _countof(pathName), "Assets/enemy/Ranged/%sDeath.png", texturepath);
			enemy->sprite.texture[SLAIN] = AEGfxTextureLoad(pathName);
			AE_ASSERT_MESG(enemy->sprite.texture[SLAIN], "Failed to create texture1!!");


			enemy->sprite.spriteSrc[INACTIVE] = SpriteSourceCreate(1, 1, enemy->sprite.texture[INACTIVE]);
			enemy->sprite.spriteSrc[MOVING] = SpriteSourceCreate(3, 2, enemy->sprite.texture[MOVING]);
			enemy->sprite.spriteSrc[HOSTILE] = SpriteSourceCreate(3, 3, enemy->sprite.texture[HOSTILE]);
			enemy->sprite.spriteSrc[SLAIN] = SpriteSourceCreate(4, 3, enemy->sprite.texture[SLAIN]);
			break;
		}

	}
}

void EnemyInit(Enemy* enemy, const char* name)
{
	char pathName[FILENAME_MAX] = "";
	if (!enemy->enemyObject)
	{
		enemy->enemyObject = GameObjectFactoryBuild(name);
	}

	Stream stream;
	sprintf_s(pathName, _countof(pathName), "Data/objectData/%sCollider.txt", name);
	stream = StreamOpen(pathName);

	if (stream)
	{
		enemy->detectionCol.angleOfSight = StreamReadFloat(stream);
		enemy->detectionCol.attackRange = StreamReadFloat(stream);
		enemy->detectionCol.chaseRange = StreamReadFloat(stream);
		enemy->detectionCol.detectionRange = StreamReadFloat(stream);
		enemy->detectionCol.contactRange = StreamReadFloat(stream);
		enemy->detectionCol.canChase = true;
		enemy->detectionCol.canMove[left] = true;
		enemy->detectionCol.canMove[right] = true;



		StreamClose(&stream);
		TraceMessage("Closed %s file.", pathName);
	}
	GameObjectSetType(enemy->enemyObject, enemy->type);
	GameObjectSetCollidable(enemy->enemyObject, true);
	GameObjectSetAlive(enemy->enemyObject, TRUE);
	
	//TextManagerSetParent(&enemy->text, enemy->enemyObject);

	TextManagerInit(&enemy->text, "Text");

	enemy->timer.searchTimer = 5.0f;
	enemy->timer.deathTimer = 1.0f;
	enemy->timer.enemyWaitTimer = 1.0f;
	enemy->timer.specialActionTimer = 0.0f;

	if(EnemyIsRanged)
		enemy->timer.enemyAttackTimer = 2.0f;
	else
		enemy->timer.enemyAttackTimer = 1.25f;
	enemy->behaviour = Chillin;
	enemy->alertStatus = AreaSecure;
	enemy->state = SADGE;


	enemy->healthSprite.healthTrans[0] = TransformCreate();
	enemy->healthSprite.healthObject[0] = GameObjectCreate();
	enemy->healthSprite.healthSpr[0] = SpriteCreate();
	GameObjectSetCollidable(enemy->healthSprite.healthObject[0], false);
	GameObjectAddSprite(enemy->healthSprite.healthObject[0], enemy->healthSprite.healthSpr[0]);
	GameObjectAddTransform(enemy->healthSprite.healthObject[0], enemy->healthSprite.healthTrans[0]);
	SpriteSetSpriteSource(enemy->healthSprite.healthSpr[0], enemy->healthSprite.healthSpriteSrc[0]);
	SpriteSetMesh(enemy->healthSprite.healthSpr[0], enemy->healthSprite.healthVertex);
	SpriteSetFrame(enemy->healthSprite.healthSpr[0], 0);

	enemy->healthSprite.healthObject[1] = GameObjectCreate();
	enemy->healthSprite.healthSpr[1] = SpriteCreate();
	enemy->healthSprite.healthTrans[1] = TransformCreate();
	GameObjectSetCollidable(enemy->healthSprite.healthObject[1], false);
	GameObjectAddSprite(enemy->healthSprite.healthObject[1], enemy->healthSprite.healthSpr[1]);
	GameObjectAddTransform(enemy->healthSprite.healthObject[1], enemy->healthSprite.healthTrans[1]);
	SpriteSetSpriteSource(enemy->healthSprite.healthSpr[1], enemy->healthSprite.healthSpriteSrc[1]);
	SpriteSetMesh(enemy->healthSprite.healthSpr[1], enemy->healthSprite.healthVertex);
	SpriteSetFrame(enemy->healthSprite.healthSpr[1], 0);
}


void EnemyHealthShutdown(Enemy* enemy)
{
	//TransformFree(&enemy->healthSprite.healthTrans[0]);
	//SpriteFree(&enemy->healthSprite.healthSpr[0]);
	GameObjectFree(&enemy->healthSprite.healthObject[0]);
		
		
	//TransformFree(&enemy->healthSprite.healthTrans[1]);
	//SpriteFree(&enemy->healthSprite.healthSpr[1]);
	GameObjectFree(&enemy->healthSprite.healthObject[1]);
}

void EnemyHealthUnload(Enemy* enemy)
{
	for (int i = 0; i < 2; i++)
	{
		SpriteSourceFree(&enemy->healthSprite.healthSpriteSrc[i]);
		AEGfxTextureUnload(enemy->healthSprite.healthTexture[i]);
	}

	AEGfxMeshFree(enemy->healthSprite.healthVertex);
}

void EnemyCheckIfAlive(Enemy* enemy)
{
	if (enemy->enemyObject)
	{
		if (!GameObjectGetAlive(enemy->enemyObject))
		{
			GameObjectFree(&enemy->enemyObject);
			if(enemy->text.object)
					GameObjectFree(&enemy->text.object);
		}
	}
}	

bool EnemyIsGoomba(int type)
{
	if (type >= EGOOMBA && type <= LGOOMBA || type == GOOMBA)
	{
		return true;
	}
	else
	{
		return false;
	}
}

bool EnemyIsGrunt(int type)
{
	if (type >= EGRUNT && type <= LGRUNT || type == GRUNT)
	{
		return true;
	}
	else
	{
		return false;
	}
}


bool EnemyIsBrute(int type)
{
	if (type >= EBRUTE && type <= LBRUTE || type == BRUTE)
	{
		return true;
	}
	else
	{
		return false;
	}
}


bool EnemyIsRanged(int type)
{
	if (type >= ERANGED && type <= LRANGED || type == RANGED)
	{
		return true;
	}
	else
	{
		return false;
	}
}

bool EnemyIsLightningType(int type)
{
	if (type == LBRUTE || type == LGOOMBA || type == LGRUNT || type == LRANGED)
	{
		return true;
	}
	else
		return false;
}

bool EnemyIsFireType(int type)
{
	if (type == FBRUTE || type == FGOOMBA || type == FGRUNT || type ==FRANGED)
	{
		return true;
	}
	else
		return false;
}

bool EnemyIsEarthType(int type)
{
	if (type == EBRUTE || type == EGOOMBA || type == EGRUNT ||type == ERANGED)
	{
		return true;
	}
	else
		return false;
}

bool EnemyIsDefaultType(int type)
{
	if (type == BRUTE || type == GOOMBA || type == GRUNT || type == RANGED)
	{
		return true;
	}
	else
		return false;
}

int EnemyGetElementTypeForMapManager(int type)
{
	if (EnemyIsEarthType(type))
	{
		return 3;
	}
	else if (EnemyIsFireType(type))
	{
		return 1;
	}
	else if(EnemyIsLightningType(type))
	{
		return 2;
	}
	else
	{
		return 0;
	}
}

void EnemyDrawHealth(Enemy* enemy, CameraPtr cam) {

	if (enemy && cam && !LevelOverseerHideUI())
	{
		Vector2D pos = *TransformGetTranslation(GameObjectGetTransform(enemy->enemyObject));
		TransformSetTranslation(enemy->healthSprite.healthTrans[0], &pos);
		TransformSetTranslation(enemy->healthSprite.healthTrans[1], &pos);

		int maxlives = (GameObjectGetMaxLives(enemy->enemyObject));
		int lives = (GameObjectGetLives(enemy->enemyObject));
		if (lives > 0)
		{
			Vector2D scale;
			scale.x = ((float)lives / (float)maxlives) * 100;

			scale.y = 40;
			TransformSetScale(enemy->healthSprite.healthTrans[0], &scale);
			TransformSetScale(enemy->healthSprite.healthTrans[1], &scale);
			int height = 30;

			if (EnemyIsGoomba(enemy->type)) {

				height = 40;
			}

			if (EnemyIsGrunt(enemy->type)) {

				height = 70;
			}

			if (EnemyIsBrute(enemy->type)) {

				height = 90;
			}

			if (EnemyIsRanged(enemy->type)) {

				height = 40;
			}

			float percent = (float)GameObjectGetLives(enemy->enemyObject) / (float)GameObjectGetMaxLives(enemy->enemyObject);

			Vector2D pos2;
			Vector2DSet(&pos2, TransformGetTranslation(GameObjectGetTransform(enemy->enemyObject))->x - 50,
				TransformGetTranslation(GameObjectGetTransform(enemy->enemyObject))->y + height);

			TransformSetTranslation(GameObjectGetTransform(enemy->healthSprite.healthObject[0]), &pos2);
			TransformSetTranslation(GameObjectGetTransform(enemy->healthSprite.healthObject[1]), &pos2);
			if (percent >= 0.5) {

				GameObjectDraw(enemy->healthSprite.healthObject[0], cam);
			}
			else GameObjectDraw(enemy->healthSprite.healthObject[1], cam);

		}
		//GameObjectDraw(enemy->healthSprite.healthObject, cam);
	}
}

//------------------------------------------------------------------------------
// Private Functions:
//------------------------------------------------------------------------------

