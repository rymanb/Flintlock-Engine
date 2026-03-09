//----------------------------------------------------------------
//
// File Name:	CrashHandler.cpp
// Author(s):	Ryman Barnett
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "CrashHandler.h"
#ifdef _DEBUG
#include <DbgHelp.h>


#pragma comment ( lib, "dbghelp.lib" )

void MiniDump::Init()
{
	// 16k size
	unsigned long size = 16000;
	SetThreadStackGuarantee(&size);
	//SetUnhandledExceptionFilter(WriteDump);
}



inline LONG WINAPI MiniDump::WriteDump(EXCEPTION_POINTERS* pException)
{
	MiniDump::WriteToFile(pException);
	
	return EXCEPTION_CONTINUE_SEARCH;
}

void MiniDump::WriteToFile(EXCEPTION_POINTERS* pException)
{

	MINIDUMP_EXCEPTION_INFORMATION mdei;
	mdei.ThreadId = GetCurrentThreadId();
	mdei.ExceptionPointers = pException; // comes from exception
	mdei.ClientPointers = FALSE; // used when writing for a different process

	HANDLE hFile = CreateFile(L"crash.dmp", GENERIC_WRITE, FILE_SHARE_WRITE, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);

	MINIDUMP_TYPE type = MINIDUMP_TYPE(MiniDumpNormal | MiniDumpWithHandleData | MiniDumpWithTokenInformation |
		MiniDumpWithIndirectlyReferencedMemory | MiniDumpWithUnloadedModules | MiniDumpWithFullMemoryInfo | MiniDumpWithThreadInfo);
	
	MiniDumpWriteDump(GetCurrentProcess(), GetCurrentProcessId(), hFile, type, &mdei, NULL, NULL);
}
#endif


