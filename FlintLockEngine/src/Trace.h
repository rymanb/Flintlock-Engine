//------------------------------------------------------------------------------
//
// File Name:	Vector.h
// Author(s):	Ryman Barnett 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#pragma once
//******************************************************************************//
// Include		  																//
//******************************************************************************//
#include "stdafx.h"
#include "Core.h"
#include "Stream.h"

//******************************************************************************//
// Class		  																//
//******************************************************************************//

//! Trace log
class FL_API Trace
{
public:

	static Trace& Instance()
	{
		static Trace instance;
		return instance;
	}

	//! Initialize Trace log
	static void Init()
	{

		if (trace == nullptr)
		{
			trace = new Stream;
		}
		// Open/Create file
#ifndef _RELEASE
		trace->OpenTruc("Trace.log");
#endif
		//if (trace != nullptr)
		//{
		//	Trace::log("Trace Initialized"); // Log Successful Initialization
		//}

	}

	//! Log message to file (Automatic Insertion)
	/*!
		\param str string to log to file
	*/
	static void log(const std::string& str)
	{
#ifdef _DEBUG
		*trace << str;
		std::string nl = "\n";
		*trace << nl;
#else
		std::cout << str << std::endl;
		//trace->WriteToken(str);
#endif
	}

	//! Return trace file for manual stream insertion
	static std::optional<Stream> log()
	{
		return *trace;
	}

	//! Close Trace File
	static void Shutdown()
	{
#ifndef _RELEASE
		trace->Close();
#endif
	}

private:
	Trace() = default; //! Trace system instance

	static Stream* trace; //! Trace File
};
