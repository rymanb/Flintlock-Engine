//------------------------------------------------------------------------------
//
// Filename: ParticleEmitter.c
// Authors : Cyrus Bozorgzad
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "AEEngine.h"
#include "ParticleEmitter.h"
#include "GameObject.h"
#include "Vector2D.h"
#include "Stream.h"
#include "Particles.h"
#include "Mesh.h"
#include "Transform.h"
#include "Map.h"
#include "Random.h"
#include "LevelOverseer.h"
#include "Sprite.h"
#include "SpriteSource.h"
#include "Camera.h"
#include "System.h"
#include "Physics.h"
#define maxParticleNum 200

//------------------------------------------------------------------------------
// Private Constants:
//------------------------------------------------------------------------------
static const Vector2D gravityNormal = { 0.0f, -1000.0F };
static const Vector2D gravityReverse = { 0.0f, 600.0F };
//------------------------------------------------------------------------------
// Private Structures:
//------------------------------------------------------------------------------
typedef struct Emitter
{
	// The name of the game object.
	// A buffer is used to allow each game object to have a unique name.
	// The buffer is hardcoded to an arbitrary length that will be sufficient
	//	 for all CS230 assignments.  You may, instead, use dynamically-allocated
	//	 arrays for this purpose but the additional complexity is unnecessary
	//	 and it is your responsibility to ensure that the memory is successfully
	//	 allocated and deallocated in all possible situations.
	// [NOTE: When setting the name, use strcpy_s() to reduce the risk of
	//	 buffer overruns. Additionally, do NOT hardcode the number "32" when
	//	 calling this function!  Instead, use the _countof() macro to get the
	//	 size of the "name" array.]
	GameObjectPtr parent;

	Vector2D scale;

	int currentParticle;

	float speed;

	float emitRate;

	float limit;

	float emitAccumulator;

	float emitSpawnAccumulator;

	char type[64];

	Particle particles[maxParticleNum];

	SpritePtr sprite;

	TransformPtr drawTransform;

	bool hasGravity;

} Emitter;
//------------------------------------------------------------------------------
// Public Variables:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Private Variables:
//------------------------------------------------------------------------------
// 
//------------------------------------------------------------------------------
// Private Function Declarations:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------

EmitterPtr EmitterCreate(void)
{
	EmitterPtr newEmitter = calloc(1, sizeof(Emitter));

	if (newEmitter)
	{
		newEmitter->limit = maxParticleNum;
		newEmitter->sprite = SpriteCreate();
		newEmitter->drawTransform = TransformCreate();
		newEmitter->currentParticle = 0;
		return newEmitter;
	}
	else
	{
		return NULL;
	}
}

void EmitterFree(EmitterPtr* emitter)
{
	if (emitter && *emitter)
	{
		SpriteSourcePtr spriteSrc = SpritegetSpriteSource((*emitter)->sprite);
		AEGfxTextureUnload(SpriteSourceGetTexture(spriteSrc));
		AEGfxMeshFree(SpriteGetMesh((*emitter)->sprite));
		SpriteSourceFree(&spriteSrc);
		SpriteFree(&(*emitter)->sprite);
		TransformFree(&(*emitter)->drawTransform);
		free(*emitter);
		*emitter = NULL;
	}
}


