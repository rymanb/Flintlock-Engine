//------------------------------------------------------------------------------
//
// File Name:	FLController.cpp
// Author(s):	Anthon Ried
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "Core.h"
#include "Module.h"


// Stub Class
class FL_API FLControllerInput
{
public:
	static void Init();
	static void Update();
	static void Shutdown() {}

	//! Initialize the Input handler
	static FLControllerInput& Instance()
	{
		static FLControllerInput instance;
		return instance;
	}

	static void Joystick_Callback(int jid, int event);

	enum class ControllerState
	{
		Disconnected = -1
	};

	static std::string_view Name() { return "FLControllerInput"; }

	//! Given A button will return whether it was pressed or not
	/*!
	  \param buttoncode button you want to check.
	  \return If button is pressed or not
	*/
	static bool ButtonPressed(int buttonCode);

	//! Will return if a button has been released
	/*!
	  \param Buttoncode of button you want to check.
	  \return If Button is released or not
	*/
	static bool ButtonReleased(int buttonCode);

	//! Will return if a Button is down 

	//! Get whether Button is pressed/held down
	/*!
	  \param buttoncode button you want to check.
	  \return If button is down or not
	*/
	static bool ButtonDown(int buttonCode);

	static bool GamepadConnected() { return mGamepadConnected; }

	static float AxisValue(int axis);
private:
	static int mJoystickID;

	static GLFWgamepadstate mPrevGamepadState;

	static bool mGamepadConnected;

	FLControllerInput()
	{
	}
	~FLControllerInput()
	{

	}


};
