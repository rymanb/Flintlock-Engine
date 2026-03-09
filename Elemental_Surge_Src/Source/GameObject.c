	//------------------------------------------------------------------------------
//
// Filename: GameObject.c
// Authors : Cyrus Bozorgzad
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "GameObject.h"
#include "Stream.h"
#include "Physics.h"
#include "Transform.h"
#include "Sprite.h"
#include "Vector2D.h"
#include "Health.h"
#include "Collision.h"
#include "BulletManager.h"
#include "Mana.h"
#include "Animation.h"
#include "ParticleEmitter.h"
#include "Camera.h"
#include "AEEngine.h"
#include "LevelOverseer.h"
#include "System.h"
#include "AudioManager.h"
#include "SoundEffects.h"
#include "player.h"
//------------------------------------------------------------------------------
// Private Constants:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Private Structures:
typedef struct GameObject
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
	char name[32];

	//If true, objects will collide with this gameobject
	bool collidable;

	bool platformEdge;

	//If true, object has lives 
	bool alive;

	bool dying;

	BulletType type;
	//Pointer to the max lives of an object
	Health maxLives;

	//Pointer to the number of lives
	Health lives;

	//Pointer to Mana
	Mana mana;

	// Pointer to an attached animation component.
	AnimationPtr animation;

	// Pointer to an attached physics component.
	PhysicsPtr physics;

	// Pointer to an attached sprite component.
	SpritePtr sprite;

	// Pointer to an attached transform component.
	TransformPtr transform;

	// Pointer to an attached transform component.
	TransformPtr hitbox;

	// Pointer to an attached transform component.
	CollisionRecordPtr CollisionRecord;


	AudioControllerPtr audioSource;

	//
	EmitterPtr ParticleEmitter;

	bool hit;

	float hitTimer;

	int objectType;

	int elementCollisionType;

	bool isInvicible;

} GameObject;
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

// Dynamically allocate a new game object.
// (Hint: Use calloc() to ensure that all member variables are initialized to 0.)
// Returns:
//	 If the memory allocation was successful,
//	   then return a pointer to the allocated memory,
//	   else return NULL.
GameObjectPtr GameObjectCreate(void)
{
	GameObjectPtr newGameObj = calloc(1, sizeof(GameObject));

	if (newGameObj)
	{
		newGameObj->objectType = -1;
		return newGameObj;
	}
	else
	{
		return NULL;
	}
}

// Free the memory associated with a game object, including all components.
// (Also, set the game object pointer to NULL.)
// Params:
//	 gameObject = Pointer to the game object pointer.
void GameObjectFree(GameObjectPtr* gameObject)
{
	if (gameObject  && *gameObject)
	{
		if ((*gameObject)->physics)
			PhysicsFree(&(*gameObject)->physics);

		if ((*gameObject)->sprite)
			SpriteFree(&(*gameObject)->sprite);

		if ((*gameObject)->transform)
			TransformFree(&(*gameObject)->transform);

		if((*gameObject)->hitbox)
			TransformFree(&(*gameObject)->hitbox);

		if((*gameObject)->ParticleEmitter)
			EmitterFree(&(*gameObject)->ParticleEmitter);
		
		if((*gameObject)->CollisionRecord)
			CollisionFree(&(*gameObject)->CollisionRecord);
		
		if((*gameObject)->audioSource)
			AudioManagerFree(&(*gameObject)->audioSource);

		//if ((*gameObject)->lives)
		//	free((*gameObject)->lives);

		//if ((*gameObject)->mana)
		//	free((*gameObject)->mana);

		//if ((*gameObject)->maxLives)
		//	free((*gameObject)->maxLives);


		free(*gameObject);
		*gameObject = NULL;
	}  
}

