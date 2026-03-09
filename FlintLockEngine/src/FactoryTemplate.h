#pragma once
//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
//
// File Name:	FactoryTemplate.h
// Author(s):	Anthon Reid 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

//******************************************************************************//
// Includes																        //
//******************************************************************************//
#include "stdafx.h"
#include "Core.h"
#include "Module.h"
#include <functional>
#include <unordered_map>
#include <string>

//******************************************************************************//
// Definitions  														        //
//******************************************************************************//



//******************************************************************************//
// Public constants														        //
//******************************************************************************//

//******************************************************************************//
// Public structures													        //
//******************************************************************************//

template <typename T>
class FL_API FactoryTemplate
{
public:

	template <typename T>
	T Create(std::string_view component)
	{
		return mFactoryMap.at((std::string)component)();
	}

	template <typename T>
	bool Has(std::string_view component) const
	{
		auto c = mFactoryMap.find((std::string)component);
		if (c != mFactoryMap.end())
		{
			return true;
		}

		return false;
	}

	template <typename T>
	void AddCreateFunction(std::string_view component, std::function< T()> function)
	{
		mFactoryMap.emplace(component, function);
	}

	std::vector<std::string> GetNames() const
	{
		std::vector<std::string> names;
		for (auto& [name, function] : mFactoryMap)
		{
			names.push_back(name);
		}

		return names;
	}


	static std::string Name() { return "FactoryTemplate"; }

private:

	std::unordered_map<std::string, std::function<T()> > mFactoryMap{};
};

#include "FactoryTemplate.cpp"
