//------------------------------------------------------------------------------
//
// File Name:	FLTime.cpp
// Author(s):	Ryman Barnett 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

//******************************************************************************//
// Include		  																//
//******************************************************************************//
#include "stdafx.h"
#include "Core.h"
#include "FLTime.h"
#include "SingletonExample.h"
#include <stb/stb_image.h>
//******************************************************************************//
// Class		  																//
//******************************************************************************//


//! Update current delta time
void Time::UpdateDeltaTime()
{
	float time = (float)glfwGetTime();
	runtime = time;
	eDT = time - lastTime;
	
	if (!frozen)
	{
		dt = (time - lastTime) * timeScale;
		unscaledDt = (time - lastTime);
	}

	lastTime = time;


	if (slowed && !done)
	{
		ApplySlowdown();

		return;
	}


	if (done && slowed && !holdSlowdown)
	{
		ResetTimeScale();
	}
	
	timeScale = std::clamp(timeScale, 0.0f, 1.0f);
}

void Time::Freeze()
{
	frozen = 1;
	dt = 0;
}

void Time::Unfreeze()
{
	lastTime =  (float)glfwGetTime();
	frozen = 0;
}

bool Time::IsFrozen()
{
	return frozen;
}

void Time::SlowDown(float factor, float duration, bool hold)
{
	slowed = true;

	mDuration = duration / 2;
	slowdownFactor = factor;

	done = false;

	holdSlowdown = hold;
}

void Time::ResetDeltaTime()
{
	slowed = false;
	done = true;
	
	timeScale = 1.0f;
}

void Time::ApplySlowdown()
{
	if (timeScale > slowdownFactor)
	{
		timeScale -= (1 / mDuration) * unscaledDt;
		return;
	}

	done = true;
}

void Time::ResetTimeScale()
{
	if (mDuration)
	{
		if (timeScale < 1.0f)
		{
			timeScale += (1 / (mDuration*0.5f)) * unscaledDt;
			return;
		}
	}

	slowed = false;
	mDuration = 0;
}


