//------------------------------------------------------------------------------
//
// Filename: Boss.c
// Authors : Cyrus Bozorgzad
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "AEEngine.h"
#include "Boss.h"
#include "Stream.h"
#include "Trace.h"
#include "MapManager.h"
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
#include "GameStateCredits.h" 
#include "Sprite.h"
#include "TextManager.h"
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
#include "AudioManager.h"
#include "TileSet.h"
#include "Map.h"
#include "BossFireSpell.h"
#include "BossLightningSpell.h"
#include "BossEarthSpell.h"
#include "BossVoidSpell.h"
#include "TextManager.h"
#include "Camera.h"
#include "LightningManager.h"
#include "System.h"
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
BossState bossState;
//textManager Name;

static AEGfxVertexList* barVertexList;
static AEGfxTexture* barTexture;
static SpriteSourcePtr barSpriteSrc;
static SpritePtr barSpriteP;
static TransformPtr barTransform;
static GameObjectPtr barHeartGameObj;


Vertical verticalPosition;

float CongratulationTimer = 0;

//------------------------------------------------------------------------------
// Private Function Declarations:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------


void BossLoad(Boss* Gabriel, MapPtr map)
{
	if (Gabriel && map)
	{
		int enemyNum = MapGetEnemyNum(map);
		if (!enemyNum)
		{
			return;
		}


		Vector2D dimensions = MapGetDimensionsTiles(map);
		int count = 0;
		for (int y = 0; y < dimensions.y; ++y)
		{
			for (int x = 0; x < dimensions.x; ++x)
			{
				if (count < enemyNum)
				{
					int enemyType = MapGetEntityTypeAtXY(map, x, y);

					if (enemyType == BOSS)
					{
						Gabriel->type = enemyType;
						Gabriel->sprite.mesh[_3x2] = MeshCreateQuad(0.5f, 0.5f, 1.0f / 3, 1.0f / 2, "Mesh3x2");
						Gabriel->sprite.mesh[_2x2] = MeshCreateQuad(0.5f, 0.5f, 1.0f / 2, 1.0f / 2, "Mesh2x2");
						Gabriel->sprite.mesh[_3x3] = MeshCreateQuad(0.5f, 0.5f, 1.0f / 3, 1.0f / 3, "Mesh3x3");
						Gabriel->sprite.mesh[_1x1] = MeshCreateQuad(0.5f, 0.5f, 1.0f, 1.0f, "Mesh1x1");

						Gabriel->sprite.Texture[FRONT][Stop] = AEGfxTextureLoad("Assets/enemy/Boss/Front/BossIdle.png");
						AE_ASSERT_MESG(Gabriel->sprite.Texture[FRONT][Stop], "Failed to create texture1!!");

						Gabriel->sprite.Texture[SIDE][Stop] = AEGfxTextureLoad("Assets/enemy/Boss/Side/BossIdle.png");
						AE_ASSERT_MESG(Gabriel->sprite.Texture[SIDE][Stop], "Failed to create texture1!!");

						Gabriel->sprite.Texture[_3_4][Stop] = AEGfxTextureLoad("Assets/enemy/Boss/3.4/BossIdle.png");
						AE_ASSERT_MESG(Gabriel->sprite.Texture[_3_4][Stop], "Failed to create texture1!!");


						Gabriel->sprite.Texture[FRONT][Move] = AEGfxTextureLoad("Assets/enemy/Boss/Front/BossMoving.png");
						AE_ASSERT_MESG(Gabriel->sprite.Texture[FRONT][Move], "Failed to create texture1!!");

						Gabriel->sprite.Texture[SIDE][Move] = AEGfxTextureLoad("Assets/enemy/Boss/Side/BossMoving.png");
						AE_ASSERT_MESG(Gabriel->sprite.Texture[SIDE][Move], "Failed to create texture1!!");

						Gabriel->sprite.Texture[_3_4][Move] = AEGfxTextureLoad("Assets/enemy/Boss/3.4/BossMoving.png");
						AE_ASSERT_MESG(Gabriel->sprite.Texture[_3_4][Move], "Failed to create texture1!!");

						Gabriel->sprite.Texture[FRONT][SpellWindUp] = AEGfxTextureLoad("Assets/enemy/Boss/BossAttackWindup.png");
						AE_ASSERT_MESG(Gabriel->sprite.Texture[FRONT][SpellWindUp], "Failed to create texture1!!");

						Gabriel->sprite.Texture[FRONT][SpellCharged] = AEGfxTextureLoad("Assets/enemy/Boss/BossAttackCharged.png");
						AE_ASSERT_MESG(Gabriel->sprite.Texture[FRONT][SpellCharged], "Failed to create texture1!!");

						Gabriel->sprite.Texture[FRONT][RoyalUnressing] = AEGfxTextureLoad("Assets/enemy/Boss/BossCoatDrop.png");
						AE_ASSERT_MESG(Gabriel->sprite.Texture[FRONT][RoyalUnressing], "Failed to create texture1!!");

						Gabriel->sprite.Texture[FRONT][RoyalUnressing] = AEGfxTextureLoad("Assets/enemy/Boss/BossCoatDrop.png");
						AE_ASSERT_MESG(Gabriel->sprite.Texture[FRONT][RoyalUnressing], "Failed to create texture1!!");
						
						Gabriel->sprite.Texture[FRONT][Dressing] = AEGfxTextureLoad("Assets/enemy/Boss/BossDressUp.png");
						AE_ASSERT_MESG(Gabriel->sprite.Texture[FRONT][Dressing], "Failed to create texture1!!");


						Gabriel->sprite.Texture[FRONT][Drop] = AEGfxTextureLoad("Assets/enemy/Boss/BossDrop.png");
						AE_ASSERT_MESG(Gabriel->sprite.Texture[FRONT][Drop], "Failed to create texture1!!");

						Gabriel->sprite.Texture[FRONT][Vulnerable] = AEGfxTextureLoad("Assets/enemy/Boss/BossVulnerable.png");
						AE_ASSERT_MESG(Gabriel->sprite.Texture[FRONT][Vulnerable], "Failed to create texture1!!");


						Gabriel->sprite.SpriteSrc[FRONT][Move] = SpriteSourceCreate(3, 2, Gabriel->sprite.Texture[FRONT][Move]);
						Gabriel->sprite.SpriteSrc[SIDE][Move] = SpriteSourceCreate(3, 2, Gabriel->sprite.Texture[SIDE][Move]);
						Gabriel->sprite.SpriteSrc[_3_4][Move] = SpriteSourceCreate(3, 2, Gabriel->sprite.Texture[_3_4][Move]);


						Gabriel->sprite.SpriteSrc[FRONT][Stop] = SpriteSourceCreate(1, 1, Gabriel->sprite.Texture[FRONT][Stop]);
						Gabriel->sprite.SpriteSrc[SIDE][Stop] = SpriteSourceCreate(1, 1, Gabriel->sprite.Texture[SIDE][Stop]);
						Gabriel->sprite.SpriteSrc[_3_4][Stop] = SpriteSourceCreate(1, 1, Gabriel->sprite.Texture[_3_4][Stop]);


						Gabriel->sprite.SpriteSrc[FRONT][SpellWindUp] = SpriteSourceCreate(3, 2, Gabriel->sprite.Texture[FRONT][SpellWindUp]);
						Gabriel->sprite.SpriteSrc[FRONT][SpellCharged] = SpriteSourceCreate(2, 2, Gabriel->sprite.Texture[FRONT][SpellCharged]);
						//Gabriel->sprite.SpriteSrc[FRONT][RoyalUnressing] = SpriteSourceCreate(3, 3, Gabriel->sprite.Texture[FRONT][RoyalUnressing]);
						Gabriel->sprite.SpriteSrc[FRONT][RoyalUnressing] = SpriteSourceCreate(3, 3, Gabriel->sprite.Texture[FRONT][RoyalUnressing]);
						Gabriel->sprite.SpriteSrc[FRONT][Dressing] = SpriteSourceCreate(3, 3, Gabriel->sprite.Texture[FRONT][Dressing]);
						Gabriel->sprite.SpriteSrc[FRONT][Drop] = SpriteSourceCreate(2, 2, Gabriel->sprite.Texture[FRONT][Drop]);
						Gabriel->sprite.SpriteSrc[FRONT][Vulnerable] = SpriteSourceCreate(2, 2, Gabriel->sprite.Texture[FRONT][Vulnerable]);

						Gabriel->spawnLoc = MapTranslateArrayToWorld(map, x, y);
						BulletmanagerLoad(&Gabriel->SoulFire, BT_HELLFIRE);
						LightningTrapLoad();
						EarthSpikeLoad();
						VoidBlastLoad();

						count++;
					}
					if (count >= enemyNum)
					{
						break;
					}
				}
			}
			if (count >= enemyNum)
			{
				break;
			}
		}


		Gabriel->health.healthMesh = MeshCreateQuadCorner(-1.0f, -1.0f, 1.0f, 1.0f, "1x1Mesh");
		Gabriel->health.healthTexture = AEGfxTextureLoad("./Assets/enemy/Enemy_Health.png");
		Gabriel->health.healthSrc = SpriteSourceCreate(1, 1, Gabriel->health.healthTexture);
		Gabriel->health.healthObj = GameObjectCreate();
		Gabriel->health.healthSprite = SpriteCreate();
		Gabriel->health.healthTrans = TransformCreate();

		GameObjectSetCollidable(Gabriel->health.healthObj, false);
		GameObjectAddSprite(Gabriel->health.healthObj, Gabriel->health.healthSprite);
		GameObjectAddTransform(Gabriel->health.healthObj, Gabriel->health.healthTrans);
		SpriteSetSpriteSource(Gabriel->health.healthSprite, Gabriel->health.healthSrc);
		SpriteSetMesh(Gabriel->health.healthSprite, Gabriel->health.healthMesh);
		SpriteSetFrame(Gabriel->health.healthSprite, 0);

		Gabriel->sheild.sheildMesh = MeshCreateQuadCorner(-1.0f, -1.0f, 1.0f, 1.0f, "1x1Mesh");
		Gabriel->sheild.sheildTexture = AEGfxTextureLoad("./Assets/enemy/Boss/Boss_Health.png");
		Gabriel->sheild.sheildSrc = SpriteSourceCreate(1, 1, Gabriel->sheild.sheildTexture);
		Gabriel->sheild.sheildObj = GameObjectCreate();
		Gabriel->sheild.sheildSprite = SpriteCreate();
		Gabriel->sheild.sheildTrans = TransformCreate();

		GameObjectSetCollidable(Gabriel->sheild.sheildObj, false);
		GameObjectAddSprite(Gabriel->sheild.sheildObj, Gabriel->sheild.sheildSprite);
		GameObjectAddTransform(Gabriel->sheild.sheildObj, Gabriel->sheild.sheildTrans);
		SpriteSetSpriteSource(Gabriel->sheild.sheildSprite, Gabriel->sheild.sheildSrc);
		SpriteSetMesh(Gabriel->sheild.sheildSprite, Gabriel->sheild.sheildMesh);
		SpriteSetFrame(Gabriel->sheild.sheildSprite, 0);

		TextManagerLoad(&Gabriel->speech, WHITE);
	}

	barVertexList = MeshCreateQuad(0.5f, 0.5f, 1.0f, 1.0f, "1x1Mesh");
	barTexture = AEGfxTextureLoad("./Assets/enemy/Boss/Health_Bar_Empty_Bad.png");
	barSpriteSrc = SpriteSourceCreate(1, 1, barTexture);
	barHeartGameObj = GameObjectCreate();
	barSpriteP = SpriteCreate();
	barTransform = TransformCreate();

	GameObjectSetCollidable(barHeartGameObj, false);
	GameObjectAddSprite(barHeartGameObj, barSpriteP);
	GameObjectAddTransform(barHeartGameObj, barTransform);
	SpriteSetSpriteSource(barSpriteP, barSpriteSrc);
	SpriteSetMesh(barSpriteP, barVertexList);
	SpriteSetFrame(barSpriteP, 0);



}
// Initialize the ...
void BossInit(Boss* Gabriel, const char* name)
{
	char pathName[FILENAME_MAX] = "";
	Gabriel->Object = GameObjectFactoryBuild(name);

	if (Gabriel->Object)
	{
		GameObjectSetAlive(Gabriel->Object, true);
		GameObjectSetMaxLives(Gabriel->Object, 2000);
		GameObjectSetLives(Gabriel->Object);
		
		GameObjectSetMana(Gabriel->Object);

		BulletManagerInit(&Gabriel->SoulFire, BT_HELLFIRE);
		LightningTrapInit(Gabriel);
		EarthSpikeInit(Gabriel);
		VoidBlastInit(Gabriel);
		BulletManagerSetParent(&Gabriel->SoulFire, Gabriel->Object);
		TransformSetTranslation(GameObjectGetTransform(Gabriel->Object), &Gabriel->spawnLoc);


		TextManagerInit(&Gabriel->speech, "Dialogue");
	}

	Stream stream;
	sprintf_s(pathName, _countof(pathName), "Data/objectData/%sCollider.txt", name);
	stream = StreamOpen(pathName);

	if (stream)
	{
		Gabriel->visionCollider.angleOfSight = StreamReadFloat(stream);
		Gabriel->visionCollider.attackRange = StreamReadFloat(stream);
		Gabriel->visionCollider.chaseRange = StreamReadFloat(stream);
		Gabriel->visionCollider.detectionRange = StreamReadFloat(stream);
		StreamClose(&stream);
		TraceMessage("Closed %s file.", pathName);
	}

	Gabriel->movement.speed = 500.0f;
	Gabriel->movement.UndressTimer = 1.0f;

	Gabriel->orientation = ROYALNONE;
	Gabriel->state = UNDRESSING;
	Gabriel->stance = Relaxed;
	Gabriel->movement.encounterSpeech = true;
	Gabriel->movement.speechTimer = 10.0f;

	TextManagerUpdateText(&Gabriel->speech, " ");



	SpritePtr sprite = GameObjectGetSprite(Gabriel->Object);
	AnimationPtr animation = GameObjectGetAnimation(Gabriel->Object);
	SpriteSetMesh(sprite, Gabriel->sprite.mesh[_3x3]);
	SpriteSetSpriteSource(sprite, Gabriel->sprite.SpriteSrc[FRONT][RoyalUnressing]);
	AnimationPlay(animation, 1, 0, false);
}

