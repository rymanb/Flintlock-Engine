//------------------------------------------------------------------------------
//
// Filename: BossBehaviour.c
// Authors : Cyrus Bozorgzad
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include <math.h>
#include "BossBehaviour.h"
#include "player.h"
#include "Boss.h"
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
#include "LevelOverseer.h"
#include "Collision.h"
#include "GameStateManager.h"
#include "GameStateDeath.h"
#include "Animation.h"
#include "Map.h"
#include "ParticleEmitter.h"
#include "TileSet.h"
#include "Random.h"
#include "MapManager.h"
#include "BossFireSpell.h"
#include "BossLightningSpell.h"
#include "BossEarthSpell.h"
#include "BossVoidSpell.h"
#include "Health.h"
#include "Mana.h"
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
BossOrientation orientation;
AttackingStance bossStance;
float castTimer = 0;
float landTimer = 0;
float WaveRate = 0;

//------------------------------------------------------------------------------
// Private Function Declarations:
//------------------------------------------------------------------------------
void SetBossAnimation(Boss* Gabriel, BossState newState);

bool checkBossMovememt(Boss* Gabriel, Player* player, float x_dir, float y_dir);

void BossMovementResolve(Boss* Gabriel, Player* player, float x_dir, float y_dir);

void checkBossAction(Boss* Gabriel, int* action);

void BossHealthCheck(Boss* Gabriel);

void selectNextSpell(Player* player, int* nextSpell);

void BossSpeechUpdate(Boss* Gabriel,Player* player, float dt);

//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------

