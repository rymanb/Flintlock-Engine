//------------------------------------------------------------------------------
//
// Filename: BossEarthSpell.c
// Authors : Cyrus Bozorgzad
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "AEEngine.h"
#include "BossEarthSpell.h"
#include "Sprite.h"
#include "SpriteSource.h"
#include "Mesh.h"
#include "BossFireSpell.h"
#include "Collision.h"
#include "Boss.h"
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
#include "MapManager.h"
#define _USE_MATH_DEFINES
#include <math.h>
#include "ParticleEmitter.h"

#define SPEED 700
#define LERPSPEED 0.1f
#define OFSSETSCALE 100
#define MAX_SPIKES 20

//------------------------------------------------------------------------------
// Private Constants:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Private Structures:
//------------------------------------------------------------------------------

typedef struct EarthSpell
{
	AEGfxTexture* Texture[MAX_SPIKES][STANCE];

	AEGfxVertexList* mesh[MESH];

	SpriteSourcePtr SpriteSrc[MAX_SPIKES][STANCE];

	GameObjectPtr obj[MAX_SPIKES];

	GameObjectPtr Parent;

}EarthSpell;

typedef struct EarthSpikes
{
	float lifeTime[MAX_SPIKES];
	float spellTimer[MAX_SPIKES];
	float deathTimer[MAX_SPIKES];

	AttackingStance stance[MAX_SPIKES];

	int counter;

	Vector2D pos[MAX_SPIKES];
	Vector2D vel[MAX_SPIKES];
	Vector2D newVel[MAX_SPIKES];
	Vector2D targetLoc[MAX_SPIKES];

	EarthSpell spell;



}EarthSpikes;
//------------------------------------------------------------------------------
// Public Variables:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Private Variables:
//------------------------------------------------------------------------------
EarthSpikes Spikes;

//------------------------------------------------------------------------------
// Private Function Declarations:
//------------------------------------------------------------------------------
void setSpellEarthAnimation(GameObjectPtr obj, AttackingStance newStance, int i);
//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------



//------------------------------------------------------------------------------
// Private Functions:
//------------------------------------------------------------------------------


void EarthSpikeLoad()
{
	Spikes.spell.mesh[_3x2] = MeshCreateQuad(0.5f, 0.5f, 1.0f / 3, 1.0f / 2, "Mesh3x2");
	Spikes.spell.mesh[_2x2] = MeshCreateQuad(0.5f, 0.5f, 1.0f / 2, 1.0f / 2, "Mesh2x2");
	Spikes.spell.mesh[_4x3] = MeshCreateQuad(0.5f, 0.5f, 1.0f / 4, 1.0f / 3, "Mesh4x3");

	for (int i = 0; i < MAX_SPIKES; i++)
	{
		Spikes.spell.Texture[i][WindUp] = AEGfxTextureLoad("Assets/enemy/Boss/earthWindup.png");
		AE_ASSERT_MESG(Spikes.spell.Texture[i][WindUp], "Failed to create texture!!");
		
		Spikes.spell.Texture[i][Charged] = AEGfxTextureLoad("Assets/enemy/Boss/earthAttack.png");
		AE_ASSERT_MESG(Spikes.spell.Texture[i][Charged], "Failed to create texture!!");
		
		Spikes.spell.Texture[i][Release] = AEGfxTextureLoad("Assets/enemy/Boss/earthDeath.png");
		AE_ASSERT_MESG(Spikes.spell.Texture[i][Release], "Failed to create texture!!");

		Spikes.spell.SpriteSrc[i][WindUp] = SpriteSourceCreate(2, 2, Spikes.spell.Texture[i][WindUp]);
		Spikes.spell.SpriteSrc[i][Charged] = SpriteSourceCreate(3, 2, Spikes.spell.Texture[i][Charged]);
		Spikes.spell.SpriteSrc[i][Release] = SpriteSourceCreate(4, 3, Spikes.spell.Texture[i][Release]);
	}
}


void EarthSpikeInit(Boss* Gabriel)
{
	for (int i = 0; i < MAX_SPIKES; i++)
	{
		Spikes.spell.obj[i] = GameObjectFactoryBuild("EarthSpikes");

		if (Spikes.spell.obj[i])
		{
			EarthSpikeSetParent(&Spikes, Gabriel->Object);
			GameObjectSetAlive(Spikes.spell.obj[i], false);
		}
	}
}

void EarthSpikeSpawn()
{
	for (int i = 0; i < MAX_SPIKES; i++)
	{
		if (!GameObjectGetAlive(Spikes.spell.obj[i]))
		{
			GameObjectSetDying(Spikes.spell.obj[i], false);

			Vector2D mapDimension = MapGetDimensionsTiles(getMapPtr());
			int x = 0, y = 0;
			if (!x)
			{
				x  = RandomRange(9, 39);
			}
		
				
			 y = (int)mapDimension.y - 7;

			Spikes.pos[i] = MapTranslateArrayToWorld(getMapPtr(), x, y);

			Vector2DSet(&Spikes.pos[i], Spikes.pos[i].x, Spikes.pos[i].y + 38);
			
				
			Spikes.spellTimer[i] = 0.5f;

			Spikes.lifeTime[i] = 3.0f;

			GameObjectSetAlive(Spikes.spell.obj[i], TRUE);

			TransformSetTranslation(GameObjectGetTransform(Spikes.spell.obj[i]), &Spikes.pos[i]);

			setSpellEarthAnimation(Spikes.spell.obj[i], WindUp, i);
			
		}
	}
}