void EmitterRead(EmitterPtr emitter, Stream stream, const char* emitterType)
{
	if (emitter)
	{
		if (stream)
		{
			char token[_countof(emitter->type)];
			strcpy_s(token, _countof(token), StreamReadToken(stream));
			strcpy_s(emitter->type, _countof(token), token);
		}
		else
			strcpy_s(emitter->type, _countof(emitter->type), emitterType);

		AEGfxTexture* texture = NULL;
		SpriteSourcePtr spriteSrc = NULL;
		if (!strcmp(emitter->type, "Fire"))
		{
			emitter->hasGravity = true;
			SpriteSetMesh(emitter->sprite, MeshCreateQuad(.5f, .5f, 1, 1, "particle"));
			texture = AEGfxTextureLoad("Assets/Particles/FireParticle.png");
			spriteSrc = SpriteSourceCreate(1, 1, texture);
			AE_ASSERT_MESG(texture, "Failed to create texture!!");
		}
		else if (!strcmp(emitter->type, "PlayerFire"))
		{
			emitter->hasGravity = true;
			SpriteSetMesh(emitter->sprite, MeshCreateQuad(.5f, .5f, 1, 1, "particle"));
			texture = AEGfxTextureLoad("Assets/Particles/FireParticle.png");
			spriteSrc = SpriteSourceCreate(1, 1, texture);
			AE_ASSERT_MESG(texture, "Failed to create texture!!");
		}
		else if (!strcmp(emitter->type, "Soulfire"))
		{
			emitter->hasGravity = true;
			SpriteSetMesh(emitter->sprite, MeshCreateQuad(.5f, .5f, 1, 1, "particle"));
			texture = AEGfxTextureLoad("Assets/Particles/SoulfireParticle.png");
			spriteSrc = SpriteSourceCreate(1, 1, texture);
			AE_ASSERT_MESG(texture, "Failed to create texture!!");
		}
		else if (!strcmp(emitter->type, "PlayerLightning"))
		{
			emitter->hasGravity = false;
			SpriteSetMesh(emitter->sprite, MeshCreateQuad(.5f, .5f, 1, 1, "particle"));
			texture = AEGfxTextureLoad("Assets/Particles/LightningParticle.png");
			spriteSrc = SpriteSourceCreate(1, 1, texture);
			AE_ASSERT_MESG(texture, "Failed to create texture!!");
		}
		else if (!strcmp(emitter->type, "PlayerEarth"))
		{
			emitter->hasGravity = true;
			SpriteSetMesh(emitter->sprite, MeshCreateQuad(.5f, .5f, 1, 1, "particle"));
			texture = AEGfxTextureLoad("Assets/Particles/EarthParticle.png");
			spriteSrc = SpriteSourceCreate(1, 1, texture);
			AE_ASSERT_MESG(texture, "Failed to create texture!!");
		}
		else if (!strcmp(emitter->type, "PlayerDust"))
		{
			SpriteSetMesh(emitter->sprite, MeshCreateQuad(.5f, .5f, 1, 1, "particle"));
			texture = AEGfxTextureLoad("Assets/Particles/DustParticle.png");
			spriteSrc = SpriteSourceCreate(1, 1, texture);
			AE_ASSERT_MESG(texture, "Failed to create texture!!");
		}
		else if (!strcmp(emitter->type, "Health"))
		{
			SpriteSetMesh(emitter->sprite, MeshCreateQuad(.5f, .5f, 1, 1, "particle"));
			texture = AEGfxTextureLoad("Assets/Particles/HealthParticle.png");
			spriteSrc = SpriteSourceCreate(1, 1, texture);
			AE_ASSERT_MESG(texture, "Failed to create texture!!");
		}
		else if (!strcmp(emitter->type, "Wisp"))
		{
			SpriteSetMesh(emitter->sprite, MeshCreateQuad(.5f, .5f, 1, 1, "particle"));
			texture = AEGfxTextureLoad("Assets/Particles/WispParticle.png");
			spriteSrc = SpriteSourceCreate(1, 1, texture);
			AE_ASSERT_MESG(texture, "Failed to create texture!!");
		}
		else if (!strcmp(emitter->type, "Rain"))
		{
			emitter->hasGravity = false;
			SpriteSetMesh(emitter->sprite, MeshCreateQuad(.5f, .5f, 1, 1, "particle"));
			texture = AEGfxTextureLoad("Assets/Particles/Raindrop.png");
			spriteSrc = SpriteSourceCreate(1, 1, texture);
			AE_ASSERT_MESG(texture, "Failed to create texture!!");
		}
		if (texture && spriteSrc)
			SpriteSetSpriteSource(emitter->sprite, spriteSrc);
	}
}


