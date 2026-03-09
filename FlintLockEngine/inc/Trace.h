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
		trace->Open("Trace.txt");
		if (trace != nullptr)
		{
			Trace::log("Trace Initialized"); // Log Successful Initialization
		}
	}

	//! Log message to file (Automatic Insertion)
	/*!
		\param str string to log to file
	*/
	static void log(const std::string& str)
	{
		*trace << str;
		std::string nl = "\n";
		*trace << nl;
	}

	//! Return trace file for manual stream insertion
	static Stream log()
	{
		return *trace;
	}

	//! Close Trace File
	static void Shutdown()
	{
		trace->Close();
	}

private:
	Trace() = default; //! Trace system instance

	static Stream* trace; //! Trace File
};