void BossSetAngle(Boss* Gabriel, Player* player)
{
	if (Gabriel && player)
	{
		Vector2D playerPos = *TransformGetTranslation(GameObjectGetTransform(player->playerObject));
		Vector2D BossPos = *TransformGetTranslation(GameObjectGetTransform(Gabriel->Object));

		Vector2D dir;
		Vector2DSub(&dir, &playerPos, &BossPos);

		Gabriel->visionCollider.lastKnowPos = playerPos;

		Gabriel->movement.distance = Vector2DDistance(&playerPos, &BossPos);

		Gabriel->movement.angle = Vector2DToAngleDeg(&dir);

		if (BossPos.x < playerPos.x)
		{
			Gabriel->dir = right;
		}
		else
		{
			Gabriel->dir = left;
		}
	}

}
void BossSetAction(Boss* Gabriel)
{
	if (Gabriel->Object)
	{
		Gabriel->movement.moveDir = *PhysicsGetVelocity(GameObjectGetPhysics(Gabriel->Object));

		Vector2DMakeFromDegScalar(&Gabriel->movement.moveDir, Gabriel->movement.speed, Gabriel->movement.angle);

		Gabriel->movement.actionTimer = RandomRangeFloat(0, 7);
		//int action = RandomRange(0, 100);
		if (Gabriel->state == RESTING)
		{
			Gabriel->movement.nextAction = 1;
		}
		else
		{
			Gabriel->movement.nextAction = RandomRange(0, 1);
			checkBossAction(Gabriel, &Gabriel->movement.nextAction);
		}
		
		
		


		switch (Gabriel->movement.nextAction)
		{
		case SPELLCASTING:	
			//Gabriel->state = SPELLCASTING;
			Gabriel->movement.nextSpell = RandomRange(0, 3);
			Gabriel->movement.SpellTimer = RandomRangeFloat(5, 10);
			castTimer = 1.0f;
			Gabriel->movement.lastAction = SPELLCASTING;
			Gabriel->movement.SpellCounter++;
			SetBossAnimation(Gabriel, SPELLCASTING);
			break;
		case HOVERING:
			//Gabriel->state = HOVERING;
			Gabriel->movement.dir = RandomRange(0, 3);
			Gabriel->movement.actionOnWallCollision = RandomRange(0, 2);
			Gabriel->movement.spellOnWallCollision = RandomRange(0, 3);
			Gabriel->movement.lastAction = HOVERING;
			Gabriel->movement.HoverCounter++;
			SetBossAnimation(Gabriel, HOVERING);
			break;
		case IDLING:
			//Gabriel->state = IDLING;
			//Gabriel->movement.dir = RandomRange(0, 2);
			Gabriel->movement.lastAction = IDLING;
			Gabriel->movement.idleCounter++;
			SetBossAnimation(Gabriel, IDLING);
			break;
		}

		//PhysicsSetVelocity(GameObjectGetPhysics(Gabriel->Object), &Gabriel->movement.moveDir);

	}
}
void BossSetState(Boss* Gabriel, Player* player, float dt)
{
	if (Gabriel)
	{
		BossSpeechUpdate(Gabriel, player, dt);

		if (Gabriel->state == UNDRESSING)
		{
			SetBossAnimation(Gabriel, UNDRESSING);
			Gabriel->movement.UndressTimer -= dt;
		}
		if (Gabriel->state != SPELLCASTING)
		{
			BossSetSpriteDirection(Gabriel);
			bossStance = Relaxed;
		}

		if (player->currState == DYING)
		{
			SetBossAnimation(Gabriel, DRESSING);
			if (!Gabriel->movement.winSpeech)
			{
				Gabriel->movement.speechTimer = 5.0f;
				Gabriel->movement.winSpeech = true;
			}
			
			BossBehaviourResolve(Gabriel, 0, 0);
		}
		BossHealthCheck(Gabriel);


		if ((Gabriel->state != FALLING && Gabriel->state != RESTING && Gabriel->state != DRESSING) && !Gabriel->movement.speechTimer)
		{
			if (Gabriel->movement.actionTimer > 0 || Gabriel->movement.SpellTimer > 0)
			{
				if ((int)Gabriel->movement.SpellTimer % 2 == 0)
				{
					Gabriel->castState = CHARGING;
				}

				if (castTimer > 0)
				{
					bossStance = WindUp;

					castTimer -= dt;
				}
				if (castTimer < 0)
				{
					bossStance = Charged;

					castTimer = 0;
				}

				if (WaveRate > 0)
				{
					WaveRate -= dt;
				}

				if (WaveRate < 0)
				{
					WaveRate = 0;
				}

				if (Gabriel->state == SPELLCASTING)
				{

					switch (Gabriel->movement.nextSpell)
					{
					case FIREVOLLEYS:
						if (Gabriel->castState != CASTING)
						{
							if (WaveRate == 0)
							{
								Gabriel->castState = CASTING;
								int castNumber = RandomRange(1, 7);
								HomingFireballSpawn(Gabriel, castNumber);
								WaveRate = 2.0f;
							}
						}
						break;
					case LIGHTNINGTRAPS:
						if (Gabriel->castState != CASTING)
						{
							if (WaveRate == 0)
							{
								Gabriel->castState = CASTING;
								int castNumber = RandomRange(1, 10);
								LightningTrapSpawn(castNumber);
								WaveRate = 2.0f;
							}
						}
						break;
					case ROCKSPIKES:
						if (Gabriel->castState != CASTING)
						{
							if (WaveRate == 0)
							{
								Gabriel->castState = CASTING;
								//int castNumber = RandomRange(1, 10);
								EarthSpikeSpawn();
								WaveRate = 0;
							}
						}
						break;
					case VOIDBLAST:
						if (Gabriel->castState != CASTING)
						{
							if (WaveRate == 0)
							{
								Gabriel->castState = CASTING;
								//int castNumber = RandomRange(1, 10);
								VoidBlastSpawn();
								WaveRate = 10.0f;
							}
						}
						break;
					}

					BossSetAngle(Gabriel, player);
					BossBehaviourResolve(Gabriel, 0, 0);
					SetBossAnimation(Gabriel, SPELLCASTING);
				}
				if (Gabriel->state == HOVERING)
				{
					bossStance = Relaxed;
					switch (Gabriel->movement.dir)
					{
					case HOVER_AWAY:
						BossMovementResolve(Gabriel, player, -Gabriel->movement.moveDir.x, -Gabriel->movement.moveDir.y);
						break;
					case HOVER_LEFT:
						BossMovementResolve(Gabriel, player, -Gabriel->movement.moveDir.y, Gabriel->movement.moveDir.x);
						break;
					case HOVER_RIGHT:
						BossMovementResolve(Gabriel, player, Gabriel->movement.moveDir.y, -Gabriel->movement.moveDir.x);
					case HOVER_TOWARDS:
						BossMovementResolve(Gabriel, player, Gabriel->movement.moveDir.x, Gabriel->movement.moveDir.y);
						break;
					}
					BossSetAngle(Gabriel, player);
					SetBossAnimation(Gabriel, HOVERING);
				}
				if (Gabriel->state == IDLING)
				{
					BossBehaviourResolve(Gabriel, 0, 0);
					BossSetAngle(Gabriel, player);
					SetBossAnimation(Gabriel, IDLING);
					Gabriel->movement.actionTimer -= 3 * dt;
				}

				Gabriel->movement.actionTimer -= dt;
				Gabriel->movement.SpellTimer -= dt;
			}
			if (Gabriel->movement.actionTimer <= 0 && Gabriel->movement.SpellTimer <= 0)
			{
				Gabriel->movement.actionTimer = 0;
				Gabriel->movement.SpellTimer = 0;
				Gabriel->movement.UndressTimer = 0;

				BossSetAngle(Gabriel, player);
				BossSetAction(Gabriel);
				selectNextSpell(player, &Gabriel->movement.nextSpell);
			}
		}
	}
}