void ParticleEmittterUpdate(EmitterPtr emitter, float dt)
{

	if (emitter)
	{
		if (!IsPaused())
		{
			emitter->emitAccumulator += emitter->emitRate * dt;
		}

		while (emitter->emitAccumulator >= 1)
		{
			for (int i = 0; i < maxParticleNum; i++)
			{
				if (emitter->particles[i].lifetime > 0)
				{
					emitter->particles[i].lifetime -= dt;
					if (emitter->particles[i].update == NULL)
					{
						if (emitter->hasGravity)
							Vector2DScaleAdd(&emitter->particles[i].velocity, &gravityNormal, &emitter->particles[i].velocity, dt);

						Vector2DScaleAdd(&emitter->particles[i].position, &emitter->particles[i].velocity, &emitter->particles[i].position, dt);

						if (strcmp(EmmiterGetType(emitter), "Rain"))
						{
							Vector2DScale(&emitter->particles[i].scale, &emitter->particles[i].scale, .965f);
						}
					}
					else
					{
						emitter->particles[i].update(&emitter->particles[i], dt);
					}

					if (emitter->particles[i].lifetime <= 0.0f)
					{
						if (emitter->particles[i].isReusable)
						{
							emitter->particles[i].lifetime = 0.0f;
							emitter->particles[i].position = *TransformGetTranslation(GameObjectGetTransform(emitter->parent));
						}
					}
				}
			}

			--emitter->emitAccumulator;
		}
	}
}

void ParticleEmitterUpdateGravity(ParticlePtr particle, float dt)
{
	Vector2DScaleAdd(&particle->velocity, &gravityNormal, &particle->velocity, dt);
	Vector2DScaleAdd(&particle->position, &particle->velocity, &particle->position, dt);
	Vector2DScale(&particle->scale, &particle->scale, .94f);
}

void ParticleEmitterUpdateGravityAlpha(ParticlePtr particle, float dt)
{
	Vector2DScaleAdd(&particle->velocity, &gravityNormal, &particle->velocity, dt);
	Vector2DScaleAdd(&particle->position, &particle->velocity, &particle->position, dt);
	Vector2DScale(&particle->scale, &particle->scale, .985f);
	particle->tints[3] *= .90f;
}

void ParticleEmitterUpdateReverseGravity(ParticlePtr particle, float dt)
{
	Vector2DScaleAdd(&particle->velocity, &gravityReverse, &particle->velocity, dt);
	Vector2DScaleAdd(&particle->position, &particle->velocity, &particle->position, dt);
	Vector2DScale(&particle->scale, &particle->scale, .95f);
}

void ParticleEmitterUpdateDefault(ParticlePtr particle, float dt)
{
	Vector2DScaleAdd(&particle->position, &particle->velocity, &particle->position, dt);
	Vector2DScale(&particle->scale, &particle->scale, .9f);
}

void ParticleEmitterUpdateLerp(ParticlePtr particle, float dt)
{
	Vector2DScaleAdd(&particle->velocity, &gravityNormal, &particle->velocity, dt);
	Vector2D rand = { RandomRangeFloat(particle->velocity.x - 200, particle->velocity.x + 200),RandomRangeFloat(particle->velocity.y - 200, particle->velocity.y + 200) };
	Vector2DLerp(&particle->velocity, &particle->velocity, &rand, .95f);
	Vector2DScaleAdd(&particle->position, &particle->velocity, &particle->position, dt);
	Vector2DScale(&particle->scale, &particle->scale, .9f);
}

void ParticleEmitterDraw(EmitterPtr emitter, CameraPtr camera)
{
	if (emitter)
	{
		for (int i = 0; i < maxParticleNum; i++)
		{
			if ((emitter->particles[i].lifetime > 0))
			{
				ParticlePtr particle = &emitter->particles[i];
				TransformPtr trans = emitter->drawTransform;

				TransformSetTranslation(trans, &particle->position);
				TransformSetScale(trans, &particle->scale);
				TransformSetRotation(trans, particle->rotation);
				TransformPtr windowTransform = SystemGetWindowScalingTransform();
				if (camera)
				{
					CameraTransform(camera, emitter->drawTransform, windowTransform);
					SpriteDrawAdvanced(emitter->sprite, windowTransform, particle->tints[0], particle->tints[1], particle->tints[2], particle->tints[3], AE_GFX_BM_BLEND);
				}
			}
		}
	}
}

