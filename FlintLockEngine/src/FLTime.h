//------------------------------------------------------------------------------
//
// File Name:	FLTime.h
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
	enum class TimeNums
	{
		MaxExpectedDT = 5 // In seconds
	};
	static float DeltaTime() { return dt; }
	static float RunTime() { return runtime; }
	static float& TimeScale() { return timeScale; }
	static float& UnscaledDt() { return unscaledDt; }
	static float EditorDt() { return eDT; }
	static bool& Slowed() { return slowed; }
	static bool& HoldSlowdown() { return holdSlowdown; }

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

	static void SlowDown(float factor, float duration, bool hold = false);

	static void ResetDeltaTime();

private:
	static bool frozen;
	static bool slowed;
	static bool done;
	static bool holdSlowdown;
	static float lastTime; //! Last frame time
	static float dt; //! Current frame time
	static float unscaledDt; //! unscaled frame time
	static float eDT;
	static float timeScale;
	static float slowdownFactor;
	static float runtime;

	static void ApplySlowdown();
	static void ResetTimeScale();


	static float mElapsedTime;
	static float mLerpFactor;
	static float mDuration;

	Time() = default; //! Time Instance

};
