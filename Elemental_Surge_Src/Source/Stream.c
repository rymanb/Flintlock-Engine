//------------------------------------------------------------------------------
//
// Filename: Stream.c
// Authors : Cyrus Bozorgzad
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "Stream.h"
#include "AEEngine.h"
#include "Trace.h"
#include "Vector2D.h"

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
static char tokenBuffer[256];
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Private Function Declarations:
//------------------------------------------------------------------------------
//static void replace_new_line(char* buffer);
//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------

// Initialize the ...
Stream StreamOpen(const char* filename)
{
	FILE* fp;
	errno_t error = fopen_s(&fp, filename, "rt");
	if (error)
	{
		char buffer[50];
		strerror_s(buffer, sizeof(buffer), error);
		TraceMessage("Error: StreamOpen could not open file %s; %s", filename, buffer);
	}
	else
	{
		return fp;
	}
	return NULL;
}

int StreamReadInt(Stream stream)
{
	int value;
	if (stream)
	{
		fscanf_s(stream, "%d", &value);
		return value;
	}
	return 0;
}

int StreamReadIntCommaDelim(Stream stream)
{
	int value;
	if (stream)
	{
		fscanf_s(stream, "%d,", &value);
		return value;
	}
	return 0;
}

float StreamReadFloat(Stream stream)
{
	float value;
	if (stream)
	{
		fscanf_s(stream, "%f", &value);
		return value;
	}
	return 0;
}

void StreamReadVector2D(Stream stream, Vector2D* vector)
{
	if (stream && vector)
	{
		vector->x = StreamReadFloat(stream);
		vector->y = StreamReadFloat(stream);
	}
	else
	{
		if (!stream)
			TraceMessage("Error: Stream ptr is not valid :: StreamReadVector2d()");

		if (!vector)
			TraceMessage("Error: Vector ptr is not valid :: StreamReadVector2d()");
	}
}

// Read a token (a single word) from a file.
// Suggested steps:
//	 - Set the first value in tokenBuffer to 0
//	 - If the stream was opened successfully,
//	   - Read a string ("%s") into tokenBuffer using fscanf_s()
//	 - Return tokenBuffer
// Params:
//	 stream = The file stream from which to read.
// Returns:
//	 Pointer to tokenBuffer
const char* StreamReadToken(Stream stream)
{
	*tokenBuffer = 0;
	if (stream)
	{
		fscanf_s(stream, "%s", &tokenBuffer, sizeof(tokenBuffer));
		return tokenBuffer;
	}
	return NULL;
}

const char* StreamReadLine(Stream stream)
{
	if (stream)
	{

		char temp[256];
		*temp = 0;
		while (fgets(tokenBuffer, 256, stream))
		{
			if (!strcmp(tokenBuffer, "Dialogue\n"))
			{
				break;
			}
			if (strcmp(tokenBuffer, "\n"))
			{
				strcat_s(temp, 256, tokenBuffer);
			}
		}
		strcpy_s(tokenBuffer, _countof(tokenBuffer), temp);
		return tokenBuffer;
	}
	return NULL;
}


void StreamClose(Stream* stream)
{
	if (stream)
	{
		fclose(*stream);
	}
}

// Read a single boolean value from a stream.
// (NOTE: Verify that the stream is valid first.)
// (NOTE: Use fscanf_s() to scan the input stream for an integer.)
// Params:
//	 stream = The file stream from which to read.
// Returns:
//	 If the stream was opened succesfully,
//	   then return a boolean value read from the file as an integer,
//	   else return 0.
bool StreamReadBoolean(Stream stream)
{
	bool check;
	int temp;
	if (stream)
	{
		fscanf_s(stream, "%d", &temp);
		check = temp;
	}

	return &check;
}

void StreamReadIntArray(Stream stream, int* array, int xdim, int ydim)
{
	if (stream)
	{
		int y, x;
		for (y = 0; y < ydim; y++)
		{
			for (x = 0; x < xdim; x++)
			{
				*(array + (xdim * y) + x) = StreamReadIntCommaDelim(stream);
			}
		}
	}
}

//------------------------------------------------------------------------------
// Private Functions:
//------------------------------------------------------------------------------

//
//static void replace_new_line(char* buffer)
//{
//	if (buffer)
//	{
//		*(buffer + strlen(buffer) - 1) = '\0';
//	}
//}