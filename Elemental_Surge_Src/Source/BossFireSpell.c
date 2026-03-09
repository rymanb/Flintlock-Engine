//------------------------------------------------------------------------------
//
// Filename: BossFireSpell.c
// Authors : Cyrus Bozorgzad
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "BossFireSpell.h"
#include "Boss.h"
#include "Vector2D.h"
#include "BulletManager.h"
#include "Transform.h"
#include "GameObject.h"
#include "Physics.h"
#include "player.h"
#define _USE_MATH_DEFINES
#include <math.h>
#include "Random.h"
#include "ParticleEmitter.h"

#define SPEED 700
#define LERPSPEED 0.1f
#define OFSSETSCALE 100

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

//------------------------------------------------------------------------------
// Private Function Declarations:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------



//------------------------------------------------------------------------------
// Private Functions:
//------------------------------------------------------------------------------

void CastHomingFireballs(Boss* Gabriel)
{
	if (Gabriel)
	{

	}
}

void HomingFireballSpawn(Boss* Gabriel, int num)
{
	if (Gabriel)
	{
		if (num % 2 == 0)
		{
			num = num + 1;
		}

		Vector2D pos = *TransformGetTranslation(GameObjectGetTransform(Gabriel->Object));
		Vector2D pos2 = *TransformGetTranslation(GameObjectGetTransform(GetPlayerObj()));

		Vector2D dir;
		Vector2DSub(&dir, &pos2, &pos);

		Vector2DSet(&dir, dir.x, dir.y + fabsf(2*pos2.y));

		Vector2D norm;
		Vector2DNormalize(&norm, &dir);




		Vector2D newVel;


		float scale = OFSSETSCALE;
		int bullets = 0;
		//bool top = true;
		for (int i = 0; i < MAX_BULLETS; i++)
		{
					int randDir = RandomRange(0, 5);

		switch (randDir)
		{
		case 1:
			Vector2DNormalVectorX(&norm, &norm);
			break;
		case 2:
			Vector2DNormalVectorY(&norm, &norm);
			break;
		case 3:
			Vector2DNeg(&norm, &norm);
			break;
		case 4:
			Vector2DSet(&norm, -norm.x, norm.y);
			break;
		case 5:
			Vector2DSet(&norm, norm.x, -norm.y);
			break;
		default:
			break;
		}

	
		Vector2D vel;
		Vector2DScale(&vel, &norm, SPEED);

		

		Vector2D offset;
		Vector2DNormalVectorY(&offset, &norm);

		Vector2DScale(&offset, &offset, OFSSETSCALE);

			Vector2DAdd(&newVel, &offset, &vel);

			if (bullets < num)
			{
				if (Gabriel->SoulFire.bossVar.homingTimer[i] == 0)
				{
					BulletManagerSpawn(&Gabriel->SoulFire, pos, newVel);


					scale += 100;

					Vector2DNormalVectorY(&offset, &norm);

					Vector2DScale(&offset, &offset, scale);
					PhysicsSetAcceleration(GameObjectGetPhysics(Gabriel->SoulFire.bulletList[i]), resetGravity());
					++bullets;
				}

			}
			if (bullets >= num)
			{
				break;
			}
		}
	}
}

