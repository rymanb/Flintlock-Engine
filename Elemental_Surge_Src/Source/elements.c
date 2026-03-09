//------------------------------------------------------------------------------
//
// Filename: elements.c
// Authors : Anthon Reid
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "AEEngine.h"
#include "elements.h"
#include "LightningManager.h"
#include "Vector2D.h"
#include "GameObjectFactory.h"
#include "SpriteSource.h"
#include "Map.h"
#include "Sprite.h"
#include "GameObject.h"
#include "Physics.h"
#include "Transform.h"
#include "player.h"
#include "Mesh.h"
#include "Collision.h"
#include "Mana.h"
#include "Enemy.h"
#include "PropManager.h"
#include "ControllerManager.h"
#include <Xinput.h>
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


typedef enum ElementIsOn {ON, OFF}Toggle;





Elements elements;
float elementTimer;




objectList props;

Toggle toggle;


//------------------------------------------------------------------------------
// Private Function Declarations:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------

//void RuneManager(MapPtr map)
//{
//	Vector2D dimensions = MapGetDimensionsTiles(map);
//	
//	for (int y = 0; y < dimensions.y; ++y)
//	{
//		for (int x = 0; x < dimensions.x; ++x)
//		{
//			int runeType = MapGetPropTypeAtXY(map, x, y);
//
//			if (runeType == FIREOBJ ||
//				runeType == EARTHOBJ ||
//				runeType == LIGHTNINGOBJ)
//			{
//				if (runeType == FIREOBJ)
//				{
//					elementLoad(FIREOBJ);
//					spawnloc[FIREOBJ] = MapTranslateArrayToWorld(map, x, y);
//				}
//				if (runeType == LIGHTNINGOBJ)
//				{
//					elementLoad(LIGHTNINGOBJ);
//					spawnloc[LIGHTNINGOBJ] = MapTranslateArrayToWorld(map, x, y);
//				}
//				if (runeType == EARTHOBJ)
//				{
//					elementLoad(EARTHOBJ);
//					spawnloc[EARTHOBJ] = MapTranslateArrayToWorld(map, x, y);
//				}
//			}
//		}
//	}
//}


void elementLoad()
{
	if (LightningElement != UNLOCKED)
	{
		LightningElement = LOCKED;
	}
	if (EarthElement != UNLOCKED)
	{
		EarthElement = LOCKED;
	}

	if (FireElement != UNLOCKED)
	{
		FireElement = LOCKED;
	}
}
// Initialize the ...
void elementInit()
{

	elements = POWERLESS;
	toggle = OFF;
	elementTimer = 0.0f;

	/*for (int i = 0; i < PROP; i++)
	{
		if (i == 0)
		{
		}
		else
		{

			Rune[i] = GameObjectFactoryBuild("Rune");
			if (Rune[i])
			{
				if (i == FIREOBJ)
				{
					GameObjectSetType(Rune[i], FIREOBJ);
					GameObjectSetAlive(Rune[i], 1);
				}

				if (i == EARTHOBJ)
				{
					GameObjectSetType(Rune[i], EARTHOBJ);
					GameObjectSetAlive(Rune[i], 1);
				}

				if (i == LIGHTNINGOBJ)
				{
					GameObjectSetType(Rune[i], LIGHTNINGOBJ);
					GameObjectSetAlive(Rune[i], 1);
				}
			}
		}
	}		*/
	//Vector2D runeLoc; Vector2DSet(&runeLoc, 569, -262);
	//TransformSetTranslation(GameObjectGetTransform(gameObj[FIREOBJ]), &runeLoc);
	//runeLoc; Vector2DSet(&runeLoc, 500, -262);
	//TransformSetTranslation(GameObjectGetTransform(gameObj[LIGHTNINGOBJ]), &runeLoc);

	//Vector2D scale; Vector2DSet(&scale, 100, 100);
	//TransformSetScale(GameObjectGetTransform(gameObj[FIREOBJ]), &scale);
	//scale; Vector2DSet(&scale, 100, 100);
	//TransformSetScale(GameObjectGetTransform(gameObj[LIGHTNINGOBJ]), &scale);

	//scale; Vector2DSet(&scale, 32, 32);
	//TransformSetScale(GameObjectGetTransform(gameObj[FIREOBJ]), &scale);
	//scale; Vector2DSet(&scale, 32, 32);
	//TransformSetScale(GameObjectGetTransform(gameObj[LIGHTNINGOBJ]), &scale);
}