void BossCollisionChecks(MapManager* map, Boss* Gabriel)
{
	if (Gabriel && map)
	{
		MapCollisionCheck(Gabriel->Object, map);
		BulletManagerCheckMapCollisions(&Gabriel->SoulFire, map);
		BulletManagerCheckCollisions(&Gabriel->SoulFire, GetPlayerObj());

		Mana shield = GameObjectGetMana(Gabriel->Object);
		if (!Gabriel->movement.encounterSpeech)
		{
			if (shield > 0)
			{
				if (Gabriel->state != RESTING)
				{
					AbilitiesBossCollisionResolveMana(GetPlayerObj(), Gabriel->Object);
					AbilitiesBossCollisionResolveMana(GetLightningGameObject(), Gabriel->Object);
					for (int i = 0; i < MAX_BULLETS; i++)
					{
						AbilitiesBossCollisionResolveMana(getPlayerPtr()->bullet.bulletList[i], Gabriel->Object);
					}
				}
			}
			else
			{
				AbilitiesBossCollisionResolve(GetPlayerObj(), Gabriel->Object);
				AbilitiesBossCollisionResolve(GetLightningGameObject(), Gabriel->Object);

				for (int i = 0; i < MAX_BULLETS; i++)
				{
					AbilitiesBossCollisionResolve(getPlayerPtr()->bullet.bulletList[i], Gabriel->Object);
				}
			}
		}
		//CongratulationTimer = 0.0f;
		EarthAbilityCollision();
		LighningAbilityCollision();
		VoidBlastAbilityCollision();
	}

}

