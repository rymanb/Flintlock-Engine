//------------------------------------------------------------------------------
//
// Filename: ParticleEmitter.h
// Authors : Cyrus Bozorgzad
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

#pragma once

//------------------------------------------------------------------------------
// Include Files:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------

#ifdef __cplusplus
extern "C" {
	/* Assume C declarations for C++ */
#endif

//------------------------------------------------------------------------------
// Forward References:
//------------------------------------------------------------------------------
	typedef struct Emitter* EmitterPtr;
	typedef struct GameObject GameObject, * GameObjectPtr;
	typedef FILE* Stream;
	typedef struct Particle* ParticlePtr;
	typedef void(*ParticleUpdateFunctionPtr)(ParticlePtr particle, float dt);
	typedef struct Vector2D Vector2D;
	typedef void(*ParticleSpawnFunctionPtr)(EmitterPtr emitter, Vector2D* pos, Vector2D* vel, Vector2D* size,
		Vector2D parentPos, Vector2D parentVel);


	typedef struct AEGfxVertexList AEGfxVertexList;
	typedef struct AEGfxTexture AEGfxTexture;
	typedef struct AEGfxTexture* AEGfxTexturePtr;
	typedef struct Vector2D Vector2D;
	typedef struct Camera* CameraPtr;
//------------------------------------------------------------------------------
// Public Constants:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Structures:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Variables:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------

	EmitterPtr EmitterCreate(void);
	void EmitterFree(EmitterPtr* emitter);

	void EmitterRead(EmitterPtr emitter, Stream stream, const char* emitterType);
	void EmitterSetParent(EmitterPtr emitter, GameObjectPtr parent);
	ParticlePtr EmitterGetParticles(EmitterPtr emitter);
	const char* EmmiterGetType(const EmitterPtr emitter);

	float EmitterGetLimit(EmitterPtr emiiter);
	void EmitterSetLimit(EmitterPtr emiiter, float limit);
	float EmitterGetEmitRate(EmitterPtr emiiter);
	void EmitterSetEmitRate(EmitterPtr emiiter, float emitRate);
	float EmitterGetSpeed(EmitterPtr emiiter);
	void EmitterSetSpeed(EmitterPtr emiiter, float speed);
	Vector2D* EmitterGetScale(EmitterPtr emiiter);
	void EmitterSetScale(EmitterPtr emiiter, Vector2D scale);


	void ParticleEmittterSpawn(EmitterPtr emitter, ParticleSpawnFunctionPtr spawn, ParticleUpdateFunctionPtr update, float lifetime, float spawnRate);
	void ParticleEmitterDraw(EmitterPtr emitter, CameraPtr camera);
	void ParticleEmittterUpdate(EmitterPtr emitter, float dt);


	void ParticleEmitterSpawnRain(EmitterPtr emitter, Vector2D* pos, Vector2D* vel, Vector2D* size, Vector2D parentPos, Vector2D parentVel);
	void ParticleEmitterSpawnJet(EmitterPtr emitter, Vector2D* pos, Vector2D* vel, Vector2D* size, Vector2D parentPos, Vector2D parentVel);
	void ParticleEmitterSpawnAttackRight(EmitterPtr emitter, Vector2D* pos, Vector2D* vel, Vector2D* size, Vector2D parentPos, Vector2D parentVel);
	void ParticleEmitterSpawnAttackLeft(EmitterPtr emitter, Vector2D* pos, Vector2D* vel, Vector2D* size, Vector2D parentPos, Vector2D parentVel);
	void ParticleEmitterSpawnFollowLine(EmitterPtr emitter, Vector2D* pos, Vector2D* vel, Vector2D* size, Vector2D parentPos, Vector2D parentVel);
	void ParticleEmitterSpawnFollow(EmitterPtr emitter, Vector2D* pos, Vector2D* vel, Vector2D* size, Vector2D parentPos, Vector2D parentVel);
	void ParticleEmitterSpawnFloat(EmitterPtr emitter, Vector2D* pos, Vector2D* vel, Vector2D* size, Vector2D parentPos, Vector2D parentVel);
	void ParticleEmitterSpawnExplode(EmitterPtr emitter, Vector2D* pos, Vector2D* vel, Vector2D* size, Vector2D parentPos, Vector2D parentVel);
	void ParticleEmitterSpawnFloatRandom(EmitterPtr emitter, Vector2D* pos, Vector2D* vel, Vector2D* size, Vector2D parentPos, Vector2D parentVel);

	void ParticleEmitterUpdateReverseGravity(ParticlePtr particle, float dt);
	void ParticleEmitterUpdateGravity(ParticlePtr particle, float dt);
	void ParticleEmitterUpdateGravityAlpha(ParticlePtr particle, float dt);
	void ParticleEmitterUpdateDefault(ParticlePtr particle, float dt);
	void ParticleEmitterUpdateLerp(ParticlePtr particle, float dt);



//------------------------------------------------------------------------------

#ifdef __cplusplus
}                       /* End of extern "C" { */
#endif

