//------------------------------------------------------------------------------
//
// Filename: Enemy_Goomba.c
// Authors : Ruby Knickerbocker
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "Enemy_Goomba.h"
#include "AEEngine.h"
#include "Enemy.h"
#include "Mesh.h"
#include "SpriteSource.h"
#include "Vector2D.h"
#include "Transform.h"
#include "GameObject.h"
#include "GameObjectFactory.h"
#include "Sprite.h"
#include "Physics.h"
#include "Collision.h"

//------------------------------------------------------------------------------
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

static const float goombaVelocity = 350.0f;

//------------------------------------------------------------------------------
// Private Function Declarations:
//------------------------------------------------------------------------------

void Enemy_GoombaMovementController(Enemy* goomba);

//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------

void Enemy_GoombaCreate(Enemy* goomba) {
	UNREFERENCED_PARAMETER(goomba);
	//goomba->texture = AEGfxTextureLoad("./Assets/enemy/Goomba.png");
	//goomba->vertexList = MeshCreateQuad(0.5, 0.5, 1.0, 1.0, "1x1Mesh");
	//goomba->spriteSrc = SpriteSourceCreate(1, 1, goomba->texture);
	
}

// Initialize the ...
void Enemy_GoombaInit(Enemy* goomba) {

	if (!goomba->enemyObject)
	{
		goomba->enemyObject = GameObjectFactoryBuild("Goomba");
	}

	//GameObjectSetCollidable(goomba->enemyObject, true);
	//SpritePtr goombaSpr = GameObjectGetSprite(goomba->enemyObject);
	//SpriteSetSpriteSource(goombaSpr, goomba->spriteSrc);
	//SpriteSetMesh(goombaSpr, goomba->vertexList);
	//SpriteSetFrame(goombaSpr, 0);

	//GameObjectSetDying(goomba->enemyObject, TRUE);
	
}

// Update the ...
// Params:
//	 dt = Change in time (in seconds) since the last game loop.
void Enemy_GoombaUpdate(Enemy* goomba, float dt)
{
	UNREFERENCED_PARAMETER(dt);
	Enemy_GoombaMovementController(goomba);
	
}

// Shutdown the ...
void Enemy_GoombaShutdown()
{
}

//------------------------------------------------------------------------------
// Private Functions:
//------------------------------------------------------------------------------

void Enemy_GoombaMovementController(Enemy* goomba) {

	if (goomba->enemyObject)
	{

		if (GameObjectGetAlive(goomba->enemyObject))
		{
			PhysicsPtr physics = GameObjectGetPhysics(goomba->enemyObject);
			Vector2D velocity = *PhysicsGetVelocity(physics);
			CollisionRecordPtr collision = GameObjectGetCollisionRecord(goomba->enemyObject);


			if (getVerticalCollision(collision)) {

				if (velocity.x == 0) {

					velocity.x = goombaVelocity;
				}
			
				if (getHorizontalCollision(collision)) {

						velocity.x = -goombaVelocity;
				}
				
				PhysicsSetVelocity(physics, &velocity);
			}

		}
	}
}