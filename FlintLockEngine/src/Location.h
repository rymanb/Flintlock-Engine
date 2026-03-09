//------------------------------------------------------------------------------
//
// File Name:	ActionRecord.h
// Author(s):	Ryman Barnett 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#pragma once
#include "stdafx.h"
#include "Core.h"



struct Location
{
	char file[256] = "NA";
	unsigned long line;
	char func[256] = "NA";

	Location(std::string f, unsigned long l, std::string fn)
	{
		//file = new char[f.size() + 1];
		strcpy_s(file, 256, f.c_str());
		line = l;
		//func = new char[fn.size() + 1];
		strcpy_s(func, 256, fn.c_str());
	}

	//Location() { file = nullptr; line = 0; func = nullptr; }
};