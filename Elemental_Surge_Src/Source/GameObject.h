//------------------------------------------------------------------------------
//
// Filename: GameObject.h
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

typedef struct GameObject GameObject, *GameObjectPtr;
typedef struct Animation *AnimationPtr;
typedef struct Physics *PhysicsPtr;
typedef struct Sprite *SpritePtr;
typedef struct Transform *TransformPtr;
typedef struct CollisionRecord* CollisionRecordPtr;
typedef FILE* Stream;
typedef int Health;
typedef int Mana;
typedef enum BulletType  BulletType;
typedef struct Emitter* EmitterPtr;
typedef struct Camera* CameraPtr;
typedef enum AEGfxBlendMode AEGfxBlendMode;
typedef struct AudioController* AudioControllerPtr;
//------------------------------------------------------------------------------
// Public Consts:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Structures:
//------------------------------------------------------------------------------

// An example of the structure to be defined in GameObject.c.
#if 0
// You are free to change the contents of this structure as long as you do not
//   change the public interface declared in the header.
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

	
	// Pointer to an attached animation component.
	AnimationPtr animation;

	// Pointer to an attached physics component.
	PhysicsPtr physics;

	// Pointer to an attached sprite component.
	SpritePtr sprite;

	// Pointer to an attached transform component.
	TransformPtr transform;

} GameObject;
#endif

//------------------------------------------------------------------------------
// Public Variables:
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
GameObjectPtr GameObjectCreate(void);

// Free the memory associated with a game object, including all components.
// (Also, set the game object pointer to NULL.)
// Params:
//	 gameObject = Pointer to the game object pointer.
void GameObjectFree(GameObjectPtr * gameObject);

// Read (and construct) the components associated with a game object.
// [NOTE: See project instructions for implementation instructions.]
// Params:
//	 gameObject = Pointer to the game object.
//	 stream = Pointer to the data stream used for reading.
void GameObjectRead(GameObjectPtr gameObject, Stream stream);

// Attach a physics component to a game object.
// Params:
//	 gameObject = Pointer to the game object.
//   physics = Pointer to the physics component to be attached.
void GameObjectAddPhysics(GameObjectPtr gameObject, PhysicsPtr physics);

// Attach a sprite component to a game object.
// Params:
//	 gameObject = Pointer to the game object.
//   sprite = Pointer to the sprite component to be attached.
void GameObjectAddSprite(GameObjectPtr gameObject, SpritePtr sprite);

// Attach a transform component to a game object.
// Params:
//	 gameObject = Pointer to the game object.
//   transform = Pointer to the transform component to be attached.
void GameObjectAddTransform(GameObjectPtr gameObject, TransformPtr transform);

void GameObjectAddAudioController(GameObjectPtr gameObject, AudioControllerPtr audio);

// Set the game object's name.
// [NOTE: Verify that both pointers are valid before setting the name.]
// [NOTE: When setting the name, use strcpy_s() to reduce the risk of
//	 buffer overruns. Additionally, do NOT hardcode the number "32" when
//	 calling this function!  Instead, use the _countof() macro to get the
//	 size of the "name" array.]
// Params:
//	 gameObject = Pointer to the game object.
//	 name = Pointer to the game object's new name.
void GameObjectSetName(GameObjectPtr gameObject, const char * name);

// Get the game object's name.
// Params:
//	 gameObject = Pointer to the game object.
// Returns:
//	 If the game object pointer is valid,
//		then return a pointer to the game object's name,
//		else return NULL.
const char * GameObjectGetName(const GameObject * gameObject);

// Get the physics component attached to a game object.
// Params:
//	 gameObject = Pointer to the game object.
// Returns:
//	 If the game object pointer is valid,
//		then return a pointer to the attached physics component,
//		else return NULL.
PhysicsPtr GameObjectGetPhysics(const GameObjectPtr gameObject);

// Get the sprite component attached to a game object.
// Params:
//	 gameObject = Pointer to the game object.
// Returns:
//	 If the game object pointer is valid,
//		then return a pointer to the attached sprite component,
//		else return NULL.
SpritePtr GameObjectGetSprite(const GameObjectPtr gameObject);

// Get the transform component attached to a game object.
// Params:
//	 gameObject = Pointer to the game object.
// Returns:
//	 If the game object pointer is valid,
//		then return a pointer to the attached transform component,
//		else return NULL.
TransformPtr GameObjectGetTransform(const GameObjectPtr gameObject);

AudioControllerPtr GameObjectGetAudio(const GameObjectPtr gameObject);

// Update any components attached to the game object.
// (Hint: You will need to call PhysicsUpdate().)
// (NOTE: You must first check for a valid pointer before calling this function.)
// Params:
//	 gameObject = Pointer to the game object.
//	 dt = Change in time (in seconds) since the last game loop.
void GameObjectUpdate(GameObjectPtr gameObject, float dt);

