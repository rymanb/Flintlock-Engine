#pragma once
//------------------------------------------------------------------------------
//
// File Name:	FLInputEvent.h
// Author(s):	Riley Durbin 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#include "stdafx.h"
#include "Core.h"
#include "Module.h"
#include "FLEvent.h" // Events


class FL_API FLInputEvent : public Module
{
public:
	enum class EventNums {
		Left_Joystick,
		Right_Joystick,
		A_Key,
		W_Key,
		S_Key,
		D_Key,
		Left_Mouse_Button,
		Right_Mouse_Button,
		NumInputEvents
	};

	FLInputEvent();
	void Init();
	void Update();
	void Shutdown();

	static std::string_view Name() { return "FLInputEvent"; }
private:

	std::map<int, Action<int>> mKeyDownInputEvents;
	std::map<int, Action<int>> mKeyReleaseInputEvents;
	//std::vector<Action<int>> mControllerInputEvents;
};