// Update the ...
// Params:
//	 dt = Change in time (in seconds) since the last game loop.
void BossUpdate(Boss* Gabriel, float dt)
{
	if (Gabriel->Object)
	{
		ParticleEmittterSpawn(GameObjectGetParticleEmitter(Gabriel->Object), ParticleEmitterSpawnFloatRandom, ParticleEmitterUpdateReverseGravity, .55f, .75f);
		GameObjectUpdate(Gabriel->Object, dt);
		HomingFireballUpdate(Gabriel, dt);
		BulletManagerUpdate(&Gabriel->SoulFire, dt);
		LightningTrapUpdate(dt);
		EarthSpikeUpdate(dt);
		VoidBlastUpdate(dt);
		TextManagerUpdate(&Gabriel->speech, dt);
		TextManagerSetTranslationToParentAdvanced(&Gabriel->speech, Gabriel->Object, 50.0f);

		bossState = Gabriel->state;
	}
}

void BossDraw(Boss* Gabriel, MapManager* map, CameraPtr camera)
{
	if (Gabriel->Object)
	{
		GameObjectDraw(Gabriel->Object, camera);
		BulletManagerDraw(&Gabriel->SoulFire, camera);
		LightningTrapDraw(camera);
		EarthSpikeDraw(camera, map);
		VoidBlastDraw(camera);

		if (!LevelOverseerHideUI())
		{
			BossHealthDraw(Gabriel, camera);
			TextManagerDraw(&Gabriel->speech, camera);
		}



		//char buffer[FILENAME_MAX] = "";
		//sprintf_s(buffer, FILENAME_MAX, "Angle: %f", Gabriel->SoulFire.bossVar.motionAngle);
		//TextManagerUpdateText(&text, buffer);

		//Vector2D cameraloc = CameraGetLocation(camera);
		//TextManagerSetTranslation(&text, cameraloc.x - 600, cameraloc.y + 200);
		//TextManagerUpdate(&text, GetDt());
	}
}

