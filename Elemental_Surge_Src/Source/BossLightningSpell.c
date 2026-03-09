//------------------------------------------------------------------------------
//
// Filename: BossLightningSpell.c
// Authors : Cyrus Bozorgzad
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "AEEngine.h"
#include "BossLightningSpell.h"
#include "Sprite.h"
#include "SpriteSource.h"
#include "Mesh.h"
#include "BossFireSpell.h"
#include "Boss.h"
#include "Collision.h"
#include "Vector2D.h"
#include "BulletManager.h"
#include "GameObjectFactory.h"
#include "LevelOverseer.h"
#include "Transform.h"
#include "GameObject.h"
#include "Random.h"
#include "Physics.h"
#include "Animation.h"
#include "Map.h"
#include "player.h"
#define _USE_MATH_DEFINES
#include <math.h>
#include "ParticleEmitter.h"

#define SPEED 700
#define LERPSPEED 0.1f
#define OFSSETSCALE 100
#define MAX_TRAPS 20

//------------------------------------------------------------------------------
// Private Constants:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Private Structures:
//------------------------------------------------------------------------------
typedef struct LightningSpell
{
	AEGfxTexture* Texture[MAX_TRAPS][STANCE];

	AEGfxVertexList* mesh[MESH];

	SpriteSourcePtr SpriteSrc[MAX_TRAPS][STANCE];

	GameObjectPtr obj[MAX_TRAPS];

	GameObjectPtr Parent;

}LightningSpell;

typedef struct LightningTraps
{
	float lifeTime[MAX_TRAPS];
	float spellTimer[MAX_TRAPS];
	float deathTimer[MAX_TRAPS];

	AttackingStance stance[MAX_TRAPS];


	int counter;

	Vector2D pos[MAX_TRAPS];
	Vector2D vel[MAX_TRAPS];
	Vector2D newVel[MAX_TRAPS];
	Vector2D targetLoc[MAX_TRAPS];

	LightningSpell spell;

}LightningTraps;
//------------------------------------------------------------------------------
// Public Variables:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Private Variables:
//------------------------------------------------------------------------------
LightningTraps Traps;

//------------------------------------------------------------------------------
// Private Function Declarations:
//------------------------------------------------------------------------------
void setLightningSpellAnimation(GameObjectPtr obj, AttackingStance newStance, int i);
//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------



//------------------------------------------------------------------------------
// Private Functions:
//------------------------------------------------------------------------------


void LightningTrapLoad()
{
	Traps.spell.mesh[_3x2] = MeshCreateQuad(0.5f, 0.5f, 1.0f / 3, 1.0f / 2, "Mesh3x2");
	Traps.spell.mesh[_3x3] = MeshCreateQuad(0.5f, 0.5f, 1.0f / 3, 1.0f / 3, "Mesh3x3");
	Traps.spell.mesh[_4x3] = MeshCreateQuad(0.5f, 0.5f, 1.0f / 4, 1.0f / 3, "Mesh4x3");

	for (int i = 0; i < MAX_TRAPS; i++)
	{
		Traps.spell.Texture[i][Charged] = AEGfxTextureLoad("Assets/enemy/Boss/lightningAttack.png");
		AE_ASSERT_MESG(Traps.spell.Texture[i][Charged], "Failed to create texture!!");
		
		Traps.spell.Texture[i][WindUp] = AEGfxTextureLoad("Assets/enemy/Boss/lightningWindup.png");
		AE_ASSERT_MESG(Traps.spell.Texture[i][WindUp], "Failed to create texture!!");
		
		Traps.spell.Texture[i][Release] = AEGfxTextureLoad("Assets/enemy/Boss/lightningDeath.png");
		AE_ASSERT_MESG(Traps.spell.Texture[i][Release], "Failed to create texture!!");

		Traps.spell.SpriteSrc[i][WindUp] = SpriteSourceCreate(4, 3, Traps.spell.Texture[i][WindUp]);
		Traps.spell.SpriteSrc[i][Charged] = SpriteSourceCreate(3, 2, Traps.spell.Texture[i][Charged]);
		Traps.spell.SpriteSrc[i][Release] = SpriteSourceCreate(3, 3, Traps.spell.Texture[i][Release]);
	}
}


void LightningTrapInit(Boss* Gabriel)
{
	for (int i = 0; i < MAX_TRAPS; i++)
	{
		Traps.spell.obj[i] = GameObjectFactoryBuild("LigntningTraps");

		if (Traps.spell.obj[i])
		{
			LightningTrapSetParent(&Traps, Gabriel->Object);
			GameObjectSetAlive(Traps.spell.obj[i], false);
		}
	}
}

void LightningTrapSpawn(int num)
{
	for (int i = 0; i < MAX_TRAPS; i++)
	{
		if (!GameObjectGetAlive(Traps.spell.obj[i]))
		{
			GameObjectSetDying(Traps.spell.obj[i], false);
			if (Traps.counter < num)
			{
				Vector2D mapDimension = MapGetDimensionsTiles(getMapPtr());
				int x = RandomRange(5, (int)mapDimension.x-5);
				int y = RandomRange(5, (int)mapDimension.y-5);
				
				float timer = RandomRangeFloat(3, 7);

				if (i % 3 == 0)
				{
					float _x = RandomRangeFloat(GetPlayerPos()->x - 100, GetPlayerPos()->x + 100);
					float _y = RandomRangeFloat(GetPlayerPos()->y - 100, GetPlayerPos()->y + 100);
					Vector2DSet(&Traps.pos[i], _x, _y);
				}
				else
				{
					Traps.pos[i] = MapTranslateArrayToWorld(getMapPtr(), x, y);
				}

				Traps.lifeTime[i] = timer;
				Traps.spellTimer[i] = 0.5f;

				GameObjectSetAlive(Traps.spell.obj[i], TRUE);

				setLightningSpellAnimation(Traps.spell.obj[i], WindUp, i);

				TransformSetTranslation(GameObjectGetTransform(Traps.spell.obj[i]), &Traps.pos[i]);

				++Traps.counter;
			}
		}

		if (Traps.counter >= num)
		{
			Traps.counter = 0;
			break;
		}

	}
}

