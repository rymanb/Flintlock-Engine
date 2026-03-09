//------------------------------------------------------------------------------
//
// Filename: BossVoidSpell.c
// Authors : Cyrus Bozorgzad
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "AEEngine.h"
#include "BossVoidSpell.h"
#include "Sprite.h"
#include "SpriteSource.h"
#include "Mesh.h"
#include "BossFireSpell.h"
#include "Boss.h"
#include "Vector2D.h"
#include "BulletManager.h"
#include "GameObjectFactory.h"
#include "Collision.h"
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

#define SPEED 700
#define LERPSPEED 0.1f
#define OFSSETSCALE 100

float scaleOff = 0;


//------------------------------------------------------------------------------
// Private Constants:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Private Structures:
//------------------------------------------------------------------------------

typedef struct EarthSpell
{
	AEGfxTexture* Texture[STANCE];

	AEGfxVertexList* mesh[MESH];

	SpriteSourcePtr SpriteSrc[STANCE];

	GameObjectPtr obj;

	GameObjectPtr Parent;

}EarthSpell;

typedef struct VoidBlasts
{
	float lifeTime;
	float spellTimer;
	float deathTimer;

	AttackingStance stance;

	int counter;

	Vector2D pos;
	Vector2D vel;
	Vector2D newVel;
	Vector2D targetLoc;

	EarthSpell spell;



}VoidBlasts;
//------------------------------------------------------------------------------
// Public Variables:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Private Variables:
//------------------------------------------------------------------------------
VoidBlasts Void;

//------------------------------------------------------------------------------
// Private Function Declarations:
//------------------------------------------------------------------------------
void setSpellVoidAnimation(GameObjectPtr obj, AttackingStance newStance);
//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------



//------------------------------------------------------------------------------
// Private Functions:
//------------------------------------------------------------------------------


void VoidBlastLoad()
{
	Void.spell.mesh[_5x4] = MeshCreateQuad(0.5f, 0.5f, 1.0f / 5, 1.0f / 4, "Mesh5x4");
	Void.spell.mesh[_4x4] = MeshCreateQuad(0.5f, 0.5f, 1.0f / 4, 1.0f / 4, "Mesh4x4");


	Void.spell.Texture[WindUp] = AEGfxTextureLoad("Assets/enemy/Boss/soulfireWindup.png");
	AE_ASSERT_MESG(Void.spell.Texture[WindUp], "Failed to create texture!!");

	Void.spell.Texture[Charged] = AEGfxTextureLoad("Assets/enemy/Boss/soulfireAttack.png");
	AE_ASSERT_MESG(Void.spell.Texture[Charged], "Failed to create texture!!");



	Void.spell.SpriteSrc[WindUp] = SpriteSourceCreate(5, 4, Void.spell.Texture[WindUp]);
	Void.spell.SpriteSrc[Charged] = SpriteSourceCreate(4, 4, Void.spell.Texture[Charged]);
}


void VoidBlastInit(Boss* Gabriel)
{

	Void.spell.obj = GameObjectFactoryBuild("VoidBlast");

	if (Void.spell.obj)
	{
		VoidBlastSetParent(&Void, Gabriel->Object);
		GameObjectSetAlive(Void.spell.obj, false);
	}

}

void VoidBlastSpawn()
{
	if (!GameObjectGetAlive(Void.spell.obj))
	{
		GameObjectSetDying(Void.spell.obj, false);
		Vector2D scale;
		Vector2DSet(&scale, 75, 75);

		Void.pos = *TransformGetTranslation(GameObjectGetTransform(Void.spell.Parent));
		Void.targetLoc = *GetPlayerPos();

		Void.lifeTime = 5.0f;
		Void.spellTimer = 1.0f;

		GameObjectSetAlive(Void.spell.obj, TRUE);

		TransformSetTranslation(GameObjectGetTransform(Void.spell.obj), &Void.pos);

		TransformSetScale(GameObjectGetTransform(Void.spell.obj), &scale);

		scaleOff = 0;

		setSpellVoidAnimation(Void.spell.obj, WindUp);

	}

}

