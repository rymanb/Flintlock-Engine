
//------------------------------------------------------------------------------
//
// File Name:	FLActionManager.h
// Author(s):	Riley Durbin
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#include "stdafx.h"
#include "Core.h"
#include "Module.h"
#include "EventManager.h"
#include "IEventManager.h"



/*

class FL_API FLActionManager : public Module
{
public:
	// Operators

	void Init()override;
	void Update()override;
	void Shutdown()override;

	template<typename ... Args>
	void Add(Action<Args...>& newAction)
	{
		EventManager<Args...>& manager = GetorCreateEventmanager<Args...>();
	}

	template<typename ... Args>
	void Remove(Args... destructing)
	{}

	template<typename ... Args>
	EventManager<Args...>& GetorCreateEventmanager()
	{
		for (auto* manager : mEventManagerList)
		{
			if (manager->ManagedType() == Action<Args...>::Type())
			{
				EventManager<Args...>* newManager = EventManager<Args...>(manager);
				return *newManager;
			}
		}
		EventManager<Args...>* newManager = new EventManager<Args...>();
		mEventManagerList.push_back(newManager);
		return *newManager;

	}


	static std::string Name() { return "ActionManager"; }
private:

	std::vector<IEventManager*>mEventManagerList;
};

*/