//------------------------------------------------------------------------------
//
// File Name:	FLInput.h
// Author(s):	Ryman Barnett 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#pragma once

//******************************************************************************//
// Includes    																	//
//******************************************************************************//
#include "stdafx.h"
#include "FLSystem.h"
#include "Core.h"

//******************************************************************************//
// Class 																		//
//******************************************************************************//
enum class InputNums
{
	FirstKeyboardKey = 32,
	FirstMouseButton = 0
};

//! Class to handle Keyboard and Mouse Inputs
class FL_API Input
{
public:
	//! Initialize the Input handler
	static Input& Instance()
	{
		static Input instance;
		return instance;
	}

	//! Saves each key state for next frame
	/*!
	*/
	static void Update();

	//! Given A keycode will return whether it was pressed or not
	/*!
	  \param keycode key you want to check.
	  \return If key is pressed or not
	*/
	static bool KeyPressed(int keycode, int keycode2 = -1);

	//! Will return if a key has been released
	/*!
	  \param keycode key you want to check.
	  \return If key is released or not
	*/
	static bool KeyReleased(int keycode, int keycode2 = -1);

	//! Will return if a key has 

	//! Get whether key is pressed/held down
	/*!
	  \param keycode key you want to check.
	  \return If key is down or not
	*/
	static bool KeyDown(int keycode);

	//! Get whether mouse is pressed/held down
	/*!
	  \param button on mouse you want to check.
	  \return If mouse is pressed or not
	*/
	static bool MousePressed(int button);

	//! Get whether mouse is newly triggered
	//! 
	/*!
	  \param button on mouse you want to check.
	  \return If mouse is newly triggered or not
	*/
	static bool MouseTriggered(int button);

	//! Get whether mouse is newly released
	//! 
	/*!
	\param button on mouse you want to check.
	\return If mouse is newly released or not
	*/
	static bool MouseReleased(int button);

	//! Gets mouse's x position
	/*!
	  \return Current mouse x position
	*/
	static float MouseX();

	//! Gets mouse's y position
	/*!
	  \return Current mouse y position
	*/
	static float MouseY();

	static glm::vec2 MouseTranslation();
	static glm::vec2 MouseTranslationInWorld();
private:
	static std::vector<bool> keyStates; //! Holds information for pressed and released states of all keys
	static std::vector<bool> mouseStates; //! Holds information for pressed and relesed states of left and right click
	/*static std::vector<bool> usedKeyStates;
	static std::vector<bool> usedMouseButtons;
	static std::vector<int> checkKeyStates;
	static std::vector<int> checkMouseButtons;
	static std::vector<int> dirtyMouseStates;*/
	Input() 
	{
		keyStates.resize(120756);
		mouseStates.resize(20);
		/*usedKeyStates.resize(120756);
		usedMouseButtons.resize(20);*/
	}
	~Input() 
	{

	}
};