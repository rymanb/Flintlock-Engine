//------------------------------------------------------------------------------
//
// File Name:	Module.h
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


//******************************************************************************//
// Class		  																//
//******************************************************************************//

class FL_API Module;

struct FL_API IEngine
{
	virtual void Add(Module* module, std::string_view name) = 0;
	virtual Module* Get(std::string_view name) const = 0;
	virtual void Init() = 0;
	virtual void Update(float dt) = 0;
	virtual void Shutdown() = 0;

	template<typename T>
	T* Get() const
	{
		return dynamic_cast<T*>(Get(T::Name()));
	}

	template<typename T, typename ... Args>
	void Add(Args&&... args)
	{
		Add(new T(std::forward<Args>(args)...), T::Name());
	}

	virtual ~IEngine() = default;
};

//! Base Module for systems
class FL_API Module
{
public:
	Module() :mParent(nullptr) {}

	virtual void Load() {};
	//! Virtual Init function
	virtual void Init() = 0;
	//! Virtual Update function
	virtual void Update() = 0;

	virtual void Unload() {};
	//! Virtual Shutdown function
	virtual void Shutdown() = 0;

	void SetParent(IEngine* engine) { mParent = engine; };

	IEngine* GetParent(void) const
	{
		return mParent;
	}

	template<typename T>
	T* Get() const
	{
		return GetParent()->Get<T>();
	}

	//! Virtual Deconstructor function
	virtual ~Module() = default;

private:
	IEngine* mParent;
};