void BossSetSpriteDirection(Boss* Gabriel)
{
	if (Gabriel)
	{
		Vector2D scale = *TransformGetScale(GameObjectGetTransform(Gabriel->Object));


		if (Gabriel->movement.angle >= -180 && Gabriel->movement.angle < -150)
		{
			orientation = SIDE;
			scale.x = fabsf(scale.x);

		}
		if (Gabriel->movement.angle >= -150 && Gabriel->movement.angle < -110)
		{
			orientation = _3_4;
			scale.x = fabsf(scale.x);
		}

		if (Gabriel->movement.angle >= -110 && Gabriel->movement.angle < -80)
		{
			orientation = FRONT;
		}

		if (Gabriel->movement.angle >= -80 && Gabriel->movement.angle < -30)
		{
			orientation = _3_4;
			if(scale.x > 0)
				scale.x = -scale.x;
		}
		
		if (Gabriel->movement.angle >= -30 && Gabriel->movement.angle < 0)
		{
			orientation = SIDE;
			if (scale.x > 0)
				scale.x = -scale.x;
		}

		TransformSetScale(GameObjectGetTransform(Gabriel->Object), &scale);
	}
}

//NOT DONE YET
void BossBehaviourResolve(Boss* Gabriel, float x_dir, float y_dir)
{
	if (Gabriel)
	{
		Vector2D velocity = *PhysicsGetVelocity(GameObjectGetPhysics(Gabriel->Object));

		Vector2DSet(&velocity, x_dir, y_dir);

		PhysicsSetVelocity(GameObjectGetPhysics(Gabriel->Object), &velocity);
	}
}

//------------------------------------------------------------------------------
// Private Functions:
//------------------------------------------------------------------------------