// Shutdown the ...
void BossShutdown(Boss* Gabriel)
{
	if (Gabriel->Object)
	{
		GameObjectFree(&Gabriel->Object);
		BulletManagerShutdown(&Gabriel->SoulFire);
		LightningTrapShutdown();
		EarthSpikeShutdown();
		VoidBlastShutdown();
		TextManagerShutdown(&Gabriel->speech);
	}
}

void BossUnLoad(Boss* Gabriel)
{
	for (int i = 0; i < BOSS_ORIENTATION; i++)
	{
		for (int j = 0; j < BOSSSPRITE; j++)
		{
			if (Gabriel->sprite.SpriteSrc[i][j])
			{
				SpriteSourceFree(&Gabriel->sprite.SpriteSrc[i][j]);
				AEGfxTextureUnload(Gabriel->sprite.Texture[i][j]);
			}
		}
	}

	for (int k = 0; k < MESH; k++)
	{
		if (Gabriel->sprite.mesh[k])
		{
			AEGfxMeshFree(Gabriel->sprite.mesh[k]);
		}
	}

	BulletManagerUnload(&Gabriel->SoulFire);
	LightningTrapUnload();
	EarthSpikeUnload();
	VoidBlastUnload();
	TextManagerUnload(&Gabriel->speech);

}