// Read (and construct) the components associated with a game object.
// [NOTE: See project instructions for implementation instructions.]
// Params:
//	 gameObject = Pointer to the game object.
//	 stream = Pointer to the data stream used for reading.
void GameObjectRead(GameObjectPtr gameObject, Stream stream)
{
	if (gameObject && stream)
	{
		char token[_countof(gameObject->name)];
		strcpy_s(token, _countof(token), StreamReadToken(stream));
		strcpy_s(gameObject->name, _countof(token), token);

		bool loop = true;
		while (loop)
		{
			strcpy_s(token, _countof(token), StreamReadToken(stream));
			if (!strcmp(token, "Transform"))
			{
				TransformPtr newTransform = TransformCreate();
				TransformRead(newTransform, stream);
				GameObjectAddTransform(gameObject, newTransform);
			}
			if (!strcmp(token, "Hitbox"))
			{
				TransformPtr hitbox = TransformCreate();
				HitboxRead(hitbox, stream);
 				GameObjectSetCollidable(gameObject, true);
				//GameObjectCopyTransform(GameObjectGetTransform(gameObject), hitbox);
				GameObjectAddHitbox(gameObject, hitbox);

				CollisionRecordPtr collisionRecord = CollisionRecordCreate();
				GameObjectSetCollisionRecord(gameObject, collisionRecord);
			}
			if (!strcmp(token, "Physics"))
			{
				PhysicsPtr newPhysics = PhysicsCreate();
				PhysicsRead(newPhysics, stream);
				GameObjectAddPhysics(gameObject, newPhysics);
			}
			if (!strcmp(token, "Sprite"))
			{
				SpritePtr newSprite = SpriteCreate();
				SpriteRead(newSprite, stream);
				GameObjectAddSprite(gameObject, newSprite);
			}
			if (strcmp(token, "Animation") == 0)
			{
				AnimationPtr anim = AnimationCreate();
				AnimationRead(anim, stream);
				GameObjectAddAnimation(gameObject, anim);
			}
			if (strcmp(token, "Emitter") == 0)
			{
				EmitterPtr emitter = EmitterCreate();
				EmitterRead(emitter, stream, NULL);
				GameObjectAddParticleEmitter(gameObject, emitter);
			}
			if (strcmp(token, "Audio") == 0)
			{
			
				int type = StreamReadInt(stream);

				AudioControllerPtr audio = SoundEffectCreate(type);
				

				GameObjectAddAudioController(gameObject, audio);
			}
			if ((int)strlen(token) <= 0)
			{
				loop = false;
			}
		}
	}
}

// Attach a physics component to a game object.
// Params:
//	 gameObject = Pointer to the game object.
//   physics = Pointer to the physics component to be attached.
void GameObjectAddPhysics(GameObjectPtr gameObject, PhysicsPtr physics)
{
	if (gameObject && physics)
		gameObject->physics = physics;
}

// Attach a sprite component to a game object.
// Params:
//	 gameObject = Pointer to the game object.
//   sprite = Pointer to the sprite component to be attached.
void GameObjectAddSprite(GameObjectPtr gameObject, SpritePtr sprite)
{
	if (gameObject && sprite)
		gameObject->sprite = sprite;
}

// Attach a transform component to a game object.
// Params:
//	 gameObject = Pointer to the game object.
//   transform = Pointer to the transform component to be attached.
void GameObjectAddTransform(GameObjectPtr gameObject, TransformPtr transform)
{
	if (gameObject && transform)
		gameObject->transform = transform;
}

void GameObjectAddAudioController(GameObjectPtr gameObject, AudioControllerPtr audio)
{
	if (gameObject && audio)
		gameObject->audioSource = audio;
}

void GameObjectAddHitbox(GameObjectPtr gameObject, TransformPtr transform)
{
	if (gameObject && transform)
		gameObject->hitbox = transform;
}

void GameObjectAddHealth(GameObjectPtr gameObject, Health health)
{
	if (gameObject && health)
		gameObject->lives = health;
}

// Set the game object's name.
// [NOTE: Verify that both pointers are valid before setting the name.]
// [NOTE: When setting the name, use strcpy_s() to reduce the risk of
//	 buffer overruns. Additionally, do NOT hardcode the number "32" when
//	 calling this function!  Instead, use the _countof() macro to get the
//	 size of the "name" array.]
// Params:
//	 gameObject = Pointer to the game object.
//	 name = Pointer to the game object's new name.
void GameObjectSetName(GameObjectPtr gameObject, const char* name)
{
	if(gameObject && gameObject->name && name)
		strcpy_s(gameObject->name, _countof(gameObject->name), name);
}

// Get the game object's name.
// Params:
//	 gameObject = Pointer to the game object.
// Returns:
//	 If the game object pointer is valid,
//		then return a pointer to the game object's name,
//		else return NULL.
const char* GameObjectGetName(const GameObject* gameObject)
{
	if (gameObject && gameObject->name)
	{
		return gameObject->name;
	}
	else
		return NULL;
}

// Get the physics component attached to a game object.
// Params:
//	 gameObject = Pointer to the game object.
// Returns:
//	 If the game object pointer is valid,
//		then return a pointer to the attached physics component,
//		else return NULL.
PhysicsPtr GameObjectGetPhysics(const GameObjectPtr gameObject)
{
	if (gameObject && gameObject->physics)
	{
		return gameObject->physics;
	}
	else
		return NULL;
}