void LightningTrapUpdate(float dt)
{
		for (int i = 0; i < MAX_TRAPS; i++)
		{

			if (GameObjectGetAlive(Traps.spell.obj[i]))
			{
				ParticleEmittterSpawn(GameObjectGetParticleEmitter(Traps.spell.obj[i]), ParticleEmitterSpawnExplode, ParticleEmitterUpdateLerp, .25f, .4f);

				if (Traps.stance[i] == Charged)
				{
					if (Traps.lifeTime[i] > 0)
					{
						Traps.lifeTime[i] -= GetDt();
					}
					if (Traps.lifeTime[i] < 0)
					{
						setLightningSpellAnimation(Traps.spell.obj[i], Release, i);
						Traps.lifeTime[i] = 0;
						Traps.deathTimer[i] = 0.3f;
					}
				}

				if (Traps.deathTimer[i] > 0)
				{
					Traps.deathTimer[i] -= GetDt();
				}
				if (Traps.deathTimer[i] < 0)
				{
					GameObjectSetDying(Traps.spell.obj[i], true);
					Traps.deathTimer[i] = 0;
				}

				if (Traps.spellTimer[i] > 0)
				{
					Traps.spellTimer[i] -= GetDt();
				}

				if (Traps.spellTimer[i] < 0)
				{
					setLightningSpellAnimation(Traps.spell.obj[i], Charged, i);

					Traps.spellTimer[i] = 0;
				}
		
				GameObjectUpdate(Traps.spell.obj[i], dt);
			}
		}
}


void LightningTrapDraw(CameraPtr camera)
{
	for (int i = 0; i < MAX_TRAPS; i++)
	{

		if (GameObjectGetAlive(Traps.spell.obj[i]))
		{
			GameObjectDraw(Traps.spell.obj[i], camera);
		}
	}
}


void LightningTrapSetParent(LightningTraps* traps, GameObjectPtr parent)
{
	if (traps && parent)
	{
		traps->spell.Parent = parent;
	}
}

void LighningAbilityCollision()
{
	for (int i = 0; i < MAX_TRAPS; i++)
	{
		if (Traps.spell.obj[i])
		{
			if (Traps.stance[i] == Charged)
			{
				AbilitiesCollisionResolve(Traps.spell.obj[i], GetPlayerObj());

				//setLightningSpellAnimation(Traps.spell.obj[i], Release, i);

				//Traps.deathTimer[i] = 0.3f;
			}
		}
	}
}

void LightningTrapShutdown()
{
	for (int i = 0; i < MAX_TRAPS; i++)
	{
		if (Traps.spell.obj[i])
		{
			GameObjectFree(&Traps.spell.obj[i]);
		}
	}
}

void LightningTrapUnload()
{
	for (int i = 0; i < MAX_TRAPS; i++)
	{
		for (int j = 0; j < STANCE; j++)
		{
			if (Traps.spell.SpriteSrc[i])
			{
				SpriteSourceFree(&Traps.spell.SpriteSrc[i][j]);
			}
			if (Traps.spell.Texture[i])
			{
				AEGfxTextureUnload(Traps.spell.Texture[i][j]);
			}
		}
	}

	for (int k = 0; k < MESH; k++)
	{
		if (Traps.spell.mesh[k])
		{
			AEGfxMeshFree(Traps.spell.mesh[k]);
		}
	}
}

//------------------------------------------------------------------------------
// Private Functions:
//------------------------------------------------------------------------------

void setLightningSpellAnimation(GameObjectPtr obj, AttackingStance newStance, int i)
{
	if (obj)
	{
		if (Traps.stance[i] != newStance)
		{
			Traps.stance[i] = newStance;

			SpritePtr pSprite = GameObjectGetSprite(Traps.spell.obj[i]);
			AnimationPtr animation = GameObjectGetAnimation(Traps.spell.obj[i]);

			switch (newStance)
			{
			case WindUp:
				SpriteSetSpriteSource(pSprite, Traps.spell.SpriteSrc[i][newStance]);
				SpriteSetMesh(pSprite, Traps.spell.mesh[_4x3]);
				AnimationPlay(animation, 7, 0.05f, false);
				break;
			case Charged:
				SpriteSetSpriteSource(pSprite, Traps.spell.SpriteSrc[i][newStance]);
				SpriteSetMesh(pSprite, Traps.spell.mesh[_3x2]);
				AnimationPlay(animation, 6, 0.05f, true);
				break;
			case Release:
				SpriteSetSpriteSource(pSprite, Traps.spell.SpriteSrc[i][newStance]);
				SpriteSetMesh(pSprite, Traps.spell.mesh[_3x3]);
				AnimationPlay(animation, 9, 0.05f, false);
				break;
			default:
				break;
			}
		}

	}
}