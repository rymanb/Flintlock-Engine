//------------------------------------------------------------------------------
//
// Filename: ControllerManager.c
// Authors : Cyrus Bozorgzad
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "ControllerManager.h"
#include "Vector2D.h"
#include <AEEngine.h>
#include <Xinput.h>
#include <Windows.h>
#include <math.h>
#pragma comment(lib,"XInput.lib")

#pragma comment(lib,"Xinput9_1_0.lib")


//------------------------------------------------------------------------------
// Private Constants:
//------------------------------------------------------------------------------
typedef enum ControllerState
{
    Released,
    Pressed, 
}ControllerState;

typedef enum ANALOGSTYPE
{
    LEFTSTICK,
    RIGHTSTICK,
    ANALOGS
}ANALOGSTYPE;

typedef enum ControllerButtons
{
	GAMEPAD_DPAD_UP = 0x0001,
	GAMEPAD_DPAD_DOWN = 0x0002,
	GAMEPAD_DPAD_LEFT = 0x0004,
	GAMEPAD_DPAD_RIGHT = 0x0008,
	GAMEPAD_START = 0x0010,
	GAMEPAD_BACK = 0x0020,
	GAMEPAD_LEFT_THUMB = 0x0040,
	GAMEPAD_RIGHT_THUMB = 0x0080,
	GAMEPAD_LEFT_SHOULDER = 0x0100,
	GAMEPAD_RIGHT_SHOULDER = 0x0200,
	GAMEPAD_LEFT_TRIGGER = 400, 
	GAMEPAD_RIGHT_TRIGGER = 800,
	GAMEPAD_LEFT_ANALOG_UP = 0x0041,
	GAMEPAD_LEFT_ANALOG_DOWN = 0x0042,
	GAMEPAD_LEFT_ANALOG_LEFT = 0x0044,
	GAMEPAD_LEFT_ANALOG_RIGHT = 0x0048,
	GAMEPAD_RIGHT_ANALOG_UP = 0x0081,
	GAMEPAD_RIGHT_ANALOG_DOWN = 0x0082,
	GAMEPAD_RIGHT_ANALOG_LEFT = 0x0084,
	GAMEPAD_RIGHT_ANALOG_RIGHT = 0x0088,
	GAMEPAD_A = 0x1000,
	GAMEPAD_B = 0x2000,
	GAMEPAD_X = 0x4000,
	GAMEPAD_Y = 0x8000,
    GAMEPADBUTTON
}ControllerButtons;

//------------------------------------------------------------------------------
// Private Structures:
//------------------------------------------------------------------------------
typedef struct ANALOGSTICK
{
    Vector2D Normal;
    Vector2D Stick;
    Vector2D DeadZone;

}ANALOGSTICK;
typedef struct Controller
{
    XINPUT_STATE  controllerState;
    XINPUT_VIBRATION vibration;

    float checkPressed[GAMEPADBUTTON];

    ControllerState Prev[GAMEPADBUTTON];
    ControllerState Curr[GAMEPADBUTTON];

    ANALOGSTICK AnalogStick[ANALOGS];

    int controllerNum;

}Controller;
//------------------------------------------------------------------------------
// Public Variables:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Private Variables:
//------------------------------------------------------------------------------
Controller controller;
//------------------------------------------------------------------------------
// Private Function Declarations:
//------------------------------------------------------------------------------
float CheckButtonPress(int Key);
float CheckTestButtonType(int Key);
float CheckAnalogState(int Key);
//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------

// Initialize the ...
void ControllerInit()
{
    controller.controllerNum = 0;
}

// Update the ...
// Params:
//	 dt = Change in time (in seconds) since the last game loop.
void ControllerManagerUpdate(float dt)
{
    (dt);
	if (ControllerIsConnected())
	{

	}

	//if (InputGetKeyHold(XINPUT_GAMEPAD_RIGHT_TRIGGER))
	//{
	//	// ControllerManagerVibrate(32000, 16000);
	//	AESysPrintf("down");
	//}
	//else if (InputGetKeyReleased(XINPUT_GAMEPAD_RIGHT_TRIGGER))
	//{
	//	// ControllerManagerVibrate(32000, 16000);
 //       AESysPrintf("released");
	//}


}

XINPUT_STATE ControllerManagerGetState()
{
    // Zeroise the state
    ZeroMemory(&controller.controllerState, sizeof(XINPUT_STATE));

    // Get the state
    XInputGetState(controller.controllerNum, &controller.controllerState);

    return controller.controllerState;
}


bool ControllerIsConnected()
{
	DWORD dwResult;
	ZeroMemory(&controller.controllerState, sizeof(XINPUT_STATE));

	// Simply get the state of the controller from XInput.
	dwResult = XInputGetState(controller.controllerNum, &controller.controllerState);

	if (dwResult == ERROR_SUCCESS)
	{
		return true;
	}
	else
	{
		return false;
	}
}

void ControllerManagerVibrate(int left, int right)
{
    ZeroMemory(&controller.vibration, sizeof(XINPUT_VIBRATION));
    controller.vibration.wLeftMotorSpeed = (WORD)left; // use any value between 0-65535 here
    controller.vibration.wRightMotorSpeed = (WORD)right; // use any value between 0-65535 here
    XInputSetState(controller.controllerNum, &controller.vibration);
}


float InputGetKeyTriggered(int Key)
{
     controller.checkPressed[Key] = CheckTestButtonType(Key);
    if (controller.checkPressed[Key])
    {
        if (controller.Curr[Key] != Pressed)
        {
            controller.Curr[Key] = Pressed;
            return  controller.checkPressed[Key];
        }
    }
    else
    {
        if (controller.Curr[Key] == Pressed)
        {
            controller.Prev[Key] = Pressed;
        }
        else
        {
            controller.Prev[Key] = Released;
        }
        controller.Curr[Key] = Released;
        return 0;
    }

    return 0;
}
  
