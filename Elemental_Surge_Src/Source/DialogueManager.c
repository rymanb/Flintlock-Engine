//------------------------------------------------------------------------------
//
// Filename: DialogueManager.c
// Authors : Cyrus Bozorgzad
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "DialogueManager.h"
#include "Dialogue.h"
#include <AEEngine.h>
#include "Vector2D.h"
#include <math.h>
#include "MapManager.h"
#include "Stream.h"
#include "Map.h"
#include "Collision.h"
#include "player.h"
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
int count = 0;
//------------------------------------------------------------------------------
// Private Function Declarations:
//------------------------------------------------------------------------------
int GetDialogueManagerSeenCount(DialogueManagerPtr dialogueManager);
//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------

DialogueManagerPtr DialogueManagerCreate()
{
	DialogueManagerPtr newDialogueManager = calloc(1, sizeof(DialogueManager));
	if (newDialogueManager)
	{
		return newDialogueManager;
	}
	else
	{
		return NULL;
	}
}

void DialogueManagerRead(DialogueManagerPtr dialogueManager, MapPtr map,  const char* pathName)
{
	if (dialogueManager)
	{
		Stream stream = StreamOpen(pathName);
		if (stream)
		{
			int dialogueNum = MapGetDialogueNum(map);
			int i = 0;
			char token[FILENAME_MAX] = "";
			strcpy_s(token, FILENAME_MAX, StreamReadToken(stream));
			while (!strcmp(token, "Dialogue"))
			{
				int num = StreamReadInt(stream);

				if (i > dialogueNum )
				{
					break;
				}
				if (num>=0)
				{
					char dialogue[_countof(dialogueManager->dialogue[num].text)];
					strcpy_s(dialogue, _countof(dialogue), StreamReadLine(stream));
					strcpy_s(dialogueManager->dialogue[num].text, _countof(dialogue), dialogue);
					dialogueManager->dialogue[num].state = DIALOGUESTATEUNSEEN;
				}
				else
				{
					break;
				}
		
				//strcpy_s(token, FILENAME_MAX, StreamReadToken(stream));
				++i;
			}


			StreamClose(&stream);
		}
	}
}

void DialogueFreeAll(DialoguePtr* dialogue)
{
	if (*dialogue)
	{

		free(*dialogue);
		dialogue = NULL;
	}
}

void DialogueManagerSetArray(DialogueManagerPtr dialogueManager, int* array)
{
	if (dialogueManager && array)
	{
		dialogueManager->arr = array;
	}
}

void DialogueManagerSetLocations(DialogueManagerPtr dialogueManager, MapPtr map, Vector2D mapDims)
{
	if (dialogueManager->arr)
	{
		int y, x;
		for (y = 0; y < (int)mapDims.y; y++)
		{
			for (x = 0; x < (int)mapDims.x; x++)
			{
				int value = *(dialogueManager->arr + ((int)mapDims.x * y) + x);
				if (value != DIALOGUEINVALID)
				{
					dialogueManager->dialogue[value].location = MapTranslateArrayToWorld(map, x, y);
				}
			}
		}
	}
}

void DialogueManagerUpdate(DialogueManagerPtr dialogueManager, GameObjectPtr anchor)
{
	if (dialogueManager && anchor)
	{
		for (unsigned int i = 0; i < DIALOGUECOUNT; ++i)
		{
			if (CollisionInDistance(anchor, NULL, &dialogueManager->dialogue[i].location, 400.0f))
			{

				if (i == 0)
				{
					if (dialogueManager->dialogue[i].state == DIALOGUESTATEUNSEEN)
					{
						dialogueManager->dialogue[i].state = DIALOGUESTATEVIEWING;
						//dialogueManager->timer[i] = 3.0f;
					}					
				}
				else
				{
					Dialogue* previousDiaglogue = &dialogueManager->dialogue[i - 1];
					if (dialogueManager->dialogue[i].state == DIALOGUESTATEUNSEEN && previousDiaglogue->state == DIALOGUESTATESEEN)
					{
						dialogueManager->dialogue[i].state = DIALOGUESTATEVIEWING;
						dialogueManager->timer[i] = 3.0f;
					}
				}

				if (dialogueManager->dialogue[i].state == DIALOGUESTATEVIEWING)
				{
					if (dialogueManager->timer[i] > 0)
					{
						dialogueManager->timer[i] -= GetDt();
					}

					if (dialogueManager->timer[i] < 0)
					{
						dialogueManager->dialogue[i].state = DIALOGUESTATESEEN;
						dialogueManager->timer[i] -= 0;
					}
				}

			}
			else if (dialogueManager->dialogue[i].state == DIALOGUESTATEVIEWING)
			{
				dialogueManager->dialogue[i].state = DIALOGUESTATESEEN;
			}
		}
	}
}

const char* DialogueManagerGetText(DialogueManagerPtr dialogueManager, int id)
{
	if (dialogueManager)
	{
		if (dialogueManager->dialogue[id].state == DIALOGUESTATEVIEWING)
		{
			return dialogueManager->dialogue[id].text;
		}
	}

	return NULL;
}

const char* DialogueManagerRepeatSeenDialogue(DialogueManagerPtr dialogueManager)
{
	if (dialogueManager)
	{
		if (!count)
		{
			count = GetDialogueManagerSeenCount(dialogueManager);
		}

		if (count > 0)
		{
			--count;

			return dialogueManager->dialogue[count].text;
		}

	}

	return NULL;
}

//------------------------------------------------------------------------------
// Private Functions:
//------------------------------------------------------------------------------

int GetDialogueManagerSeenCount(DialogueManagerPtr dialogueManager)
{
	if (dialogueManager)
	{
		int c = 0;

		for (unsigned int i = 0; i < DIALOGUECOUNT; ++i)
		{
			if (dialogueManager->dialogue[i].state == DIALOGUESTATESEEN)
			{
				++c;
			}
		}

		return c;
	}

	return 0;
}