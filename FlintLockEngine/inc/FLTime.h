#pragma once

//******************************************************************************//
// Include		  																//
//******************************************************************************//
#include "stdafx.h"
#include "Core.h"
#include "SingletonExample.h"
#include <stb/stb_image.h>
//******************************************************************************//
// Class		  																//
//******************************************************************************//

//! Wrapper class for delta time
class FL_API Time
{
public:
	//! Get delta time
	/*!
		\return delta time
	*/
	static float DeltaTime() { return dt; }

	//! Initialize class
	static Time& Instance()
	{
		static Time instance;
		frozen = false;
		return instance;
	}

	//! Update current delta time
	static void UpdateDeltaTime();

	static void Freeze();

	static void Unfreeze();

	static bool IsFrozen();

private:
	static bool frozen;
	static float lastTime; //! Last frame time
	static float dt; //! Current frame time

	Time() = default; //! Time Instance
};
