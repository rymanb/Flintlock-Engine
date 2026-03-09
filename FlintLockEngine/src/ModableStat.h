#pragma once
//------------------------------------------------------------------------------
//
// File Name:	ModableStat.h
// Author(s):	Riley Durbin
// Class: GAM 250
//
// Copyright ? 2023 DigiPen (USA) Corporation.
//
// Brief description: ModableStat is a templated class that holds a value, and
// allows you to add a modifier (currently only a multiplier). Modifiers are 
// given a name, which allows you to remove that modifier by name, and prevents 
// a stat from having more than one modifier of the same name.
//------------------------------------------------------------------------------

//******************************************************************************//
// Includes																        //
//******************************************************************************//
#include "stdafx.h"
#include "Core.h"

//******************************************************************************//
// Definitions  														        //
//******************************************************************************//
template<typename T>
class __declspec(dllexport) ModableStat
{
public:
	// Constructors and destructors
	ModableStat();
	ModableStat(T initValue);
	ModableStat(const ModableStat& other);
	~ModableStat() {};
	ModableStat& operator=(const ModableStat& other);

	// Comparison
	bool operator==(const ModableStat& other) const;

	// Add or remove modifiers
	bool AddModifier(T multiplier, std::string_view modifierName);

	void RemoveModifier(std::string_view modifierName);

	// getters
	T Value() { return mStat; }



private:
	// Stat
	T mStat;

	// Modifiers
	std::vector<std::pair<T, std::string>> mStatModifiers;

	// Note that there should be no operator= between this and it's stat's data type, so that the used must use the Add or Remove modifier functions
	ModableStat& operator=(T input) {};
};


//******************************************************************************//
// Public constants														        //
//******************************************************************************//

//******************************************************************************//
// Public structures													        //
//******************************************************************************//

#include "ModableStat.cpp"

