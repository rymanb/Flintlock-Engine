//------------------------------------------------------------------------------
//
// Filename: GameObjectFactory.c
// Authors : Cyrus Bozorgzad
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "GameObjectFactory.h"
#include "GameObject.h"
#include "Stream.h"
#include "Trace.h"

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

// Build a single instance of the specified game object.
// Params:
//	 filename = The name of the file to be deserialized.
// Returns:
//	 If the filename is valid
//	   then return a pointer to a new instance of the specified game object,
//	   else NULL.
GameObjectPtr GameObjectFactoryBuild(const char* filename)
{
	GameObjectPtr newGameObj = NULL;
	if (filename)
	{
		char pathName[FILENAME_MAX] = "";
		sprintf_s(pathName, _countof(pathName), "Data/objectData/%sData.txt", filename);


		FILE* stream = StreamOpen(pathName);
		TraceMessage("Opened %s for read.", pathName);
		if (stream)
		{
			char token[64];
			strcpy_s(token, 64, StreamReadToken(stream));

			if (!strncmp(token, "GameObject", _countof("GameObject")))
			{
				newGameObj = GameObjectCreate();
				GameObjectRead(newGameObj, stream);
			}
			StreamClose(&stream);
			TraceMessage("Closed %s file.", pathName);
		}
	}
	return newGameObj;
}  
//------------------------------------------------------------------------------
// Private Functions:
//------------------------------------------------------------------------------

