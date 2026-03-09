//------------------------------------------------------------------------------
//
// File Name:	FLController.cpp
// Author(s):	Anthon Ried
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#pragma once
#include "stdafx.h"
#include "FLControllerInput.h"


float LeftStickDeadZone = .1f;

void FLControllerInput::Init()
{
	glfwSetJoystickCallback(Joystick_Callback);
	//GLFWjoystickfun
}


void FLControllerInput::Update()
{
	if (mJoystickID == (int)ControllerState::Disconnected)
	{
		//call controller disconencted event;

		for (int i = GLFW_JOYSTICK_1; i < GLFW_JOYSTICK_LAST; i++)
		{
			if (glfwJoystickPresent(i) && glfwJoystickIsGamepad(i))
			{
				mJoystickID = i;
				break;
			}
		}
	}
	else
	{
		mGamepadConnected = true;
	}

	GLFWgamepadstate state;
	glfwGetGamepadState(mJoystickID, &state);

	mPrevGamepadState = state;

	// Xbox A button is ps cross
	// Xbox Y is ps Triangle
	// Xbox B is ps circle
	// Xbox X is ps square
	
	//if (state.buttons[GLFW_GAMEPAD_BUTTON_A]) // Or playstation cross
	//{
	//	printf("How's your mother? Just kidding, I already know...");
	//}

	//float xValue = 0.0f;
	//xValue = state.axes[GLFW_GAMEPAD_AXIS_LEFT_X];
	//if (xValue < LeftStickDeadZone && xValue > -LeftStickDeadZone)
	//	xValue = 0.0f;
	//std::cout << "L stick X:" << xValue;
}

void FLControllerInput::Joystick_Callback(int jid, int event)
{
	if (jid == mJoystickID)
	{
		if (event == GLFW_CONNECTED)
		{
			mGamepadConnected = true;
		}
		else if (event == GLFW_DISCONNECTED)
		{
			mJoystickID = (int)ControllerState::Disconnected;
		}
	}
}

//! Given A buttoncode will return whether it was pressed or not
/*!
  \param buttoncode button you want to check.
  \return If button is pressed or not
*/
bool FLControllerInput::ButtonPressed(int buttoncode)
{
	// Get full controller state
	GLFWgamepadstate controllerState;
	glfwGetGamepadState(mJoystickID, &controllerState);

	// Check button state
	int state = controllerState.buttons[buttoncode]; // State active if true
	bool output = false;

	return output;

	if (!mPrevGamepadState.buttons[buttoncode] && state)
	{
		// Button is still down so return false
		output = true;
	}
	else if (mPrevGamepadState.buttons[buttoncode] && !state)
	{
		// Button was Released
		output = false;
	}

	return output;
}

//! Will return if a key has been released
/*!
  \param buttoncode button you want to check.
  \return If button is released or not
*/
bool FLControllerInput::ButtonReleased(int buttoncode)
{
	// Get full controller state
	GLFWgamepadstate controllerState;
	glfwGetGamepadState(mJoystickID, &controllerState);

	// Check Button state
	int state = controllerState.buttons[buttoncode]; // State active if true
	bool output = false;

	if (!mPrevGamepadState.buttons[buttoncode] && state)
	{
		// Button is still down so reutrn false
		output = false;
	}
	else if (mPrevGamepadState.buttons[buttoncode] && !state)
	{
		// Key was Released
		output = true;
	}

	return output;
}

//! Will return if a button is down

//! Get whether Button is pressed/held down
/*!
  \param Buttoncode Button you want to check.
  \return If Button is down or not
*/
bool FLControllerInput::ButtonDown(int buttoncode)
{
	// Get full controller state
	GLFWgamepadstate controllerState;
	glfwGetGamepadState(mJoystickID, &controllerState);

	// Check given button state
	int state = controllerState.buttons[buttoncode];

	// return whether it was pressed or not
	return state;
}

// Gets the named axis value (code name includes both which button and which axis)
float FLControllerInput::AxisValue(int axiscode)
{
	// Get full controller state
	GLFWgamepadstate controllerState;
	glfwGetGamepadState(mJoystickID, &controllerState);

	// Check given button state
	float value = controllerState.axes[axiscode];
	if (value < LeftStickDeadZone && value > -LeftStickDeadZone)
		value = 0.0f;

	if (axiscode == GLFW_GAMEPAD_AXIS_LEFT_Y)
	{
		value = -value;
	}

	// return value of axis
	return value;
}