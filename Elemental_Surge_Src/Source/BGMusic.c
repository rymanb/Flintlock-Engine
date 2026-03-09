//------------------------------------------------------------------------------
//
// Filename: BGMusic.c
// Authors : Cyrus Bozorgzad
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "BGMusic.h"
#include "AudioManager.h"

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

// Initialize the ...
void BGMusicInit(AudioControllerPtr* audio, const char* current, const char* next)
{
	if (!*audio)
	{
		*audio = AudioManagerCreate();

		if (next != NULL)
		{
			AudioManagerCreateNextSound(*audio);
		}
	}

	if (*audio)
	{
		if (current != NULL)
		{
			char pathName[FILENAME_MAX] = "";

			sprintf_s(pathName, _countof(pathName), "Assets/Music/BGM/%sMusic.mp3", current);

			AudioManagerSetSound(*audio, pathName, BGM);
		}

		if (next != NULL)
		{
			char pathName[FILENAME_MAX] = "";

			sprintf_s(pathName, _countof(pathName), "Assets/Music/BGM/%sMusic.mp3", next);

			AudioManagerSetSound(*audio, pathName, BGM);
		}

	}
}

// Update the ...
// Params:
//	 dt = Change in time (in seconds) since the last game loop.
void BGMusicUpdate(float dt)
{
	(dt);
}

// Shutdown the ...
void BGMusicShutdown()
{
}

//------------------------------------------------------------------------------
// Private Functions:
//------------------------------------------------------------------------------