void SetBossAnimation(Boss* Gabriel, BossState newState)
{
	Vertical bossVertical = GetBossVerticalPosition();

	if (Gabriel->state != newState ||
		Gabriel->orientation != orientation ||
		Gabriel->stance != bossStance ||
		Gabriel->verticalPos != bossVertical)
	{
		Gabriel->state = newState;
		Gabriel->orientation = orientation;
		Gabriel->stance = bossStance;
		Gabriel->verticalPos = bossVertical;

		SpritePtr sprite = GameObjectGetSprite(Gabriel->Object);
		AnimationPtr animation = GameObjectGetAnimation(Gabriel->Object);

		switch (newState)
		{
		case HOVERING:
			if (Gabriel->orientation == _3_4)
			{
				SpriteSetMesh(sprite, Gabriel->sprite.mesh[_3x2]);
				SpriteSetSpriteSource(sprite, Gabriel->sprite.SpriteSrc[_3_4][Move]);
				AnimationPlay(animation, 6, 0.05f, true);
			}
			if (Gabriel->orientation == FRONT )
			{
				SpriteSetMesh(sprite, Gabriel->sprite.mesh[_3x2]);
				SpriteSetSpriteSource(sprite, Gabriel->sprite.SpriteSrc[FRONT][Move]);
				AnimationPlay(animation, 5, 0.05f, true);
			}
			if (Gabriel->orientation == SIDE )
			{
				SpriteSetMesh(sprite, Gabriel->sprite.mesh[_3x2]);
				SpriteSetSpriteSource(sprite, Gabriel->sprite.SpriteSrc[SIDE][Move]);
				AnimationPlay(animation, 5, 0.05f, true);
			}
			break;
		case IDLING:
			if (Gabriel->orientation == _3_4)
			{
				SpriteSetMesh(sprite, Gabriel->sprite.mesh[_1x1]);
				SpriteSetSpriteSource(sprite, Gabriel->sprite.SpriteSrc[_3_4][Stop]);
				AnimationPlay(animation, 1, 0.0f, false);
			}
			if (Gabriel->orientation == FRONT)
			{
				SpriteSetMesh(sprite, Gabriel->sprite.mesh[_1x1]);
				SpriteSetSpriteSource(sprite, Gabriel->sprite.SpriteSrc[FRONT][Stop]);
				AnimationPlay(animation, 1, 0.0f, false);
			}
			if (Gabriel->orientation == SIDE)
			{
				SpriteSetMesh(sprite, Gabriel->sprite.mesh[_1x1]);
				SpriteSetSpriteSource(sprite, Gabriel->sprite.SpriteSrc[SIDE][Stop]);
				AnimationPlay(animation, 1, 0.0f, false);
			}
			break;
		case SPELLCASTING:
			if (Gabriel->stance == WindUp)
			{
				SpriteSetMesh(sprite, Gabriel->sprite.mesh[_3x2]);
				SpriteSetSpriteSource(sprite, Gabriel->sprite.SpriteSrc[FRONT][SpellWindUp]);
				AnimationPlay(animation, 6, castTimer/6, false);
			}
			if (Gabriel->stance == Charged)
			{
				SpriteSetMesh(sprite, Gabriel->sprite.mesh[_2x2]);
				SpriteSetSpriteSource(sprite, Gabriel->sprite.SpriteSrc[FRONT][SpellCharged]);
				AnimationPlay(animation, 3, 0.05f, true);
			}
			break;
		case FALLING:
			if (Gabriel->verticalPos == FALL)
			{
				if (Gabriel->orientation == _3_4)
				{
					SpriteSetMesh(sprite, Gabriel->sprite.mesh[_3x2]);
					SpriteSetSpriteSource(sprite, Gabriel->sprite.SpriteSrc[_3_4][Move]);
					AnimationPlay(animation, 6, 0.05f, true);
				}
				if (Gabriel->orientation == FRONT)
				{
					SpriteSetMesh(sprite, Gabriel->sprite.mesh[_3x2]);
					SpriteSetSpriteSource(sprite, Gabriel->sprite.SpriteSrc[FRONT][Move]);
					AnimationPlay(animation, 5, 0.05f, true);
				}
				if (Gabriel->orientation == SIDE)
				{
					SpriteSetMesh(sprite, Gabriel->sprite.mesh[_3x2]);
					SpriteSetSpriteSource(sprite, Gabriel->sprite.SpriteSrc[SIDE][Move]);
					AnimationPlay(animation, 5, 0.05f, true);
				}
			}
			if (Gabriel->verticalPos == LAND)
			{
				SpriteSetMesh(sprite, Gabriel->sprite.mesh[_2x2]);
				SpriteSetSpriteSource(sprite, Gabriel->sprite.SpriteSrc[FRONT][Drop]);
				AnimationPlay(animation, 3, 0.05f, false);
			}
			break;
		case RESTING:
			SpriteSetMesh(sprite, Gabriel->sprite.mesh[_2x2]);
			SpriteSetSpriteSource(sprite, Gabriel->sprite.SpriteSrc[FRONT][Vulnerable]);
			AnimationPlay(animation, 4, 0.3f, true);
			break;
		case PERISHING:
			break;
		case UNDRESSING:
			SpriteSetMesh(sprite, Gabriel->sprite.mesh[_3x3]);
			SpriteSetSpriteSource(sprite, Gabriel->sprite.SpriteSrc[FRONT][RoyalUnressing]);
			AnimationPlay(animation, 8,Gabriel->movement.UndressTimer/8, false);
			break;
		case DRESSING:
			SpriteSetMesh(sprite, Gabriel->sprite.mesh[_3x3]);
			SpriteSetSpriteSource(sprite, Gabriel->sprite.SpriteSrc[FRONT][Dressing]);
			AnimationPlay(animation, 8,1.0f/8, false);
			break;
		default:
			break;
		}
	}	
}

bool checkBossMovememt(Boss* Gabriel, Player* player, float x_dir, float y_dir)
{
	if (Gabriel)
	{
		Vector2D scale = *TransformGetScale(GameObjectGetTransform(Gabriel->Object));
		Vector2D pScale = *TransformGetScale(GameObjectGetTransform(player->playerObject));


		Vector2D scaleDiff;
		Vector2DSub(&scaleDiff, &pScale, &scale);

		Vector2D move;
		Vector2DSet(&move, x_dir, y_dir);

		Vector2D translation = *TransformGetTranslation(GameObjectGetTransform(Gabriel->Object));
		
		Vector2D newTranslation;
		Vector2DAdd(&newTranslation, &translation, &move);

		Vector2DSet(&newTranslation, newTranslation.x, newTranslation.y - scaleDiff.y / 2);

		
		//PhysicsSetVelocity(GameObjectGetPhysics(Gabriel->Object), &move);

		float newDistance = Vector2DDistance(&newTranslation, &Gabriel->visionCollider.lastKnowPos);

		if (newDistance >= Gabriel->visionCollider.attackRange && newDistance <= Gabriel->visionCollider.detectionRange)
		{
			return true;
		}
		else
		{
			return false;
		}
		
	}
	return false;
}