void ElementsDraw()
{

}
void ElementsUnload()
{

}

void ElementShutdown()
{

}

void ElementsUpdate(Player* player, float dt)
{
	if (player->playerObject)
	{

		if (getPlayerState() != 8)
		{
			if ((AEInputCheckTriggered('1') ||
				 InputGetKeyTriggered(XINPUT_GAMEPAD_X)) && 
				 getPlayerState() != INTERACTING)
			{
				if (FireElement == UNLOCKED)
				{
					if (elements != FIRE)
					{
						toggle = OFF;

						if (toggle != ON)
						{
							elements = FIRE;
							toggle = ON;

							if (getPlayerState() == 1)
							{
								SetPlayerState(player, 0);
							}
						}

					}
					else
					{
						if (toggle == ON)
						{
							elements = POWERLESS;
							toggle = OFF;
						}
						if (getPlayerState() != 1)
						{
							SetPlayerState(player, 1);
						}
					}
					elementTimer = 0.150f;
				}
			}

			else if ((AEInputCheckTriggered('3') ||
					  InputGetKeyTriggered(XINPUT_GAMEPAD_Y)) && 
				      getPlayerState() != INTERACTING)
			{
				if (LightningElement == UNLOCKED)
				{
					if (elements != LIGHTNING)
					{
						toggle = OFF;

						if (toggle != ON)
						{
							elements = LIGHTNING;
							toggle = ON;

							if (getPlayerState() == 1)
							{
								SetPlayerState(player, 0);
							}
						}
					}
					else
					{
						if (toggle == ON)
						{
							if (elements != POWERLESS)
							{
								elements = POWERLESS;
								if (getPlayerState() != 1)
								{
									SetPlayerState(player, 1);
								}
							}
							toggle = OFF;
						}
					}

					elementTimer = 0.150f;
				}
			}

			else if ((AEInputCheckTriggered('2') ||
					  InputGetKeyTriggered(XINPUT_GAMEPAD_B)) && 
					  getPlayerState() != INTERACTING)
			{
				if (EarthElement == UNLOCKED)
				{
					if (elements != EARTH)
					{
						toggle = OFF;

						if (toggle != ON)
						{
							elements = EARTH;
							toggle = ON;

							if (getPlayerState() == 1)
							{
								SetPlayerState(player, 0);

							}
						}
					}
					else
					{
						if (toggle == ON)
						{
							if (elements != POWERLESS)
							{
								elements = POWERLESS;

								if (getPlayerState() != 1)
								{
									SetPlayerState(player, 1);
								}
							}
							toggle = OFF;
						}
					}

					elementTimer = 0.150f;
				}
			}
		}

		if (elements == POWERLESS)
		{
			lightingKill();
			toggle = OFF;
		}
		else if (elements == FIRE || 
				 elements == EARTH ||
				 elements == LIGHTNING)
		{
			toggle = ON;
		}
		if (elementTimer > 0)
		{
			elementTimer -= dt;
		}

		if (elementTimer < 0)
		{
			if (player->prevElement != player->currElement)
			{
				player->prevElement = elements;
			}
			elementTimer = 0;

		}
	}

}

float getElementTimer()
{
	return elementTimer;
}

Elements getElement()
{
	return elements;
}


void setElement(Elements element)
{
	elements = element;
}

void giveAllElements(void)
{
	FireElement = UNLOCKED;
	LightningElement = UNLOCKED;
	EarthElement = UNLOCKED;
	elements = FIRE;
}

//------------------------------------------------------------------------------
// Private Functions:
//------------------------------------------------------------------------------