void EarthSpikeUpdate(float dt)
{
		for (int i = 0; i < MAX_SPIKES; i++)
		{

			if (GameObjectGetAlive(Spikes.spell.obj[i]))
			{
				
				if (Spikes.stance[i] == Charged)
				{
					if (Spikes.lifeTime[i] > 0)
					{
						Spikes.lifeTime[i] -= GetDt();
					}
					if (Spikes.lifeTime[i] < 0)
					{
						setSpellEarthAnimation(Spikes.spell.obj[i], Release, i);
						Spikes.lifeTime[i] = 0;
						Spikes.deathTimer[i] = 0.3f;
					}
				}

				if (Spikes.deathTimer[i] > 0)
				{
					Spikes.deathTimer[i] -= GetDt();
				}
				if (Spikes.deathTimer[i] < 0)
				{
					GameObjectSetDying(Spikes.spell.obj[i], true);
					Spikes.deathTimer[i] = 0;
				}

				if (Spikes.spellTimer[i] > 0)
				{
					Spikes.spellTimer[i] -= GetDt();
					ParticleEmittterSpawn(GameObjectGetParticleEmitter(Spikes.spell.obj[i]), ParticleEmitterSpawnFloatRandom, ParticleEmitterUpdateGravity, .55f, .1f);

				}

				if (Spikes.spellTimer[i] < 0)
				{
					setSpellEarthAnimation(Spikes.spell.obj[i], Charged, i);

					Spikes.spellTimer[i] = 0;
				}

				GameObjectUpdate(Spikes.spell.obj[i], dt);
			}
		}
}


void EarthSpikeDraw(CameraPtr camera, MapManager* map)
{
	for (int i = 0; i < MAX_SPIKES; i++)
	{

		if (GameObjectGetAlive(Spikes.spell.obj[i]))
		{
			TransformPtr transform = GameObjectGetTransform(Spikes.spell.obj[i]);
			Vector2D translation = *TransformGetTranslation(transform);
			float alpha;
			float tints[4];
			float* tintsPtr = tints;
			MapManagerCalculateAccumulatedLight(map, translation, &alpha, tintsPtr);
			GameObjectDrawAdvanced(Spikes.spell.obj[i], camera, tints[0] + alpha, tints[1] + alpha, tints[2] + alpha, 1, AE_GFX_BM_BLEND);
			//GameObjectDraw(Spikes.spell.obj[i], camera);
		}
	}
}


void EarthSpikeSetParent(EarthSpikes* spikes, GameObjectPtr parent)
{
	if (spikes && parent)
	{
		spikes->spell.Parent = parent;
	}
}

void EarthSpikeShutdown()
{
	for (int i = 0; i < MAX_SPIKES; i++)
	{
		if (Spikes.spell.obj[i])
		{
			GameObjectFree(&Spikes.spell.obj[i]);
		}
	}
}

void EarthSpikeUnload()
{
	for (int i = 0; i < MAX_SPIKES; i++)
	{
		for (int j = 0; j < STANCE; j++)
		{
			if (Spikes.spell.SpriteSrc[i])
			{
				SpriteSourceFree(&Spikes.spell.SpriteSrc[i][j]);
			}
			if (Spikes.spell.Texture[i])
			{
				AEGfxTextureUnload(Spikes.spell.Texture[i][j]);
			}
		}
	}

	for (int k = 0; k < MESH; k++)
	{
		if (Spikes.spell.mesh[k])
		{
			AEGfxMeshFree(Spikes.spell.mesh[k]);
		}
	}

}

void EarthAbilityCollision()
{
	for (int i = 0; i < MAX_SPIKES; i++)
	{
		if (Spikes.spell.obj[i])
		{
			if (Spikes.stance[i] == Charged)
			{
				AbilitiesCollisionResolve(Spikes.spell.obj[i], GetPlayerObj());

				setSpellEarthAnimation(Spikes.spell.obj[i], Release, i);

				Spikes.deathTimer[i] = 0.3f;
			}
		}
	}
}

//------------------------------------------------------------------------------
// Private Functions:
//------------------------------------------------------------------------------

void setSpellEarthAnimation(GameObjectPtr obj, AttackingStance newStance, int i)
{
	if (obj)
	{
		if (Spikes.stance[i] != newStance)
		{
			Spikes.stance[i] = newStance;

			SpritePtr pSprite = GameObjectGetSprite(Spikes.spell.obj[i]);
			AnimationPtr animation = GameObjectGetAnimation(Spikes.spell.obj[i]);

			switch (newStance)
			{
			case WindUp:
				SpriteSetSpriteSource(pSprite, Spikes.spell.SpriteSrc[i][newStance]);
				SpriteSetMesh(pSprite, Spikes.spell.mesh[_2x2]);
				AnimationPlay(animation, 4, 0.05f, false);
				break;
			case Charged:
				SpriteSetSpriteSource(pSprite, Spikes.spell.SpriteSrc[i][newStance]);
				SpriteSetMesh(pSprite, Spikes.spell.mesh[_3x2]);
				AnimationPlay(animation, 6, 0.05f, false);
				break;
			case Release:
				SpriteSetSpriteSource(pSprite, Spikes.spell.SpriteSrc[i][newStance]);
				SpriteSetMesh(pSprite, Spikes.spell.mesh[_4x3]);
				AnimationPlay(animation, 12, 0.05f, false);
				break;
			default:
				break;
			}
		}

	}
}