void ParticleEmittterSpawn(EmitterPtr emitter, ParticleSpawnFunctionPtr spawn, ParticleUpdateFunctionPtr update, float lifetime, float spawnRate)
{
	if (emitter)
	{
		bool spawnParticle = false;
		emitter->emitSpawnAccumulator += spawnRate;
		if (emitter->emitSpawnAccumulator >= 1)
		{
			emitter->emitSpawnAccumulator = 0;
			spawnParticle = true;
		}
		if (spawnParticle)
		{
			if (emitter->currentParticle >= maxParticleNum)
			{
				emitter->currentParticle = 0;
			}

			if (emitter->currentParticle < maxParticleNum)
			{
				for (int i = 0; i < 4; i++)
				{
					emitter->particles[emitter->currentParticle].tints[i] = 1.0f;
				}

				if (update)
				{
					emitter->particles[emitter->currentParticle].update = update;
				}

				Vector2D pos = { 0,0 };
				Vector2D vel = { 0,0 };
				Vector2D size = { 0,0 };

				TransformPtr parentTransform = GameObjectGetTransform(emitter->parent);
				Vector2D parentTranslation = {0,0};
				if (parentTransform)
				{
					parentTranslation = *TransformGetTranslation(parentTransform);
					size = *TransformGetScale(parentTransform);
				}

				PhysicsPtr physics = GameObjectGetPhysics(emitter->parent);
				Vector2D velocity = { 0,0 };
				if(physics)
					velocity = *PhysicsGetVelocity(physics);

				if (spawn)
				{
					emitter->particles[emitter->currentParticle].spawn = spawn;
					emitter->particles[emitter->currentParticle].spawn(emitter, &pos, &vel, &size, parentTranslation, velocity);
				}

				emitter->particles[emitter->currentParticle].lifetime = lifetime;
				emitter->particles[emitter->currentParticle].position.x = pos.x;
				emitter->particles[emitter->currentParticle].position.y = pos.y;
				Vector2DSet(&emitter->particles[emitter->currentParticle].velocity, vel.x, vel.y);
				Vector2DSet(&emitter->particles[emitter->currentParticle].scale, size.x, size.y);
				++emitter->currentParticle;
			}
		}
	}
}

void ParticleEmitterSpawnFollow(EmitterPtr emitter, Vector2D* pos, Vector2D* vel, Vector2D* size, Vector2D parentPos, Vector2D parentVel)
{
	emitter->particles[emitter->currentParticle].tints[1] = RandomRangeFloat(0.5f, 1.0f);
	if (emitter->parent)
	{
		*pos = parentPos;

		pos->x += 20 * (parentVel.x / parentVel.x);
		pos->y += RandomRangeFloat(-20, 20);

		emitter->particles[emitter->currentParticle].rotation = RandomRangeFloat(0, 360);

		Vector2DScale(vel, &parentVel, RandomRangeFloat(.1f, .7f));
	}
	emitter->particles[emitter->currentParticle].isReusable = true;
	emitter->emitRate = 55;
	float rand = RandomRangeFloat(20, 40);
	Vector2DSet(size, rand, rand);
}

void ParticleEmitterSpawnFollowLine(EmitterPtr emitter, Vector2D* pos, Vector2D* vel, Vector2D* size, Vector2D parentPos, Vector2D parentVel)
{
	if (emitter->parent)
	{
		*pos = parentPos;
		pos->y -= 55;

		Vector2DScale(vel, &parentVel, RandomRangeFloat(.5f, .8f));
	}
	emitter->particles[emitter->currentParticle].rotation = 0;
	emitter->particles[emitter->currentParticle].isReusable = true;
	emitter->emitRate = 300;
	float rand = RandomRangeFloat(32, 64);
	Vector2DSet(size, rand * 3.5f, rand);
}