// Get the sprite component attached to a game object.
// Params:
//	 gameObject = Pointer to the game object.
// Returns:
//	 If the game object pointer is valid,
//		then return a pointer to the attached sprite component,
//		else return NULL.
SpritePtr GameObjectGetSprite(const GameObjectPtr gameObject)
{
	if (gameObject && gameObject->sprite)
	{
		return gameObject->sprite;
	}
	else
		return NULL;
}

// Get the transform component attached to a game object.
// Params:
//	 gameObject = Pointer to the game object.
// Returns:
//	 If the game object pointer is valid,
//		then return a pointer to the attached transform component,
//		else return NULL.
TransformPtr GameObjectGetTransform(const GameObjectPtr gameObject)
{
	if (gameObject && gameObject->transform)
	{
		return gameObject->transform;
	}
	else
		return NULL;
}


AudioControllerPtr GameObjectGetAudio(const GameObjectPtr gameObject)
{
	if (gameObject && gameObject->audioSource)
	{
		return gameObject->audioSource;
	}
	else
		return NULL;
}

TransformPtr GameObjectGetHitbox(const GameObjectPtr gameObject)
{
	if (gameObject && gameObject->hitbox)
	{
		return gameObject->hitbox;
	}
	else
		return NULL;
}

// Update any components attached to the game object.
// (Hint: You will need to call PhysicsUpdate().)
// (NOTE: You must first check for a valid pointer before calling this function.)
// Params:
//	 gameObject = Pointer to the game object.
//	 dt = Change in time (in seconds) since the last game loop.
void GameObjectUpdate(GameObjectPtr gameObject, float dt)
{
	if (gameObject) 
	{
		if (gameObject->physics && gameObject->transform)
		{
			PhysicsUpdate(gameObject->physics, gameObject->transform, dt);
		}

		if (gameObject->animation)
		{
			AnimationUpdate(gameObject->animation, dt);
		}

		if (gameObject->hitbox)
		{
			if (!strcmp(GameObjectGetName(gameObject), "Player"))
			{
				State state = getPlayerState();
				if( state != DODGING)
					GameObjectCopyTranslation(gameObject->transform, gameObject->hitbox);
			}
			else
			{
				GameObjectCopyTranslation(gameObject->transform, gameObject->hitbox);
			}
		}

		if (gameObject->ParticleEmitter)
		{
			ParticleEmittterUpdate(gameObject->ParticleEmitter, dt);
		}

		gameObject->hitTimer = AEClamp(gameObject->hitTimer - dt, 0, 10);
		if (gameObject->hitTimer <= 0)
		{
			gameObject->hit = false;
		}

		if (gameObject->dying && !gameObject->hitTimer)
		{
			GameObjectSetAlive(gameObject, false);
		}
	}
}

// Draw any visible components attached to the game object.
// (Hint: You will need to call SpriteDraw(), passing the sprite and transform components.)
// (NOTE: You must first check for valid pointers before calling this function.)
// Params:
//	 gameObject = Pointer to the game object.
void GameObjectDrawAdvancedPro(GameObjectPtr gameObject, CameraPtr camera, float tintR, float tintG, float tintB, float tintA, AEGfxBlendMode blendmode, bool applyScaling)
{
	if (gameObject)
	{
		if (gameObject->sprite && gameObject->transform)
		{
			TransformPtr windowTransform = SystemGetWindowScalingTransform();
			if (camera)
			{
				CameraTransform(camera, gameObject->transform, windowTransform);
				SpriteDrawAdvanced(gameObject->sprite, windowTransform, tintR, tintG, tintB, tintA, blendmode);
			}
			else
			{
				if (applyScaling)
				{
					SpriteDrawAdvanced(gameObject->sprite, gameObject->transform, tintR, tintG, tintB, tintA, blendmode);
				}
				else
				{
					SpriteDrawAdvancedPro(gameObject->sprite, gameObject->transform, tintR, tintG, tintB, tintA, blendmode, applyScaling);
				}
			}
		}
		if (gameObject->ParticleEmitter)
		{
			ParticleEmitterDraw(gameObject->ParticleEmitter, camera);
		}
	}
}


void GameObjectDrawAdvanced(GameObjectPtr gameObject, CameraPtr camera, float tintR, float tintG, float tintB, float tintA, AEGfxBlendMode blendmode)
{
	GameObjectDrawAdvancedPro(gameObject, camera, tintR, tintG, tintB, tintA, blendmode, true);
}

void GameObjectDraw(GameObjectPtr gameObject, CameraPtr camera)
{
	GameObjectDrawAdvanced(gameObject, camera, 1.0f, 1.0f, 1.0f, 1.0f, AE_GFX_BM_BLEND);
}

