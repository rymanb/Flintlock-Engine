//------------------------------------------------------------------------------
//
// Filename: Particles.c
// Authors : Cyrus Bozorgzad
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "AEEngine.h"
#include "Particles.h"
#include "Mesh.h"
#include "GameObjectFactory.h"
#include "GameObject.h"
#include "Transform.h"
#include "Physics.h"
#include "SpriteSource.h"
#include "Sprite.h"
#include "ParticleEmitter.h"
#include "Camera.h"

#define RAIN 5
//--------------------------
// ----------------------------------------------------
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
GameObjectPtr rain[RAIN];
GameObjectPtr playerFire;
GameObjectPtr playerLightning;
GameObjectPtr playerEarth;
//------------------------------------------------------------------------------
// Private Function Declarations:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------

#pragma region Rain

void RainParticleInit()
{

	for (int i = 0; i < RAIN; i++)
	{
		rain[i] = GameObjectFactoryBuild("Rain");
	}
}
void RainParticleSpawn()
{
	for (int i = 0; i < RAIN; i++)
	{
		ParticleEmittterSpawn(GameObjectGetParticleEmitter(rain[i]), ParticleEmitterSpawnRain, NULL, 1.5f, .5f);
	}
}
void RainParticleUpdate(float dt)
{
	for (int i = 0; i < RAIN; i++)
	{
		GameObjectUpdate(rain[i], dt);
	}
}
void RainParticleFollowCamera(CameraPtr camera)
{
	if (camera)
	{
		Vector2D cameraloc = CameraGetLocation(camera);
			for (int i = 0; i < RAIN; i++)
			{
				TransformPtr trans = GameObjectGetTransform(rain[i]);
				TransformSetTranslation(trans, &cameraloc);
			}
	}
}
void RainParticleDraw(CameraPtr camera)
{
	for (int i = 0; i < RAIN; i++)
	{
		GameObjectDraw(rain[i], camera);
	}
}
void RainParticleFree()
{
	for (int i = 0; i < RAIN; i++)
	{
		if (rain[i])
		{
			GameObjectFree(&rain[i]);
		}
	}
}
#pragma endregion

//-------------------PLAYER FIRE----------------------

void PlayerFireInit()
{
		playerFire = GameObjectFactoryBuild("PlayerFire");
}
void PlayerFireSpawn(float num)
{
	for (int i = 0; i < num; i++)
	{
		ParticleEmittterSpawn(GameObjectGetParticleEmitter(playerFire), NULL, NULL, 1.5f, 1);
	}
}
void PlayerFireUpdate(float dt)
{
	GameObjectUpdate(playerFire, dt);
}
void PlayerFireFollowPlayer(GameObjectPtr player)
{
	if (player)
	{
		TransformPtr playerTrans = GameObjectGetTransform(player);
		Vector2D playerLoc = *TransformGetTranslation(playerTrans);
		TransformPtr trans = GameObjectGetTransform(playerFire);
		playerLoc.y -= 20;
		TransformSetTranslation(trans, &playerLoc);
	}
}
void PlayerFireDraw(CameraPtr camera)
{
		GameObjectDraw(playerFire, camera);
}
void PlayerFireFree()
{
		GameObjectFree(&playerFire);
}


GameObjectPtr ParticleCreate(const char* name)
{
	GameObjectPtr particle = GameObjectFactoryBuild(name);
	if (particle)
		return particle;
	else
		return NULL;
}

void ParticleSpawn(GameObjectPtr particle, int num, ParticleSpawnFunctionPtr spawn, ParticleUpdateFunctionPtr update, float lifetime)
{
	for (int i = 0; i < num; i++)
	{
		ParticleEmittterSpawn(GameObjectGetParticleEmitter(particle), spawn, update, lifetime, 1);
	}
}

void ParticleUpdate(GameObjectPtr particle, float dt)
{
	if(particle)
		GameObjectUpdate(particle, dt);
}

void ParticleFollowPareant(GameObjectPtr particle, GameObjectPtr parent)
{
	if (parent && particle)
	{
		TransformPtr parentTransform = GameObjectGetTransform(parent);
		Vector2D parentTranslation = *TransformGetTranslation(parentTransform);
		TransformPtr trans = GameObjectGetTransform(particle);
		TransformSetTranslation(trans, &parentTranslation);
	}
}

void ParticleDraw(GameObjectPtr particle, CameraPtr camera)
{
	if(particle && camera)
		GameObjectDraw(playerFire, camera);
}

void ParticleFree(GameObjectPtr* particle)
{
	if(*particle)
		GameObjectFree(particle);
}
//------------------------------------------------------------------------------
// Private Functions:
//------------------------------------------------------------------------------