void ParticleEmitterSpawnJet(EmitterPtr emitter, Vector2D* pos, Vector2D* vel, Vector2D* size, Vector2D parentPos, Vector2D parentVel)
{
	(parentVel);
	if (!strcmp(emitter->type, "PlayerFire"))
		emitter->particles[emitter->currentParticle].tints[1] = RandomRangeFloat(0.5f, 1.0f);
	else if (!strcmp(emitter->type, "PlayerDust"))
	{
		float rand = RandomRangeFloat(0.5f, .96f);
		emitter->particles[emitter->currentParticle].tints[0] = rand;
		emitter->particles[emitter->currentParticle].tints[1] = rand;
		emitter->particles[emitter->currentParticle].tints[2] = rand;
	}
	float rand = 0;
	if (emitter->parent)
	{
		*pos = parentPos;
		emitter->particles[emitter->currentParticle].rotation = RandomRangeFloat(0, 360);
		Vector2DFromAngleDeg(vel, RandomRangeFloat(130, 50));
		Vector2DScale(vel, vel, RandomRangeFloat(200, 450));

		if (!strcmp(emitter->type, "PlayerDust"))
		{
			Vector2DScaleAdd(vel, &parentVel, vel, -.25f);
			pos->y -= 50;
			rand = RandomRangeFloat(15, 45);
			emitter->emitRate = 45;
		}
		else
		{
			rand = RandomRangeFloat(55, 70);
			emitter->emitRate = 75;
		}
	}
	emitter->particles[emitter->currentParticle].isReusable = true;
	Vector2DSet(size, rand, rand);
}

void ParticleEmitterSpawnAttackLeft(EmitterPtr emitter, Vector2D* pos, Vector2D* vel, Vector2D* size, Vector2D parentPos, Vector2D parentVel)
{
	(parentVel);
	if (!strcmp(emitter->type, "PlayerFire"))
		emitter->particles[emitter->currentParticle].tints[1] = RandomRangeFloat(0.5f, 1.0f);
	else if (!strcmp(emitter->type, "PlayerEarth"))
	{
		float rand = RandomRangeFloat(0.5f, .96f);
		emitter->particles[emitter->currentParticle].tints[0] = rand;
		emitter->particles[emitter->currentParticle].tints[1] = rand;
		emitter->particles[emitter->currentParticle].tints[2] = rand;
	}
	float rand = 0;
	if (emitter->parent)
	{
		*pos = parentPos;
		pos->x -= size->x * .5f;
		emitter->particles[emitter->currentParticle].rotation = RandomRangeFloat(0, 360);
		Vector2DFromAngleDeg(vel, RandomRangeFloat(130, 50));
		Vector2DScale(vel, vel, RandomRangeFloat(200, 450));
		rand = RandomRangeFloat(55, 70);
		emitter->emitRate = 75;
	}
	emitter->particles[emitter->currentParticle].isReusable = true;
	Vector2DSet(size, rand, rand);
}

void ParticleEmitterSpawnAttackRight(EmitterPtr emitter, Vector2D* pos, Vector2D* vel, Vector2D* size, Vector2D parentPos, Vector2D parentVel)
{
	(parentVel);
	if (!strcmp(emitter->type, "PlayerFire"))
		emitter->particles[emitter->currentParticle].tints[1] = RandomRangeFloat(0.5f, 1.0f);
	else if (!strcmp(emitter->type, "PlayerEarth"))
	{
		float rand = RandomRangeFloat(0.5f, .96f);
		emitter->particles[emitter->currentParticle].tints[0] = rand;
		emitter->particles[emitter->currentParticle].tints[1] = rand;
		emitter->particles[emitter->currentParticle].tints[2] = rand;
	}
	float rand = 0;
	if (emitter->parent)
	{
		*pos = parentPos;
		pos->x += size->x * -.5f;
		emitter->particles[emitter->currentParticle].rotation = RandomRangeFloat(0, 360);
		Vector2DFromAngleDeg(vel, RandomRangeFloat(130, 50));
		Vector2DScale(vel, vel, RandomRangeFloat(200, 450));
		rand = RandomRangeFloat(55, 70);
		emitter->emitRate = 75;
	}
	emitter->particles[emitter->currentParticle].isReusable = true;
	Vector2DSet(size, rand, rand);
}


