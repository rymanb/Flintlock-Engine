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

	//! Given A keycode will return whether it was pressed or not
	/*!
	  \param keycode key you want to check.
	  \return If key is pressed or not
	*/
	static bool KeyPressed(int keycode);

	//! Will return if a key has been released
	/*!
	  \param keycode key you want to check.
	  \return If key is released or not
	*/
	static bool KeyReleased(int keycode);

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

	glm::vec2 MouseTranslation();
private:
	static bool* keyStates; //! Holds information for pressed and released states of all keys
	static bool* mouseStates; //! Holds information for pressed and relesed states of left and right click
	Input() 
	{
		keyStates = new bool[500]();
		mouseStates = new bool[20]();

		// Call the functions to get the initial values for triggered functions (only do it for mouse current;y)
		MouseTriggered(GLFW_MOUSE_BUTTON_1);
		MouseTriggered(GLFW_MOUSE_BUTTON_2);
	}
	~Input() 
	{
		delete[] keyStates;
		delete[] mouseStates;
	}
};