void BossMovementResolve(Boss* Gabriel, Player* player, float x_dir, float y_dir)
{
	if (Gabriel)
	{
		Gabriel->movement.canMove = checkBossMovememt(Gabriel,player, x_dir, y_dir);
		if (Gabriel->movement.canMove)
		{
			BossBehaviourResolve(Gabriel, x_dir, y_dir);
		}
		else
		{
			switch (Gabriel->movement.actionOnWallCollision)
			{
			case SPELLCASTING:
				Gabriel->movement.nextSpell = Gabriel->movement.spellOnWallCollision;
				if (Gabriel->state != SPELLCASTING)
				{
					SetBossAnimation(Gabriel, SPELLCASTING);
				}
				break;
			case IDLING:
				if (Gabriel->movement.actionTimer > 0)
				{
					Gabriel->movement.actionTimer -= 7.0f;
				}
				if (Gabriel->state != IDLING)
				{
					SetBossAnimation(Gabriel, IDLING);
				}
				break;

			default:
				if (Gabriel->movement.actionTimer > 0)
				{
					Gabriel->movement.actionTimer -= 5;
				}
				if (Gabriel->state != IDLING)
				{
					SetBossAnimation(Gabriel, IDLING);
				}
				break;
			}
		}
	}
}

void checkBossAction(Boss* Gabriel, int *action)
{
	int nextAction = RandomRange(0, 2);
	switch (*action)
	{
	case SPELLCASTING:
		if (Gabriel->movement.lastAction == SPELLCASTING)
		{
			switch (nextAction)
			{
			case IDLING:
				*action = IDLING;
				break;
			case HOVERING:
				*action = HOVERING;
				break;
			default:
				*action = HOVERING;
				break;
			}
		}
		else if(Gabriel->movement.SpellCounter > 0)
		{
			if (nextAction != SPELLCASTING && nextAction != Gabriel->movement.lastAction)
			{
				*action = nextAction;
			}
			else
			{
				if (Gabriel->movement.lastAction != HOVERING)
				{
					*action = HOVERING;
				}
				else
				{
					*action = IDLING;
				}
				Gabriel->movement.SpellCounter = 0;
			}
		}
		break;
	case IDLING:
		if (Gabriel->movement.lastAction == IDLING)
		{
			switch (nextAction)
			{
			case SPELLCASTING:
				*action = SPELLCASTING;
				break;
			case HOVERING:
				*action = HOVERING;
				break;
			default:
				*action = SPELLCASTING;
				break;
			}
		}
		else if (Gabriel->movement.idleCounter > 0)
		{
			if (nextAction != IDLING && nextAction != Gabriel->movement.lastAction)
			{
				*action = nextAction;
			}
			else
			{
				if (Gabriel->movement.lastAction != SPELLCASTING)
				{
					*action = SPELLCASTING;
				}
				else
				{
					*action = HOVERING;
				}
				Gabriel->movement.idleCounter = 0;
			}
		}
		break;
	case HOVERING:
		if (Gabriel->movement.lastAction == HOVERING)
		{
			switch (nextAction)
			{
			case SPELLCASTING:
				*action = SPELLCASTING;
				break;
			case IDLING:
				*action = IDLING;
				break;
			default:
				*action = IDLING;
				break;
			}
		}
		else if (Gabriel->movement.HoverCounter > 0)
		{
			if (nextAction != HOVERING && nextAction != Gabriel->movement.lastAction)
			{
				*action = nextAction;
			}
			else
			{
				if (Gabriel->movement.lastAction != IDLING)
				{
					*action = IDLING;
				}
				else
				{
					*action = SPELLCASTING;
				}
				Gabriel->movement.HoverCounter = 0;
			}
		}
		break;
	default:
		break;
	}
}

