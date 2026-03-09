//------------------------------------------------------------------------------
//
// Filename: Particles.h
// Authors : Cyrus Bozorgzad
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

#pragma once

//------------------------------------------------------------------------------
// Include Files:
//------------------------------------------------------------------------------
#include "Vector2D.h"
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

	typedef struct Particle* ParticlePtr;
	typedef struct Emitter* EmitterPtr;

//------------------------------------------------------------------------------
// Public Constants:
//------------------------------------------------------------------------------
	typedef enum ParticleType
	{
		None = -1,
		Fire,
		Lightining,
		Rain,
		PlayerFire
	}ParticleType;
//------------------------------------------------------------------------------
// Public Structures:
//------------------------------------------------------------------------------

	typedef void(*ParticleUpdateFunctionPtr)(ParticlePtr particle, float dt);
	typedef void(*ParticleSpawnFunctionPtr)(EmitterPtr emitter, Vector2D* pos, Vector2D* vel, Vector2D* size,
								Vector2D parentPos, Vector2D parentVel);
	typedef struct ParticleGraphic
	{
		AEGfxVertexList* mesh1x1;

		AEGfxTexture* Texture;

		SpriteSourcePtr SpriteSrc;
	}Image;

	typedef struct Particle
	{
		bool isReusable;
		float lifetime;
		Vector2D position;
		float rotation;
		Vector2D scale;
		Vector2D velocity;
		ParticleType type;

		ParticleUpdateFunctionPtr update;
		ParticleSpawnFunctionPtr spawn;

		float tints[4];
		//Image particleIMG;
	}Particle;

	

//------------------------------------------------------------------------------
// Public Variables:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------

	void RainParticleInit();
	void RainParticleSpawn();
	void RainParticleUpdate(float dt);
	void RainParticleDraw(CameraPtr camera);
	void RainParticleFree();
	void RainParticleFollowCamera(CameraPtr camera);


	void PlayerFireInit();
	void PlayerFireSpawn(float num);
	void PlayerFireUpdate(float dt);
	void PlayerFireFollowPlayer(GameObjectPtr player);
	void PlayerFireDraw(CameraPtr camera);
	void PlayerFireFree();

	GameObjectPtr ParticleCreate(const char* name);
	void ParticleSpawn(GameObjectPtr particle, int num, ParticleSpawnFunctionPtr spawn, ParticleUpdateFunctionPtr update, float lifetime);
	void ParticleUpdate(GameObjectPtr particle, float dt);
	void ParticleFollowPareant(GameObjectPtr particle, GameObjectPtr parent);
	void ParticleDraw(GameObjectPtr particle, CameraPtr camera);
	void ParticleFree(GameObjectPtr* particle);
//------------------------------------------------------------------------------

#ifdef __cplusplus
}                       /* End of extern "C" { */
#endif

