//------------------------------------------------------------------------------
//
// File Name:	Stream.h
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
#include "sstream"
#include <fstream>
#include "Core.h"

//******************************************************************************//
// Class	  																	//
//******************************************************************************//

//! Stream for handeling files
class __declspec(dllexport) Stream
{
public:
	//! Get file stream
	/*!
		\return file pointer
	*/
	std::fstream* File()
	{
		return mFile;
	}

	//! Open file constructor
	/*!
		\param filename file to open
	*/
	explicit Stream(std::string filename) : mFile(new std::fstream)
	{
		mFile->open(filename, std::fstream::in | std::fstream::out );
	}

	//! default constructor
	Stream() : mFile(nullptr) {}

	//! Open with file name
	/*!
		\param filename file path to open
	*/
	// default read only
	void Open(const std::string& filename, std::ios_base::openmode mode = std::ios_base::in)
	{
		mFile = new std::fstream;
		mFile->open(filename, mode);
	}


	void OpenTruc(const std::string& filename)
	{
		mFile = new std::fstream;
		mFile->open(filename, std::fstream::out | std::fstream::trunc);
	}

	//! Close file
	void Close()
	{
		mFile->close();
	}

	//! Read Integer from stream
	/*!
		\return integer read from stream
	*/
	int ReadInt()
	{
		int readData; //to store read data

		if (mFile->is_open())
		{
			*mFile >> readData;

			return readData;
		}

		return 0;
	}

	//! Read Bool from stream
	/*!
		\return boolean read from stream
	*/
	bool ReadBoolean()
	{
		bool readData; //to store read data

		if (mFile->is_open())
		{
			*mFile >> readData;

			return readData;
		}

		return false;
	}

	//! Read Float from stream
	/*!
		\return float read from stream
	*/
	float ReadFloat()
	{
		float readData; //to store read data

		if (mFile->is_open())
		{
			*mFile >> readData;

			return readData;
		}

		return 0.0f;
	}

	//! Read String from stream
	/*!
		\return string read from stream
	*/
	std::string ReadToken()
	{
		std::string readData; //to store read data

		if (mFile->is_open())
		{
			*mFile >> readData;

			return readData;
		}

		return "";
	}

	//! Write String to stream
	/*!
		\param string string to write to file
		\return true if succeded, false if failed
	*/
	bool WriteToken(const std::string& string)
	{
		*mFile << string;

		return true;
	}

	//! Read Hexadecimal from stream
	/*!
		\return hex read from file
	*/
	unsigned ReadHex()
	{
		unsigned readData; //to store read data

		if (mFile->is_open())
		{
			std::string str = ReadToken();
			std::stringstream ss;
			ss << std::hex << str;
			ss >> readData;

			return readData;
		}

		return 0;
	}

	//! Read Integer from stream
	int operator>>(int& out)
	{
		out = ReadInt();

		return out;
	}

	//! Read float from stream
	float operator>>(float& out)
	{
		out = ReadFloat();

		return out;
	}

	//! Read Boolean from stream
	bool operator>>(bool& out)
	{
		out = ReadBoolean();

		return out;
	}

	//! Read String from stream
	std::string operator>>(std::string& out)
	{
		out = ReadToken();

		return out;
	}

	//! Write string to stream
	bool operator<<(const std::string& in)
	{
		bool result = WriteToken(in);

		return result;
	}

	//! Read Hexadecimal from stream
	unsigned operator>>(unsigned& out)
	{
		out = ReadHex();

		return out;
	}


private:
	std::fstream* mFile; //! File stream
};