void BossDeathResolve(Boss* Gabriel, Player* player, AudioControllerPtr audio, float dt)
{
	if (Gabriel)
	{
		Health health = GameObjectGetLives(Gabriel->Object);


		if (AEInputCheckCurr(VK_DELETE))
		{
			health = 0;
			GameObjectUpdateLives(Gabriel->Object, -GameObjectGetLives(Gabriel->Object));
		}

		if (health <= 0)
		{
			health = 0;
			GameObjectUpdateLives(Gabriel->Object, health);
			AudioManagerFadeToStop(audio);

			CongratulationTimer += dt;

			if (CongratulationTimer >= 0.0f && CongratulationTimer <= 5.0f)
			{
				TextManagerUpdateText(&player->wisp.text, "We've done it!!\n We defeated the King.");
				TextManagerSetTranslationToParent(&player->wisp.text, player->wisp.wispObject);
			}
			
			if (CongratulationTimer >= 5.0f && CongratulationTimer <= 10.0f)
			{
				TextManagerUpdateText(&player->wisp.text, "The Village is Saved.");
				TextManagerSetTranslationToParent(&player->wisp.text, player->wisp.wispObject);
			}

			if (CongratulationTimer > 10.0f)
			{
				TextManagerUpdateText(&player->wisp.text, " ");
				GameStateManagerSetNextState(GsCredits);
			}

			if (!Gabriel->movement.looseSpeech)
			{
				Gabriel->movement.speechTimer = 5.0f;
				Gabriel->movement.looseSpeech = true;
			}
		}
	}
}

