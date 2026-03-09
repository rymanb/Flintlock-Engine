//------------------------------------------------------------------------------
//
// Filename: Collision.h
// Authors : Anthon Reid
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
	typedef struct GameObject GameObject, * GameObjectPtr;
	typedef struct Vector2D Vector2D;
	typedef struct Transform* TransformPtr;
	typedef struct CollisionRecord* CollisionRecordPtr;
	typedef enum CollisionType CollisionType;
	typedef enum TileType TileType;
	typedef struct Enemy Enemy;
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

bool CollisionCheck(GameObjectPtr, GameObjectPtr);

void EnvironnementCollisionResolve(GameObjectPtr Player);

void CollisionInit(GameObjectPtr);
void CollisionUpdate(GameObjectPtr);

void GetCollisionType(GameObjectPtr DynamicGameObject, GameObjectPtr StaticGameObject);
void AbilitiesCollisionResolve(GameObjectPtr GameObjectA, GameObjectPtr GameObjectB);

bool CollisionCheckRectRect(TransformPtr obj1, TransformPtr obj2);

bool CollisionCheckPointRect(TransformPtr obj1, float x, float y);
bool CollisionCheckPointRectAdvanced(GameObjectPtr obj1, Vector2D* point);

CollisionRecordPtr CollisionRecordCreate(void);

void CollisionFree(CollisionRecordPtr* collisionRecord);

CollisionType* getVerticalCollision(const CollisionRecordPtr collisionRecord);
CollisionType* getHorizontalCollision(const CollisionRecordPtr collisionRecord);


Vector2D GetOffsetVector(const CollisionRecordPtr collisionRecord);
void SetOffsetVector(const CollisionRecordPtr collisionRecord, Vector2D offsetVecor);

void SetSeparationVector(const CollisionRecordPtr collisionRecord, Vector2D separationVector);
Vector2D GetSeparationVector(const CollisionRecordPtr collisionRecord);

bool ParticleCollisionCheck(GameObjectPtr obj, Vector2D position, Vector2D scale);

TileType GetCollidingTile(CollisionRecordPtr collisionRecord);

void AbilitiesBossCollisionResolve(GameObjectPtr GameObjectA, GameObjectPtr GameObjectB);
void AbilitiesBossCollisionResolveMana(GameObjectPtr GameObjectA, GameObjectPtr GameObjectB);

bool CollisionInRange(GameObjectPtr gameObjectA, GameObjectPtr gameObjectB);
bool CollisionInDistance(GameObjectPtr gameObjectA, GameObjectPtr gameObjectB, Vector2D* translation, float distance);
bool IsPointInBox(GameObjectPtr GameObjectA, GameObjectPtr GameObjectB);


//------------------------------------------------------------------------------

#ifdef __cplusplus
}                       /* End of extern "C" { */
#endif

