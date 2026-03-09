#pragma once
//------------------------------------------------------------------------------
//
// File Name:	filename.h
// Author(s):	First Name 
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
#include "IEventManager.h"
//#include "FLEvent.h"

//******************************************************************************//
// Definitions  														        //
//******************************************************************************//

//template <typename ...Args> class Action;



//******************************************************************************//
// Public constants														        //
//******************************************************************************//

//******************************************************************************//
// Public structures													        //
//******************************************************************************//
/*
template<typename ... Args>
class EventManager : IEventManager
 public:
	EventManager();
	~EventManager();

	void Init() override
	{

	}
	void Update() override
	{
		for (auto& action : mActionList)
		{
			if (action.IsActive()) 
			{
				action.Run();
			}
		}
	}

	void Shutdown() override {}

	void Add(Action<Args...>& action) override
	{
		mActionList.emplace_back(action);
	}
	void Remove(Action<Args...>& action) override
	{
		int i = 0;
		for (auto& checkAction : mActionList)
		{
			if (checkAction == action)
			{
				mActionList.erase(mActionList.begin() + i);
				break;
			}
			i++;
		}
	}

	virtual std::string_view ManagedType() { Action<Args...>::Type(); }

private:
	std::vector<Action<Args...>>mActionList;
};
*/