void VoidBlastUpdate(float dt)
{


	if (GameObjectGetAlive(Void.spell.obj))
	{

		Void.pos = *TransformGetTranslation(GameObjectGetTransform(Void.spell.obj));

		Vector2D dir;
		Vector2DSub(&dir, &Void.targetLoc, &Void.pos);
		Vector2D scale = *TransformGetScale(GameObjectGetTransform(Void.spell.obj));
		Vector2D hitboxscale = *HitboxGetScale(GameObjectGetTransform(Void.spell.obj));

		float distance = Vector2DDistance(&Void.targetLoc, &Void.pos);

	

	

		Vector2D norm;
		Vector2DNormalize(&norm, &dir);

		Void.vel = *PhysicsGetVelocity(GameObjectGetPhysics(Void.spell.obj));

		
		Vector2DScale(&Void.newVel, &norm, SPEED);


		if (Void.lifeTime >= 0)
		{
			Void.lifeTime -= GetDt();
		}
		if (Void.lifeTime < 0)
		{
			//setSpellVoidAnimation(Void.spell.obj, Release);
			Void.lifeTime = 0;
		}







		float modifiedLerp = LERPSPEED * (5.0f - Void.lifeTime) * 2.0f;

		modifiedLerp = easeInOutSine(modifiedLerp);


		if (distance > 100.0f && !GameObjectisDying(Void.spell.obj))
		{
			scaleOff += 0.03f;
			float breath = sinf((float)M_PI * scaleOff) * 8;
			scale.x += breath;
			scale.y += breath;
			
			hitboxscale.x += breath;
			hitboxscale.y += breath;

			Vector2DLerp(&Void.vel, &Void.vel, &Void.newVel, modifiedLerp);

			PhysicsSetVelocity(GameObjectGetPhysics(Void.spell.obj), &Void.vel);
		}
		if (distance< 50.0f)
		{
			scaleOff += 0.5f;
			float breath = easeInOutSine(scaleOff) * 25;
			scale.x += breath;
			scale.y += breath;
			
			hitboxscale.x += breath;
			hitboxscale.y += breath;

			Void.lifeTime = 0;
			setSpellVoidAnimation(Void.spell.obj, Charged);
			
			Vector2D zero;
			Vector2DZero(&zero);

			if (Void.spellTimer > 0)
			{
				Void.spellTimer -= GetDt();
			}

			if (Void.spellTimer < 0)
			{
				Void.spellTimer = 0;
			}

			

			if (Void.spellTimer == 0)
			{
				GameObjectSetDying(Void.spell.obj, true);
				Void.spellTimer = 0;
				Void.lifeTime = 0;
				Void.deathTimer = 0;
			}
			AEClamp(scale.x, 75, 200);
			AEClamp(scale.y, 75, 200);
			
			AEClamp(hitboxscale.x, 75, 200);
			AEClamp(hitboxscale.y, 75, 200);

			PhysicsSetVelocity(GameObjectGetPhysics(Void.spell.obj), &zero);
		}

		TransformSetScale(GameObjectGetTransform(Void.spell.obj), &scale);
		HitboxSetScale(GameObjectGetTransform(Void.spell.obj), &hitboxscale);
		GameObjectUpdate(Void.spell.obj, dt);
	}

}


void VoidBlastDraw(CameraPtr camera)
{

	if (GameObjectGetAlive(Void.spell.obj))
	{
		GameObjectDraw(Void.spell.obj, camera);
	}

}


void VoidBlastSetParent(VoidBlasts* _void, GameObjectPtr parent)
{
	if (_void && parent)
	{
		_void->spell.Parent = parent;
	}
}


void VoidBlastAbilityCollision()
{

	if (Void.spell.obj)
	{
		if (Void.stance == Charged)
		{
			AbilitiesCollisionResolve(Void.spell.obj, GetPlayerObj());

			Void.deathTimer = 0.3f;
		}
	}
	
}

void VoidBlastShutdown()
{

	if (Void.spell.obj)
	{
		GameObjectFree(&Void.spell.obj);
	}

}

void VoidBlastUnload()
{

	for (int j = 0; j < STANCE; j++)
	{
		if (Void.spell.SpriteSrc)
		{
			SpriteSourceFree(&Void.spell.SpriteSrc[j]);
		}
		if (Void.spell.Texture)
		{
			AEGfxTextureUnload(Void.spell.Texture[j]);
		}
	}


	for (int k = 0; k < MESH; k++)
	{
		if (Void.spell.mesh[k])
		{
			AEGfxMeshFree(Void.spell.mesh[k]);
		}
	}

}

//------------------------------------------------------------------------------
// Private Functions:
//------------------------------------------------------------------------------

void setSpellVoidAnimation(GameObjectPtr obj, AttackingStance newStance)
{
	if (obj)
	{
		if (Void.stance != newStance)
		{
			Void.stance = newStance;

			SpritePtr pSprite = GameObjectGetSprite(Void.spell.obj);
			AnimationPtr animation = GameObjectGetAnimation(Void.spell.obj);

			switch (newStance)
			{
			case WindUp:
				SpriteSetSpriteSource(pSprite, Void.spell.SpriteSrc[newStance]);
				SpriteSetMesh(pSprite, Void.spell.mesh[_5x4]);
				AnimationPlay(animation, 18, 0.05f, false);
				break;
			case Charged:
				SpriteSetSpriteSource(pSprite, Void.spell.SpriteSrc[newStance]);
				SpriteSetMesh(pSprite, Void.spell.mesh[_4x4]);
				AnimationPlay(animation, 16, 0.05f, false);
				break;
			case Release:
				SpriteSetSpriteSource(pSprite, Void.spell.SpriteSrc[newStance]);
				SpriteSetMesh(pSprite, Void.spell.mesh[_4x3]);
				AnimationPlay(animation, 12, 0.05f, false);
				break;
			default:
				break;
			}
		}

	}
}