void HomingFireballUpdate(Boss* Gabriel, float dt)
{
	if (Gabriel)
	{
		(dt);
		for (int i = 0; i < MAX_BULLETS; i++)
		{

			if (GameObjectGetAlive(Gabriel->SoulFire.bulletList[i]))
			{
				Gabriel->SoulFire.bossVar.position[i] = *TransformGetTranslation(GameObjectGetTransform(Gabriel->SoulFire.bulletList[i]));

				Vector2D dir;
				Vector2DSub(&dir, &Gabriel->SoulFire.bossVar.targetLoc[i], &Gabriel->SoulFire.bossVar.position[i]);

				Gabriel->SoulFire.bossVar.distance[i] = Vector2DDistance(&Gabriel->SoulFire.bossVar.targetLoc[i], &Gabriel->SoulFire.bossVar.position[i]);

				

				Vector2D norm;
				Vector2DNormalize(&norm, &dir);

				Gabriel->SoulFire.bossVar.velocity[i] = *PhysicsGetVelocity(GameObjectGetPhysics(Gabriel->SoulFire.bulletList[i]));

				
				Vector2DScale(&Gabriel->SoulFire.bossVar.newVelocity[i], &norm, SPEED);

				if (Gabriel->SoulFire.bossVar.homingTimer[i] > 0)
				{
					Gabriel->SoulFire.bossVar.homingTimer[i] -= GetDt();
				}
				if (Gabriel->SoulFire.bossVar.homingTimer[i] < 0)
				{
					Gabriel->SoulFire.bossVar.homingTimer[i] = 0;
					Gabriel->SoulFire.bossVar.lifetimer[i] = 1.0f;
				}


				if (Gabriel->SoulFire.bossVar.lifetimer[i] > 0)
				{
					Gabriel->SoulFire.bossVar.lifetimer[i] -= GetDt();
				}

				if (Gabriel->SoulFire.bossVar.homingTimer[i] < 0)
				{
					Gabriel->SoulFire.bossVar.lifetimer[i] = 0;
				}

				
				float modifiedLerp = LERPSPEED * (2.0f - Gabriel->SoulFire.bossVar.homingTimer[i]) * 2.0f;

				modifiedLerp = easeInOutSine(modifiedLerp);

				Gabriel->SoulFire.bossVar.motionAngle[i] = Vector2DToAngleRad(&Gabriel->SoulFire.bossVar.velocity[i]);

				if (Gabriel->SoulFire.bossVar.distance[i] > 100.0f && !GameObjectisDying(Gabriel->SoulFire.bulletList[i]))
				{
					Vector2DLerp(&Gabriel->SoulFire.bossVar.velocity[i], &Gabriel->SoulFire.bossVar.velocity[i], &Gabriel->SoulFire.bossVar.newVelocity[i], modifiedLerp);

					PhysicsSetVelocity(GameObjectGetPhysics(Gabriel->SoulFire.bulletList[i]), &Gabriel->SoulFire.bossVar.velocity[i]);
				}
				if (Gabriel->SoulFire.bossVar.distance[i] < 50.0f)
				{

					Vector2DLerp(&Gabriel->SoulFire.bossVar.velocity[i], &Gabriel->SoulFire.bossVar.velocity[i], &Gabriel->SoulFire.bossVar.velocity[i], 0.0f);

					Vector2D zero;
					Vector2DZero(&zero);

					if (Gabriel->SoulFire.bossVar.homingTimer[i] == 0)
					{
						GameObjectSetDying(Gabriel->SoulFire.bulletList[i], true);

					}

					//if (GameObjectisDying(Gabriel->SoulFire.bulletList[i]))
					//{
					//	for (int j = 0; j < MAX_BULLETS; j++)
					//	{
					//		int resolution = RandomRange(0, 10);
					//		if (!GameObjectisDying(Gabriel->SoulFire.bulletList[j]) && GameObjectGetAlive(Gabriel->SoulFire.bulletList[j]))
					//		{
					//			if (Gabriel->SoulFire.bossVar.homingTimer[j] >= 0)
					//			{
					//				switch (resolution)
					//				{
					//				case 10:
					//					Vector2DCopy(&Gabriel->SoulFire.bossVar.targetLoc[j], GetPlayerPos());
					//					break;
					//				default:
					//					break;
					//				}
					//			}
					//		}
					//	}
					//}

					PhysicsSetAcceleration(GameObjectGetPhysics(Gabriel->SoulFire.bulletList[i]), &zero);
				}

					TransformSetRotation(GameObjectGetTransform(Gabriel->SoulFire.bulletList[i]), Gabriel->SoulFire.bossVar.motionAngle[i]);
		
			}
		}
	}
}


//------------------------------------------------------------------------------
// Private Functions:
//------------------------------------------------------------------------------

float easeInOutSine(float x)
{

	return -(cosf((float)M_PI * x) - 1) / 2;

}

