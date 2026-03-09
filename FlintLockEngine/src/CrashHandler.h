//----------------------------------------------------------------
//
// File Name:	CrashHandler.h
// Author(s):	Ryman Barnett
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#include <Windows.h>
#include "Core.h"




// MiniDump Class
class FL_API MiniDump
{
public:
	static void Init();


	static LONG WINAPI WriteDump(EXCEPTION_POINTERS* pException);
	
	static void WriteToFile(EXCEPTION_POINTERS* pException);
};
