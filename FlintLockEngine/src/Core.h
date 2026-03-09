//------------------------------------------------------------------------------
//
// File Name:	Core.h
// Author(s):	Ryman Barnett 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#pragma once
//******************************************************************************//
// This is the keywords to import and export dll classes, etc...		  		//
//******************************************************************************//
#ifdef FL_BUILD_DLL
#define FL_API __declspec(dllexport)
#else
#define FL_API __declspec(dllimport)
#endif



