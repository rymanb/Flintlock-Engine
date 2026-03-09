//------------------------------------------------------------------------------
//
// File Name:	OSIntermidiary.h
// Author(s):	Ryman Barnett 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#pragma once
#include "Common.h"

#ifdef _MSC_VER
	#include "WindowsController.h"
#endif // _MSC_VER


void Initialize()
{
#ifdef _MSC_VER
	WinInit();
#endif // _MSC_VER
}

void GetSymbols(void* caller, char* fn, int* ln)
{
#ifdef _MSC_VER
	WinGetSymbols(caller, fn, ln);
#endif // _MSC_VER
}



void* PageAllignedAlloc(size_t size)
{
#ifdef _MSC_VER
	return WinPageAllignedAlloc(size);
#else
	return nullptr;
#endif // _MSC_VER
	

}

void PageAllignedFree(void* p)
{
#ifdef _MSC_VER
	WinPageAllignedFree(p);
#endif // _MSC_VER
}

void PageRelease(void* p)
{
#ifdef _MSC_VER
	WinPageRelease(p);
#endif // _MSC_VER
}