void ParticleEmitterSpawnExplode(EmitterPtr emitter, Vector2D* pos, Vector2D* vel, Vector2D* size, Vector2D parentPos, Vector2D parentVel)
{
	(parentVel);
	if (emitter->parent)
	{
		*pos = parentPos;

		pos->x += size->x * RandomRangeFloat(-.5f, .5f);

		emitter->particles[emitter->currentParticle].rotation = RandomRangeFloat(90, 360);
		Vector2DFromAngleDeg(vel, RandomRangeFloat(0, 360));


		if (!strcmp(emitter->type, "Fire"))
		{
			Vector2DScale(vel, vel, RandomRangeFloat(350, 550));
			vel->x += parentVel.x * .55f;
			emitter->particles[emitter->currentParticle].tints[1] = RandomRangeFloat(0.5f, 1.0f);
		}
		else if (!strcmp(emitter->type, "PlayerEarth"))
		{
			Vector2DScale(vel, vel, RandomRangeFloat(350, 550));
			vel->x += parentVel.x * -.55f;
			float rand = RandomRangeFloat(0.5f, .96f);
			emitter->particles[emitter->currentParticle].tints[0] = rand;
			emitter->particles[emitter->currentParticle].tints[1] = rand;
			emitter->particles[emitter->currentParticle].tints[2] = rand;
		}
		else
			Vector2DScale(vel, vel, RandomRangeFloat(30, 60));

		pos->x += RandomRangeFloat(-10, 10);
		pos->y += RandomRangeFloat(-10, 10);
	}
	emitter->particles[emitter->currentParticle].isReusable = true;
	emitter->emitRate = 80;
	float rand = RandomRangeFloat(35, 45);
	Vector2DSet(size, rand, rand);
}

void ParticleEmitterSpawnFloat(EmitterPtr emitter, Vector2D* pos, Vector2D* vel, Vector2D* size, Vector2D parentPos, Vector2D parentVel)
{
	(parentVel);
	emitter->particles[emitter->currentParticle].tints[1] = RandomRangeFloat(0.5f, 1.0f);
	if (emitter->parent)
	{
		*pos = parentPos;
		emitter->particles[emitter->currentParticle].rotation = RandomRangeFloat(0, 360);
		Vector2DFromAngleDeg(vel, RandomRangeFloat(130, 50));
		Vector2DScale(vel, vel, RandomRangeFloat(35, 75));
	}
	emitter->particles[emitter->currentParticle].isReusable = true;
	emitter->emitRate = 75;
	float rand = RandomRangeFloat(35, 50);
	Vector2DSet(size, rand, rand);
}

void ParticleEmitterSpawnFloatRandom(EmitterPtr emitter, Vector2D* pos, Vector2D* vel, Vector2D* size, Vector2D parentPos, Vector2D parentVel)
{
	(parentVel);
	if (!strcmp(emitter->type, "PlayerFire"))
	{
		emitter->particles[emitter->currentParticle].tints[1] = RandomRangeFloat(0.5f, 1.0f);
	}
	if (!strcmp(emitter->type, "Soulfire"))
	{
		float rand = RandomRangeFloat(0.3f, 1.0f);
		emitter->particles[emitter->currentParticle].tints[0] = rand;
		emitter->particles[emitter->currentParticle].tints[1] = rand;
	}
	if (!strcmp(emitter->type, "PlayerEarth"))
	{
		float rand = RandomRangeFloat(0.5f, 1.0f);
		emitter->particles[emitter->currentParticle].tints[0] = rand;
		emitter->particles[emitter->currentParticle].tints[1] = rand;
		emitter->particles[emitter->currentParticle].tints[2] = rand;
	}

	if (emitter->parent)
	{
		*pos = parentPos;
		pos->x += (size->x / 2.0f) * RandomRangeFloat(-.5f, .5f);
		pos->y += (size->y / 2.0f) * RandomRangeFloat(-.5f, .5f);
		emitter->particles[emitter->currentParticle].rotation = RandomRangeFloat(0, 360);
		Vector2DFromAngleDeg(vel, RandomRangeFloat(130, 50));
		Vector2DScale(vel, vel, RandomRangeFloat(35, 75));
	}
	emitter->particles[emitter->currentParticle].isReusable = true;
	emitter->emitRate = 75;
	float rand = RandomRangeFloat(35, 50);
	Vector2DSet(size, rand, rand);
}

