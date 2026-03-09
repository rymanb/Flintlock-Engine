//------------------------------------------------------------------------------
//
// Filename: Dialogue.h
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
//------------------------------------------------------------------------------

#ifdef __cplusplus
extern "C" {
	/* Assume C declarations for C++ */
#endif

//------------------------------------------------------------------------------
// Forward References:
//------------------------------------------------------------------------------
	typedef struct Dialogue* DialoguePtr;
//------------------------------------------------------------------------------
// Public Constants:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Structures:
//------------------------------------------------------------------------------
	enum DIALOGUETYPES 
	{
		DIALOGUEINVALID = -1, DIALOGUE0, DIALOGUE1, DIALOGUE2, DIALOGUE3, DIALOGUE4, DIALOGUE5, DIALOGUE6, DIALOGUE7, DIALOGUE8, DIALOGUE9, DIALOGUE10, DIALOGUE11, DIALOGUE12,
		DIALOGUE13, DIALOGUE14, DIALOGUE15, DIALOGUE16, DIALOGUE17, DIALOGUE18, DIALOGUE19, DIALOGUECOUNT
	};
	enum DIALOGUESTATES{ DIALOGUESTATEUNSEEN, DIALOGUESTATEVIEWING, DIALOGUESTATESEEN};
	typedef struct Dialogue
	{
		Vector2D location;
		char text[256];
		int state;

	}Dialogue;
//------------------------------------------------------------------------------
// Public Variables:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------

#ifdef __cplusplus
}                       /* End of extern "C" { */
#endif

