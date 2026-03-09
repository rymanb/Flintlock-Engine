//------------------------------------------------------------------------------
//
// Filename: DialogueManager.h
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
#include "Dialogue.h"
//------------------------------------------------------------------------------

#ifdef __cplusplus
extern "C" {
	/* Assume C declarations for C++ */
#endif

//------------------------------------------------------------------------------
// Forward References:
//------------------------------------------------------------------------------
	typedef struct Dialogue* DialoguePtr;
	typedef struct DialogueManager* DialogueManagerPtr;
	typedef struct Map* MapPtr;
	typedef FILE* Stream;
	typedef struct GameObject* GameObjectPtr;
//------------------------------------------------------------------------------
// Public Constants:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Structures:
//------------------------------------------------------------------------------
typedef struct DialogueManager
{
	const char* pathName;
	int count;
	Dialogue dialogue[DIALOGUECOUNT];
	float timer[DIALOGUECOUNT];
	int* arr;

}DialogueManager;
//------------------------------------------------------------------------------
// Public Variables:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------
	void DialogueManagerSetLocations(DialogueManagerPtr dialogueManager, MapPtr map, Vector2D mapDims);
		void DialogueManagerSetArray(DialogueManagerPtr dialogueManager, int* arr);
		void DialogueManagerRead(DialogueManagerPtr dialogueManager, MapPtr map, const char* pathName);
		DialogueManagerPtr DialogueManagerCreate(); 
		const char* DialogueManagerGetText(DialogueManagerPtr dialogueManager, int id);
		const char* DialogueManagerGetText(DialogueManagerPtr dialogueManager, int id);
		void DialogueManagerUpdate(DialogueManagerPtr dialogueManager, GameObjectPtr anchor);
		const char* DialogueManagerRepeatSeenDialogue(DialogueManagerPtr dialogueManager);
//------------------------------------------------------------------------------

#ifdef __cplusplus
}                       /* End of extern "C" { */
#endif