float InputGetKeyHold(int Key)
{
    controller.checkPressed[Key] = CheckTestButtonType(Key);
    if (controller.checkPressed[Key])
    {
        controller.Curr[Key] = Pressed;
        return  controller.checkPressed[Key];
    }
    else
    {
        if (controller.Curr[Key] == Pressed)
        {
            controller.Prev[Key] = Pressed;
        }
        else
        {
            controller.Prev[Key] = Released;
        }
        controller.Curr[Key] = Released;
        return 0;
    }
}

float InputGetKeyReleased(int Key)
{
      controller.checkPressed[Key] = CheckTestButtonType(Key);
    if (controller.checkPressed[Key])
    {
        controller.Curr[Key] = Pressed;
        return 0;
    }
    else
    {
        if (controller.Curr[Key] == Pressed)
        {
            controller.Prev[Key] = Pressed;
        }

        if (controller.Curr[Key] == Released &&
            controller.Prev[Key] == Pressed)
        {
            controller.Prev[Key] = Released;
            return 3;
        }
        controller.Curr[Key] = Released;
    }


    return 0;
}

float CheckTestButtonType(int Key)
{
    float button = CheckButtonPress(Key);

    if (button)
    {
        return button;
    }
    else
    {
        button = CheckAnalogState(Key);

        if (button)
        {
            return button;
        }
        else
        {
            return 0;
        }
    }
}

float CheckAnalogState(int Key)
{
    Vector2DSet(&controller.AnalogStick[LEFTSTICK].DeadZone, (float)XINPUT_GAMEPAD_LEFT_THUMB_DEADZONE / 32767, (float)XINPUT_GAMEPAD_LEFT_THUMB_DEADZONE / 32767);
    Vector2DSet(&controller.AnalogStick[RIGHTSTICK].DeadZone, (float)XINPUT_GAMEPAD_RIGHT_THUMB_DEADZONE / 32767, (float)XINPUT_GAMEPAD_RIGHT_THUMB_DEADZONE / 32767);


    Vector2DSet(&controller.AnalogStick[LEFTSTICK].Normal, fmaxf(-1, (float)controller.controllerState.Gamepad.sThumbLX / 32767), fmaxf(-1, (float)controller.controllerState.Gamepad.sThumbLY / 32767));
    Vector2DSet(&controller.AnalogStick[RIGHTSTICK].Normal, fmaxf(-1, (float)controller.controllerState.Gamepad.sThumbRX / 32767), fmaxf(-1, (float)controller.controllerState.Gamepad.sThumbRY / 32767));

    float button = 0;
    for (int i = 0; i < ANALOGS; i++)
    {

        if (fabsf(controller.AnalogStick[i].Normal.x) < controller.AnalogStick[i].DeadZone.x)
        {
            controller.AnalogStick[i].Stick.x = 0;
        }
		else
		{
			controller.AnalogStick[i].Stick.x = controller.AnalogStick[i].Normal.x;

            if (controller.AnalogStick[i].Normal.x > 0)
            {
                if (Key == XINPUT_GAMEPAD_LEFT_ANALOG_RIGHT ||
                    Key == XINPUT_GAMEPAD_RIGHT_ANALOG_RIGHT)
                {
                    button =  controller.AnalogStick[i].Stick.x;
                }
            }

            if (controller.AnalogStick[i].Normal.x < 0)
            {
                if (Key == XINPUT_GAMEPAD_LEFT_ANALOG_LEFT ||
                    Key == XINPUT_GAMEPAD_RIGHT_ANALOG_LEFT)
                {
                    button = (controller.AnalogStick[i].Stick.x);
                }
            }

		}

		if (fabsf(controller.AnalogStick[i].Normal.y) < controller.AnalogStick[i].DeadZone.y)
		{
			controller.AnalogStick[i].Stick.y = 0;
		}
		else
		{
			controller.AnalogStick[i].Stick.y = controller.AnalogStick[i].Normal.y;


            if (controller.AnalogStick[i].Normal.y > 0)
            {
                if (Key == XINPUT_GAMEPAD_LEFT_ANALOG_UP ||
                    Key == XINPUT_GAMEPAD_RIGHT_ANALOG_UP)
                {
                    button = (controller.AnalogStick[i].Stick.y);
                }
            }

            if (controller.AnalogStick[i].Normal.y < 0)
            {
                if (Key == XINPUT_GAMEPAD_LEFT_ANALOG_DOWN ||
                    Key == XINPUT_GAMEPAD_RIGHT_ANALOG_DOWN)
                {
                    button = (controller.AnalogStick[i].Stick.y);
                }
            }
		}
	}

    return button;
}


float CheckButtonPress(int Key)
{
    float checkPressed = 0;

    if (Key != XINPUT_GAMEPAD_LEFT_TRIGGER &&
        Key != XINPUT_GAMEPAD_RIGHT_TRIGGER)
    {
        checkPressed = (float)(controller.controllerState.Gamepad.wButtons & Key);
    }
    else
    {
        if (Key == XINPUT_GAMEPAD_LEFT_TRIGGER)
        {
            checkPressed = (float)(controller.controllerState.Gamepad.bLeftTrigger);
        }
        if (Key == XINPUT_GAMEPAD_RIGHT_TRIGGER)
        {
            checkPressed = (float)(controller.controllerState.Gamepad.bRightTrigger);
        }
    }
    return checkPressed;
}




// Shutdown the ...
void ControllerManagerShutdown()
{
}

//------------------------------------------------------------------------------
// Private Functions:
//------------------------------------------------------------------------------
