//------------------------------------------------------------------------------
//
// Filename: ControllerManager.h
// Authors : Cyrus Bozorgzad
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

#pragma once
#pragma comment(lib,"XInput.lib")

#pragma comment(lib,"Xinput9_1_0.lib")

#define XINPUT_GAMEPAD_LEFT_TRIGGER    0x0400
#define XINPUT_GAMEPAD_RIGHT_TRIGGER   0x0800

#define XINPUT_GAMEPAD_LEFT_ANALOG_UP       0x0041
#define XINPUT_GAMEPAD_LEFT_ANALOG_DOWN      0x0042
#define XINPUT_GAMEPAD_LEFT_ANALOG_LEFT       0x0044
#define XINPUT_GAMEPAD_LEFT_ANALOG_RIGHT      0x0048

#define XINPUT_GAMEPAD_RIGHT_ANALOG_UP       0x0081
#define XINPUT_GAMEPAD_RIGHT_ANALOG_DOWN      0x0082
#define XINPUT_GAMEPAD_RIGHT_ANALOG_LEFT       0x0084
#define XINPUT_GAMEPAD_RIGHT_ANALOG_RIGHT      0x0088

//------------------------------------------------------------------------------
// Include Files:
//------------------------------------------------------------------------------
//------------------------------------------------------------------------------

#ifdef __cplusplus
extern "C" {
	/* Assume C declarations for C++ */
#endif

//------------------------------------------------------------------------------
// Forward References:
//------------------------------------------------------------------------------
	typedef struct _XINPUT_STATE XINPUT_STATE, * PXINPUT_STATE;
//------------------------------------------------------------------------------
// Public Constants:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Structures:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Variables:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------



XINPUT_STATE ControllerManagerGetState();
bool ControllerIsConnected();
void ControllerManagerVibrate(int left, int right);
float InputGetKeyHold(int Key);
float InputGetKeyTriggered(int Key);
float InputGetKeyReleased(int Key);

// Update the ...
// Params:
//	 dt = Change in time (in seconds) since the last game loop.
void ControllerManagerUpdate(float dt);

// Shutdown the ...
void ControllerManagerShutdown();

//------------------------------------------------------------------------------

#ifdef __cplusplus
}                       /* End of extern "C" { */
#endif

