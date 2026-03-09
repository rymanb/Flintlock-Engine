//------------------------------------------------------------------------------
//
// File Name:	Random.cpp
// Author(s):	Anthon Reid 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#include "stdafx.h"
#include "Random.h"
#include "time.h"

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


// Initialize the random number generator (RNG).
// You may use the example code from
//	 https://docs.microsoft.com/en-us/cpp/c-runtime-library/reference/rand.
// However, if you do so, then you must cite this source within the .cppfile.
void Random::RandomInit()
{
	//random seed based on time
	srand((unsigned)time(0));
}

// Generate a random number in the interval [rangeMin, rangeMax] (inclusive).
// You may use the example code from
//	 https://docs.microsoft.com/en-us/cpp/c-runtime-library/reference/rand.
// However, if you do so, then you must cite this source within the .cppfile.
// Params:
//	 rangeMin = The lowest possible number generated.
//	 rangeMax = The highest possible number generated.
// Returns:
//   A random number in the interval [rangeMin, rangeMax].
int Random::RangeInt(int rangeMin, int rangeMax)
{
	return (rand() % (rangeMax - rangeMin + 1) + rangeMin);
}

// Generate a random floating-point number in the interval [rangeMin, rangeMax] (inclusive).
// Params:
//	 rangeMin = The lowest possible number generated.
//	 rangeMax = The highest possible number generated.
float Random::RangeFloat(float rangeMin, float rangeMax)
{
	// code from MS Documentation https://docs.microsoft.com/en-us/cpp/c-runtime-library/reference/rand
	return ((float)rand() / RAND_MAX) * (rangeMax - rangeMin) + rangeMin;
}

//------------------------------------------------------------------------------
// Private Functions:
//------------------------------------------------------------------------------