void BossHealthCheck(Boss* Gabriel)
{
	if (Gabriel)
	{
		if (Gabriel->Object)
		{
			Mana shield = GameObjectGetMana(Gabriel->Object);
			Health health = GameObjectGetLives(Gabriel->Object);
			if (health > 0)
			{
				if (shield <= 0)
				{
					shield = 0;
					GameObjectUpdateMana(Gabriel->Object, 0);

					shield = 0;
					if (Gabriel->state != RESTING)
					{
						if (GetBossVerticalPosition() != LAND)
						{
							SetBossVerticalPosition(FALL);
							SetBossAnimation(Gabriel, FALLING);
							Gabriel->movement.vulnerableTimer = 3.0f;
							landTimer = 0.5f;
						}

						if (GetBossVerticalPosition() == LAND)
						{
							BossBehaviourResolve(Gabriel, 0, 0);
							SetBossAnimation(Gabriel, FALLING);
						}
					}

					if (landTimer >= 0)
					{
						landTimer -= GetDt();
					}
					if (landTimer < 0)
					{
						if (Gabriel->state != RESTING)
						{
							SetBossAnimation(Gabriel, RESTING);
						}
						landTimer = 0;
					}

					shield = 0;
				}

				if (Gabriel->movement.vulnerableTimer >= 0)
				{
					Gabriel->movement.vulnerableTimer -= GetDt();
				}

				if (Gabriel->movement.vulnerableTimer < 0)
				{
					if (Gabriel->state == RESTING)
					{
						increaseManaGeneral(Gabriel->Object);
					}
					//Gabriel->movement.vulnerableTimer = 0;
				}

				if (shield >= 500)
				{
					if (Gabriel->state == RESTING)
					{
						BossSetAction(Gabriel);
						Gabriel->movement.vulnerableTimer = 0;
						shield = 500;
					}

				}

			}

		}

	}
}

void selectNextSpell(Player* player, int* nextSpell)
{
	if (player)
	{
		CollisionRecordPtr collision = GameObjectGetCollisionRecord(player->playerObject);	
		TileType tile = GetCollidingTile(collision);
		
		int chance = RandomRange(0, 100);

		if (tile == FLOOR)
		{
			if (chance >= 0 && chance < 50)
			{
				*nextSpell = ROCKSPIKES;
			}
		}
	}
}

void BossSpeechUpdate(Boss* Gabriel, Player* player, float dt)
{
	if (Gabriel)
	{
		BossSetAngle(Gabriel, player);
		if (Gabriel->movement.encounterSpeech)
		{
			if (Gabriel->movement.UndressTimer < 0)
			{
				SetBossAnimation(Gabriel, IDLING);

				Gabriel->movement.UndressTimer = 0;
			}

			if (Gabriel->movement.speechTimer >= 0)
			{
				Gabriel->movement.speechTimer -= dt;
			}

			if (Gabriel->movement.speechTimer > 5.0f && Gabriel->movement.speechTimer <= 10.0f)
			{
				TextManagerUpdateText(&Gabriel->speech, "You dare come into MY castle \nand steal MY magic !!!");
			}
			if (Gabriel->movement.speechTimer >= 0.0f && Gabriel->movement.speechTimer <= 5.0f)
			{
				TextManagerUpdateText(&Gabriel->speech, "You will regret ever \nsetting foot in my domain.");
			}
			if (Gabriel->movement.speechTimer < 0.0f)
			{
				TextManagerUpdateText(&Gabriel->speech, " ");
				Gabriel->movement.encounterSpeech = false;
				Gabriel->movement.speechTimer = 0.0f;
			}
		}
		if (Gabriel->movement.winSpeech)
		{
			if (Gabriel->movement.speechTimer >= 0)
			{
				Gabriel->movement.speechTimer -= dt;
			}

			if (Gabriel->movement.speechTimer > 2.0f && Gabriel->movement.speechTimer <= 5.0f)
			{
				TextManagerUpdateText(&Gabriel->speech, "You never should have come here boy...");
			}
			if (Gabriel->movement.speechTimer < 0.0f)
			{
				TextManagerUpdateText(&Gabriel->speech, " ");
				Gabriel->movement.speechTimer = 0.0f;
			}
		}
		if (Gabriel->movement.looseSpeech)
		{
			if (Gabriel->movement.speechTimer >= 0)
			{
				Gabriel->movement.speechTimer -= dt;
			}

			if (Gabriel->movement.speechTimer > 2.0f && Gabriel->movement.speechTimer <= 5.0f)
			{
				TextManagerUpdateText(&Gabriel->speech, "I yield...");
			}
			if (Gabriel->movement.speechTimer < 0.0f)
			{
				TextManagerUpdateText(&Gabriel->speech, " ");
				Gabriel->movement.speechTimer = 0.0f;
			}
		}
	}
}