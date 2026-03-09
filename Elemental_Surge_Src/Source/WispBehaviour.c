//------------------------------------------------------------------------------
//
// Filename: WispBehaviour.c
// Authors : Cyrus Bozorgzad
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "WispBehaviour.h"
#define _USE_MATH_DEFINES
#include <math.h>
#include "Wisp.h"
#include "AEEngine.h"
#include "player.h"
#include "GameObject.h"
#include "GameObjectFactory.h"
#include "Physics.h"
#include "Transform.h"
#include "Vector2D.h"
#include "elements.h"
#include "Mesh.h"
#include "SpriteSource.h"
#include "Transform.h"
#include "Sprite.h"
#include "BulletManager.h"
#include "LightningManager.h"
#include "Bullet.h"
#include "Health.h"
#include "Mana.h"
#include "Collision.h"
#include "GameStateManager.h"
#include "GameStateDeath.h"
#include "Animation.h"
#include "ParticleEmitter.h"
#include "TileSet.h"
#include "MapManager.h"
#include "Matrix2D.h"
#include "Map.h"
#include "DialogueManager.h"
#include "Dialogue.h"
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
float offset = 0;

//------------------------------------------------------------------------------
// Private Function Declarations:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------

void WispFollowPlayer(Wisp* wisp)
{
	if (wisp)
	{
		Vector2D scale = wisp->scale;

		offset += 0.015f;
		float y_pos = 30.0f + sinf((float)M_PI * offset) * 10;
		float breath = sinf((float)M_PI * offset) * 8;
		scale.x += breath;
		scale.y += breath;
		
		if (wisp->parent)
		{
			Vector2D playerPos = *TransformGetTranslation(GameObjectGetTransform(wisp->parent));

			Vector2D wispPos = *TransformGetTranslation(GameObjectGetTransform(wisp->wispObject));
			Vector2D newPos = wispPos;
			


			if (!strcmp(GameObjectGetName(wisp->parent), "Player"))
			{

				if (GetPlayerDirection() == 1)
				{
					Vector2DSet(&newPos, playerPos.x + 50, playerPos.y + y_pos);

				}
				if (GetPlayerDirection() == 2)
				{
					Vector2DSet(&newPos, playerPos.x - 50, playerPos.y + y_pos);
				}
			}		
			else if (!strcmp(GameObjectGetName(wisp->parent), "Checkpoint"))
			{
				//Vector2D objscale = *TransformGetScale(GameObjectGetTransform(wisp->parent));

				Vector2DSet(&newPos, playerPos.x, playerPos.y + y_pos);
			}
			else
			{
				Vector2D objscale = *TransformGetScale(GameObjectGetTransform(wisp->parent));

				Vector2DSet(&newPos, playerPos.x - (objscale.x/2), playerPos.y + y_pos);
			}

			Vector2DLerp(&newPos, &wispPos, &newPos, .1f);

			TransformSetTranslation(GameObjectGetTransform(wisp->wispObject), &newPos);	
		}
		TransformSetScale(GameObjectGetTransform(wisp->wispObject), &scale);
	}
}

void WispTutorialController(Wisp* wisp, MapPtr map)
{
	if (wisp && map)
	{
		DialogueManagerPtr dialogue = MapGetDialogueManager(map);

		if (dialogue)
		{
			for (int i = 0; i < DIALOGUECOUNT; ++i)
			{
				if (dialogue->dialogue[i].state == DIALOGUESTATEVIEWING)
				{
					TextManagerUpdateText(&wisp->text, DialogueManagerGetText(dialogue, i));
					TextManagerSetTranslationToParent(&wisp->text, wisp->wispObject);
					wisp->tutorialTimer[i] -= GetDt();
				}
				else
				{

					if (wisp->tutorialTimer[i] <= 0 && dialogue->dialogue[i].state == DIALOGUESTATESEEN && wisp->review != true)
					{
						TextManagerUpdateText(&wisp->text, " ");
					}
				}
			}


			if (AEInputCheckTriggered('H') ||
				InputGetKeyHold(XINPUT_GAMEPAD_LEFT_SHOULDER))
			{
				if (!strcmp(wisp->text.content, " "))
				{
					const char* text = DialogueManagerRepeatSeenDialogue(dialogue);

					if (text)
					{
						TextManagerUpdateText(&wisp->text, text);
						wisp->review = true;
						wisp->reviewTimer = 3.0f;
					}
				}
			}

			if (wisp->reviewTimer > 0)
			{
				TextManagerSetTranslationToParent(&wisp->text, wisp->wispObject);
				wisp->reviewTimer -= GetDt();
			}

			if (wisp->reviewTimer < 0)
			{
				wisp->review = false;
				TextManagerUpdateText(&wisp->text, " ");
				wisp->reviewTimer = 0;
			}
		}
	}
}
//------------------------------------------------------------------------------
// Private Functions:
//------------------------------------------------------------------------------