void ParticleEmitterSpawnRain(EmitterPtr emitter, Vector2D* pos, Vector2D* vel, Vector2D* size, Vector2D parentPos, Vector2D parentVel)
{
	(parentVel);
	if (emitter->parent)
	{
		Vector2DSet(pos, RandomRangeFloat(-2000, 2000), RandomRangeFloat(300, 500));
		Vector2DSet(vel, RandomRangeFloat(-300, -300), RandomRangeFloat(-1500, -1000));
		Vector2DScale(vel, vel,1.7f);
		Vector2DAdd(pos, pos, &parentPos);
	}
	else
	{
		Vector2DSet(pos, RandomRangeFloat(-2000, 2000), RandomRangeFloat(700, 1000));
		Vector2DSet(vel, RandomRangeFloat(-300, -300), RandomRangeFloat(-1500, -1000));
	}
	emitter->particles[emitter->currentParticle].rotation = -.1f;
	emitter->particles[emitter->currentParticle].isReusable = true;
	emitter->emitRate = 50;
	emitter->particles[emitter->currentParticle].lifetime = .85f;
	Vector2DSet(size, 5, 100);
}



void EmitterSetParent(EmitterPtr emitter, GameObjectPtr parent)
{
	if (parent && emitter)
	{
		emitter->parent = parent;
	}
}

GameObjectPtr EmitterGetParent(EmitterPtr emitter)
{
	if (emitter)
	{
		return emitter->parent;
	}


	return NULL;
}

ParticlePtr EmitterGetParticles(EmitterPtr emitter)
{
	if (emitter)
	{
		return emitter->particles;
	}

	return NULL;
}

const char* EmmiterGetType(const EmitterPtr emitter)
{
	if (emitter && emitter->type)
	{
		return emitter->type;
	}
	else
		return NULL;
}


void EmitterSetScale(EmitterPtr emitter, Vector2D scale)
{
	if (emitter)
	{
		emitter->scale = scale;
	}
}

Vector2D* EmitterGetScale(EmitterPtr emitter)
{
	if (emitter)
	{
		return &emitter->scale;
	}

	return NULL;
}

void EmitterSetSpeed(EmitterPtr emitter, float speed)
{
	if (emitter)
	{
		emitter->speed = speed;
	}
}

float EmitterGetSpeed(EmitterPtr emitter)
{
	if (emitter)
	{
		return emitter->speed;
	}

	return 0;
}

void EmitterSetEmitRate(EmitterPtr emitter, float emitRate)
{
	if (emitter)
	{
		emitter->emitRate = emitRate;
	}
}

float EmitterGetEmitRate(EmitterPtr emitter)
{
	if (emitter)
	{
		return emitter->emitRate;
	}

	return 0;
}

void EmitterSetLimit(EmitterPtr emitter, float limit)
{
	if (emitter)
	{
		emitter->limit = limit;
	}
}

float EmitterGetLimit(EmitterPtr emitter)
{
	if (emitter)
	{
		return emitter->limit;
	}


	return 0;
}





//------------------------------------------------------------------------------
// Private Functions:
//------------------------------------------------------------------------------