BossState getBossState()
{
	return bossState;
}

void BossHealthDraw(Boss* Gabriel, CameraPtr cam) {

	float lives = (float)GameObjectGetLives(Gabriel->Object);
	float maxLives = (float)GameObjectGetMaxLives(Gabriel->Object);
	Vector2D windims = getWindowDimensions();
	(Gabriel);
	(cam);

	

		Vector2D scale;
		scale.x = (lives / maxLives) * 460;
		scale.y = 70;
		TransformSetScale(Gabriel->health.healthTrans, &scale);

		//-----------------------DRAW HEALTH----------------------------

		if (lives > 0)
		{
			Vector2D pos;
			//Vector2DSet(&pos, (windims.x * .5f) + 225 + (i * scale.x), (windims.y * .5f) - 32);
			Vector2DSet(&pos, (windims.x * .5f) - 95, (windims.y * .5f) - 50);
			//Vector2DSet(&pos, CameraGetLocation(cam).x + 605 - (scale.x / 2) - i * scale.x, CameraGetLocation(cam).y + 292);
			TransformSetTranslation(Gabriel->health.healthTrans, &pos);

			GameObjectDrawWithoutScaling(Gabriel->health.healthObj, NULL);

		}
		//-----------------------DRAW MANA----------------------------
		Vector2D scale2;
		//500 is the max mana for Gabriel, don't have a function to access that currently
		float mana = (float)GameObjectGetMana(Gabriel->Object);
		if (mana > 0)
		{
			scale2.x = (mana / 500) * 460;
			scale2.y = 70;
			TransformSetScale(Gabriel->sheild.sheildTrans, &scale2);

			Vector2D pos2;
			//Vector2DSet(&pos2, (windims.x * .5f) + 225 + , (windims.y * .5f) - 32);
			Vector2DSet(&pos2, (windims.x * .5f) - 95, (windims.y * .5f) - 50);
			//Vector2DSet(&pos2, CameraGetLocation(cam).x + 605 - (scale2.x / 2) - i * scale2.x, CameraGetLocation(cam).y + 292);
			TransformSetTranslation(Gabriel->sheild.sheildTrans, &pos2);

			GameObjectDrawWithoutScaling(Gabriel->sheild.sheildObj, NULL);
		}
	//-----------------------DRAW FRAMES----------------------------
	Vector2D emptyScale;
	Vector2DSet(&emptyScale, 512, 64);
	TransformSetScale(GameObjectGetTransform(barHeartGameObj), &emptyScale);


	Vector2D emptyDrawPos;

	Vector2DSet(&emptyDrawPos, (windims.x * .5f) - 300, (windims.y * .5f) - 32);
	TransformSetTranslation(GameObjectGetTransform(barHeartGameObj), &emptyDrawPos);
	GameObjectDrawWithoutScaling(barHeartGameObj, NULL);

}

void SetBossVerticalPosition(Vertical vert)
{
	verticalPosition = vert;
}


Vertical GetBossVerticalPosition()
{
	return verticalPosition;
}

//------------------------------------------------------------------------------
// Private Functions:
//------------------------------------------------------------------------------