void GameObjectDrawWithoutScaling(GameObjectPtr gameObject, CameraPtr camera)
{
	GameObjectDrawAdvancedPro(gameObject, camera, 1.0f, 1.0f, 1.0f, 1.0f, AE_GFX_BM_BLEND, false);
}

bool GameObjectGetCollidable(GameObjectPtr gameObject)
{
	if (gameObject)
	{
		return gameObject->collidable;
	}
	return false;
}

void GameObjectSetCollidable(GameObjectPtr gameObject, bool collidable)
{
	if (gameObject)
	{
		gameObject->collidable = collidable;
	}
}
 
//Functions relating to gameObject->alive
bool GameObjectGetAlive(GameObjectPtr gameObject) {
	if (gameObject)
	{
		return gameObject->alive;
	}

	return false;
}

void GameObjectSetAlive(GameObjectPtr gameObject, bool alive) 
{
	if (gameObject)
	{
		gameObject->alive = alive;

		if (alive)
		{
			gameObject->dying = false;
			// TODO: REMOVE THESE TWO LINES CONVERT MAXLIVE AND LIVES TO INT (no need to alocate a pointer)
			// JUSTIN CHAMBERS
		}
	}
}
BulletType GameObjectGetBulletType(GameObjectPtr gameObject)
{
	if (gameObject)
	{
		return gameObject->type;
	}
	return 0;
}

void GameObjectSetBulletType(GameObjectPtr gameObject, BulletType type)
{
	if (gameObject && type)
	{
		gameObject->type = type;
	}
}
//Functions relating to gameObject->maxLives
Health GameObjectGetMaxLives(GameObjectPtr gameObject) {
	if (gameObject)
	{
		return gameObject->maxLives;
	}
	return 1;
}

void GameObjectSetMaxLives(GameObjectPtr gameObject, int lives) {
	if (gameObject)
	{
		setLives(&gameObject->maxLives, lives);
		//gameObject->maxLives = lives;
	}
}


void GameObjectUpdateLives(GameObjectPtr gameObject, int amount) {
	if (gameObject)
	{

		if ((gameObject->lives + amount) > gameObject->maxLives)
		{
			setLives(&gameObject->lives, gameObject->maxLives);
		}
		else
		{
			setLives(&gameObject->lives, gameObject->lives + amount);
		}
		//gameObject->maxLives = lives;
	}
}



void GameObjectUpdateMana(GameObjectPtr gameObject, int amount) {
	if (gameObject)
	{
		setManaAdvanced(&gameObject->mana, gameObject->mana + amount);
		//gameObject->maxLives = lives;
	}
}

Health GameObjectGetLives(GameObjectPtr gameObject) {
	if (gameObject)
	{
		return gameObject->lives;
	}
	return 0;
}

void GameObjectSetLives(GameObjectPtr gameObject) {
	if (gameObject)
	{
		setLives(&gameObject->lives, GameObjectGetMaxLives(gameObject));
	}
}

Mana GameObjectGetMana(GameObjectPtr gameObject) {
	if (gameObject)
	{
		return gameObject->mana;
	}
	return 0;
}

void GameObjectSetMana(GameObjectPtr gameObject) {
	if (gameObject)
	{
		setMana(&gameObject->mana);
	}
}

void GameObjectSetManaAdvanced(GameObjectPtr gameObject, Mana mana) {
	if (gameObject)
	{
		gameObject->mana = mana;
	}
}

//Copies transform data from tranform1 into transform2
void GameObjectCopyTransform(TransformPtr transform1, TransformPtr transform2)
{
	if (transform1 && transform2)
	{
		Vector2D translationCopy = *TransformGetTranslation(transform1);
		Vector2D scaleCopy = *TransformGetScale(transform1);
		float rotationCopy = TransformGetRotation(transform1);

		TransformSetTranslation(transform2, &translationCopy);
		TransformSetScale(transform2, &scaleCopy);
		TransformSetRotation(transform2, rotationCopy);
	}
}

//Copies translation data from tranform1 into transform2
void GameObjectCopyTranslation(TransformPtr transform1, TransformPtr transform2)
{
	if (transform1 && transform2)
	{
		Vector2D translationCopy = *TransformGetTranslation(transform1);
		TransformSetTranslation(transform2, &translationCopy);
	}
}

CollisionRecordPtr GameObjectGetCollisionRecord(GameObjectPtr gameObject)
{
	if (gameObject)
	{
		return gameObject->CollisionRecord;
	}

	return NULL;
}