// Draw any visible components attached to the game object.
// (Hint: You will need to call SpriteDraw(), passing the sprite and transform components.)
// (NOTE: You must first check for valid pointers before calling this function.)
// Params:
//	 gameObject = Pointer to the game object.
void GameObjectDraw(GameObjectPtr gameObject, CameraPtr camera);
void GameObjectDrawAdvanced(GameObjectPtr gameObject, CameraPtr camera, float tintR, float tintG, float tintB, float tintA, AEGfxBlendMode blendmode);
void GameObjectDrawAdvancedPro(GameObjectPtr gameObject, CameraPtr camera, float tintR, float tintG, float tintB, float tintA, AEGfxBlendMode blendmode, bool applyScaling);
void GameObjectDrawWithoutScaling(GameObjectPtr gameObject, CameraPtr camera);

// Attach an animation component to a game object.
// (NOTE: This function must set the animation component's parent pointer by
//	  calling the AnimationSetParent() function.)
// Params:
//	 gameObject = Pointer to the game object.
//   animation = Pointer to the animation component to be attached.
void GameObjectAddAnimation(GameObjectPtr gameObject, AnimationPtr animation);


// Get the animation component attached to a game object.
// Params:
//	 gameObject = Pointer to the game object.
// Returns:
//	 If the game object pointer is valid,
//		then return a pointer to the attached animation component,
//		else return NULL.
AnimationPtr GameObjectGetAnimation(const GameObjectPtr gameObject);


void GameObjectSetCollidable(GameObjectPtr gameObject, bool collidable);
bool GameObjectGetCollidable(GameObjectPtr gameObject);

void GameObjectSetAlive(GameObjectPtr gameObject, bool alive);
bool GameObjectGetAlive(GameObjectPtr gameObject);

Health GameObjectGetMaxLives(GameObjectPtr gameObject);

Health GameObjectGetLives(GameObjectPtr gameObject);
void GameObjectSetMaxLives(GameObjectPtr gameObject, int lives);
void GameObjectSetLives(GameObjectPtr gameObject);

Mana GameObjectGetMana(GameObjectPtr gameObject);
void GameObjectSetMana(GameObjectPtr gameObject);

BulletType GameObjectGetBulletType(GameObjectPtr gameobject);
void GameObjectSetBulletType(GameObjectPtr gameobject, BulletType type);

TransformPtr GameObjectGetHitbox(const GameObjectPtr gameObject);
void GameObjectAddHitbox(GameObjectPtr gameObject, TransformPtr transform);
void GameObjectCopyTransform(TransformPtr transform1, TransformPtr transform2);
void GameObjectCopyTranslation(TransformPtr transform1, TransformPtr transform2);
CollisionRecordPtr GameObjectGetCollisionRecord(GameObjectPtr gameObject);
void GameObjectSetCollisionRecord(GameObjectPtr gameObject, CollisionRecordPtr collisionRecord);
void GameObjectSetPlatformEdge(GameObjectPtr gameObject, bool input);
bool GameObjectIsPlatformEdge(GameObjectPtr gameObject);
EmitterPtr GameObjectGetParticleEmitter(const GameObjectPtr gameObject);
void GameObjectAddParticleEmitter(GameObjectPtr gameObject, EmitterPtr emitter);
void GameObjectPushBack(GameObjectPtr victim, GameObjectPtr assailant, float scale);

void GameObjectSetHitTimer(GameObjectPtr gameObj, float timer);
bool GameObjectisHit(GameObjectPtr gameObj);
void GameObjectToggleHit(GameObjectPtr gameObj, bool isHit);
float GameObjectGetHitTimer(GameObjectPtr gameObj);

void GameObjectAddHealth(GameObjectPtr gameObject, Health health);
void GameObjectUpdateMana(GameObjectPtr gameObject, int amount);

void GameObjectUpdateLives(GameObjectPtr gameObject, int amount);
bool GameObjectisDying(GameObjectPtr gameObj);
void GameObjectSetManaAdvanced(GameObjectPtr gameObject, Mana mana);
void GameObjectSetDying(GameObjectPtr gameObj, bool dying);

int GameObjectGetType(GameObjectPtr gameObj);
void GameObjectSetType(GameObjectPtr gameObj, int type);

void GameObjectSetElelementCollisionType(GameObjectPtr gameObj, int type);

int GameObjectGetElelementCollisionType(GameObjectPtr gameObj);
void GameObjectToggleInvincible(GameObjectPtr gameObj, bool invincible);
bool GameObjectisInvincible(GameObjectPtr gameObj);
//------------------------------------------------------------------------------

#ifdef __cplusplus
}                       /* End of extern "C" { */
#endif

