//------------------------------------------------------------------------------
//
// File Name:	ModableStat.cpp
// Author(s):	Riley Durbin
// Class: GAM 250
//
// Copyright ? 2023 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

//******************************************************************************//
// Includes																        //
//******************************************************************************//
#include "stdafx.h"
#include "ModableStat.h"
#include "Trace.h"


//******************************************************************************//
// Public Variables															    //
//******************************************************************************//

//******************************************************************************//
// Function Definitions													        //
//******************************************************************************//

template<typename T>
ModableStat<T>::ModableStat()
	: mStat()
{
}

template<typename T>
ModableStat<T>::ModableStat(T initValue)
	: mStat(initValue)
{
}

template<typename T>
ModableStat<T>::ModableStat(const ModableStat& other)
{
	*this = other;
}

template<typename T>
ModableStat<T>& ModableStat<T>::operator=(const ModableStat& other)
{
	// TODO: insert return statement here
	mStat = other.mStat;

	return *this;
}

template<typename T>
bool ModableStat<T>::operator==(const ModableStat& other) const
{
	if (mStat == other.mStat)
	{
		return true;
	}

	return false;
}

// Given a modifier value and name, attempts to add to value
// Returns true if modifier was not already applied, false if it was
// Only one modifier of each name can be added
template<typename T>
bool ModableStat<T>::AddModifier(T multiplier, std::string_view modifierName)
{
	// Looks for if the modifier is already added
	int i = 0;
	for (auto modifier : mStatModifiers)
	{
		if (modifier.second == modifierName)
		{
			return false; // Returns false if modifier already applied
		}
	}
	mStat *= multiplier; // Applies modifier

	mStatModifiers.push_back(std::make_pair(multiplier, std::string(modifierName))); // Adds to modifier list

	return true;
}

// Removes a modifier of the given name, if found
template<typename T>
void ModableStat<T>::RemoveModifier(std::string_view modifierName)
{
	if (mStatModifiers.empty())
	{
		//Trace::log("Tried to remove modifer from character " + modifierName + "while modifier list empty");
		return;
	}

	int i = 0;
	for (auto modifier : mStatModifiers) // Loops through all modifiers
	{
		if (modifier.second == modifierName)
		{
			mStat /= modifier.first; // Cancels out modifier
			mStatModifiers.erase(mStatModifiers.begin() + i); // Removes from list
			return;
		}
	}

	//  If reaching here, modifier not found. Currently, shouldn't be removing a modifier that doesn't exist, so traces an error
	//Trace::log("Tried to remove modifer " + modifierName + ", but modifier not in list");
}