void GameObjectSetCollisionRecord(GameObjectPtr gameObject, CollisionRecordPtr collisionRecord)
{
	if (gameObject)
	{
		gameObject->CollisionRecord = collisionRecord;
	}
}


void GameObjectAddAnimation(GameObjectPtr gameObject, AnimationPtr animation)
{
	if (gameObject && animation)
	{
		AnimationSetParent(animation, gameObject);
		gameObject->animation = animation;
	}
}


AnimationPtr GameObjectGetAnimation(const GameObjectPtr gameObject)
{
	if (gameObject)
	{
		return gameObject->animation;
	}

	return NULL;
}


void GameObjectAddParticleEmitter(GameObjectPtr gameObject, EmitterPtr emitter)
{
	if (gameObject && emitter)
	{
		EmitterSetParent(emitter, gameObject);
		gameObject->ParticleEmitter = emitter;
	}
}


EmitterPtr GameObjectGetParticleEmitter(const GameObjectPtr gameObject)
{
	if (gameObject)
	{
		return gameObject->ParticleEmitter;
	}

	return NULL;
}

void GameObjectSetPlatformEdge(GameObjectPtr gameObject, bool input)
{
	if (gameObject)
	{
		gameObject->platformEdge = input;
	}
}

bool GameObjectIsPlatformEdge(GameObjectPtr gameObject)
{
	if (gameObject)
	{
		return gameObject->platformEdge;
	}
	return false;
}

void GameObjectPushBack(GameObjectPtr victim, GameObjectPtr assailant, float scale)
{
	if (victim && assailant)
	{
		PhysicsPtr physicsV = GameObjectGetPhysics(victim);
		//PhysicsPtr physicsA = GameObjectGetPhysics(assailant);

		Vector2D velocityV = *PhysicsGetVelocity(physicsV);

		TransformPtr transformV = GameObjectGetTransform(victim);
		TransformPtr transformA = GameObjectGetTransform(assailant);

		Vector2D translationV = *TransformGetTranslation(transformV);
		Vector2D translationA = *TransformGetTranslation(transformA);

	
		Vector2D difference; 
		Vector2DSub(&difference, &translationV, &translationA);

		float force = 100;
		if (difference.x >= 0)
		{
			Vector2DSet(&velocityV, force * scale, force * scale);
		}
		else
		{
			Vector2DSet(&velocityV, -force * scale, force * scale);
		}

		PhysicsSetVelocity(physicsV, &velocityV);
	}
}

void GameObjectToggleHit(GameObjectPtr gameObj, bool isHit)
{
	if (gameObj)
	{
		gameObj->hit = isHit;
	}
}

bool GameObjectisHit(GameObjectPtr gameObj)
{
	if (gameObj)
	{
		return gameObj->hit;
	}
	else
	{
		return false;
	}
}

void GameObjectSetHitTimer(GameObjectPtr gameObj, float timer)
{
	if (gameObj)
	{
		gameObj->hit = true;
		gameObj->hitTimer = timer;
	}
}

float GameObjectGetHitTimer(GameObjectPtr gameObj)
{
	if (gameObj)
	{
		return gameObj->hitTimer;
	}
	else
	{
		return 0;
	}
}

void GameObjectSetDying(GameObjectPtr gameObj, bool dying)
{
	if (gameObj)
	{
		gameObj->dying = dying;
	}
}

bool GameObjectisDying(GameObjectPtr gameObj)
{
	if (gameObj)
	{
		return gameObj->dying;
	}
	return true;
}

void GameObjectSetType(GameObjectPtr gameObj, int type)
{
	if (gameObj)
	{
		gameObj->type = type;
	}
}

int GameObjectGetType(GameObjectPtr gameObj)
{
	if (gameObj)
	{
		return gameObj->type;
	}
	return -1;
}

int GameObjectGetElelementCollisionType(GameObjectPtr gameObj)
{
	if (gameObj)
	{
		return gameObj->elementCollisionType;
	}
	return -1;
}

void GameObjectSetElelementCollisionType(GameObjectPtr gameObj, int type)
{
	if (gameObj)
	{
		gameObj->elementCollisionType = type;
	}
}


void GameObjectToggleInvincible(GameObjectPtr gameObj, bool invincible)
{
	if (gameObj)
	{
		gameObj->isInvicible = invincible;
	}
}

bool GameObjectisInvincible(GameObjectPtr gameObj)
{
	if (gameObj)
	{
		return gameObj->isInvicible;
	}
	else
	{
		return false;
	}
}



//------------------------------------------------------------------------------
// Private Functions:
//------------------------------------------------------------------------------

