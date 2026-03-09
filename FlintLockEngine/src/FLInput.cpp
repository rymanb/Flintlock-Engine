//------------------------------------------------------------------------------
//
// File Name:	FLInput.cpp
// Author(s):	Ryman Barnett 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

//******************************************************************************//
// Includes    																	//
//******************************************************************************//
#include "stdafx.h"
#include "FLSystem.h"
#include "FLInput.h"
#include "Core.h"
#include "ImGuiLayer.h"
#include "FLEngine.h"
#include "FLSystem.h"
#include "FLCameraController.h"
//******************************************************************************//
// Class 																		//
//******************************************************************************//

	//! Saves each key state for next frame
	/*!
	*/
void Input::Update()
{
	GLFWwindow* window = glfwGetCurrentContext();

	// Saves each keyboard key state
	// Non combos
	//for (unsigned int i = (unsigned int)InputNums::FirstKeyboardKey; i < GLFW_KEY_LAST; ++i)
	//{
	//	keyStates[i] = glfwGetKey(window, i);
	//}
	// 2 key combos
	for (unsigned int i = /*(unsigned int)InputNums::FirstKeyboardKey*/0; i < GLFW_KEY_LAST; ++i)
	{
		for (unsigned int j = 0/*(unsigned int)InputNums::FirstKeyboardKey*/; i < GLFW_KEY_LAST; ++i)
		{
			keyStates[i + j] = glfwGetKey(window, i);
		}
	}

	for (unsigned int i = (unsigned int)InputNums::FirstMouseButton; i < GLFW_MOUSE_BUTTON_LAST; ++i)
	{
		mouseStates[i] = glfwGetMouseButton(window, i);
	}

	//// Saves each keyboard key state
	//for (unsigned int i = (unsigned int)InputNums::FirstKeyboardKey; i < GLFW_KEY_LAST; ++i)
	//{
	//	keyStates[i] = glfwGetKey(window, i);
	//}

	//for (unsigned int i = (unsigned int)InputNums::FirstMouseButton; i < GLFW_MOUSE_BUTTON_LAST; ++i)
	//{
	//	mouseStates[i] = glfwGetMouseButton(window, i);
	//}
}

//! Given A keycode will return whether it was pressed or not
/*!
  \param keycode key you want to check.
  \return If key is pressed or not
*/
bool Input::KeyPressed(int keycode1, int keycode2)
{

	// Get Window information
	GLFWwindow* window = glfwGetCurrentContext();

	// Check key state
	auto state = glfwGetKey(window, keycode1);
	bool output = false;
	if (keycode2 != -1)
	{
		auto state2 = glfwGetKey(window, keycode2);
		if (state != GLFW_PRESS || state2 != GLFW_PRESS)
		{
			state = GLFW_RELEASE;
		}
	}
	else
	{
		keycode2 = 0;
	}


	if (Input::keyStates[keycode1 + keycode2] == false && state == GLFW_PRESS)
	{
		// Will only return true if key wasnt pressed last frame
		//Input::keyStates[keycode1 + keycode2] = true;
		output = true;
	}
	else if (Input::keyStates[keycode1 + keycode2] == true && state == GLFW_RELEASE)
	{
		//Input::keyStates[keycode1 + keycode2] = false; // When key is released it can be pressed again
	}

	return output;
}

//! Will return if a key has been released
/*!
  \param keycode key you want to check.
  \return If key is released or not
*/
bool Input::KeyReleased(int keycode1, int keycode2)
{
	// Get Window information
	GLFWwindow* window = glfwGetCurrentContext();

	// Check key state
	auto state = glfwGetKey(window, keycode1);
	bool output = false;
	
	if (Input::keyStates[keycode1] == false && state == GLFW_PRESS)
	{
		// Key is down so reutrn false
		//Input::keyStates[keycode1] = true;
		output = false;
	}
	else if (Input::keyStates[keycode1] == true && state == GLFW_RELEASE)
	{
		// Key was Released
		//Input::keyStates[keycode1] = false;
		output = true;
	}

	return output;
}

//! Will return if a key has 

//! Get whether key is pressed/held down
/*!
  \param keycode key you want to check.
  \return If key is down or not
*/
bool Input::KeyDown(int keycode)
{
	// Get Window information
	GLFWwindow* window = glfwGetCurrentContext();

	// Check key state
	auto state = glfwGetKey(window, keycode);

	// return whether it was pressed or not
	return state == GLFW_PRESS;
}

//! Get whether mouse is pressed/held down
/*!
  \param button on mouse you want to check.
  \return If mouse is pressed or not
*/
bool Input::MousePressed(int button)
{
	// Get Window information
	GLFWwindow* window = glfwGetCurrentContext();

	// Check mouse state
	auto state = glfwGetMouseButton(window, button);

	//Input::mouseStates[button] = state;

	// return wether it was pressed or not
	return state == GLFW_PRESS;
}

//! Get whether mouse is newly triggered
/*!
  \param button on mouse you want to check.
  \return If mouse is newly triggered
*/
bool Input::MouseTriggered(int button)
{
	// Get Window information
	GLFWwindow* window = glfwGetCurrentContext();

	// Check mouse state
	auto state = glfwGetMouseButton(window, button);

	bool output = false;

	if (mouseStates[button] == false && state == GLFW_PRESS)
	{
		// If last state was false, and current is pressed, returns true
		//if (!usedMouseButtons[button])
		//{
		//	checkMouseButtons[button]
		//}
		output = true;
	}
	else if (mouseStates[button] == true && state == GLFW_RELEASE)
	{
		//Input::mouseStates[button] = false;
	}


	// return wether it is newly pressed
	return output;
}

bool Input::MouseReleased(int button)
{
	// Get Window information
	GLFWwindow* window = glfwGetCurrentContext();

	// Check mouse state
	auto state = glfwGetMouseButton(window, button);

	bool output = false;

	if (mouseStates[button] == true && state == GLFW_RELEASE)
	{
		// If last state was true, and current is released, returns true
		//Input::mouseStates[button] = false;
		output = true;
	}
	else if (mouseStates[button] == false && state == GLFW_PRESS)
	{
		//Input::mouseStates[button] = true;
	}


	// return wether it is newly released
	return output;
}

//! Gets mouse's x position
/*!
  \return Current mouse x position
*/
float Input::MouseX()
{
	// Get Window information
	GLFWwindow* window = glfwGetCurrentContext();

	// Get the cursors position
	double xpos;
	double ypos;
	glfwGetCursorPos(window, &xpos, &ypos);

	return (float)xpos;
}

//! Gets mouse's y position
/*!
  \return Current mouse y position
*/
float Input::MouseY()
{
	// Get Window information
	GLFWwindow* window = glfwGetCurrentContext();

	// Get the cursors position
	double xpos;
	double ypos;
	glfwGetCursorPos(window, &xpos, &ypos);

	return (float)ypos;
}

glm::vec2 Input::MouseTranslation()
{
	// Get Window information
	GLFWwindow* window = glfwGetCurrentContext();

	// Get the cursors position
	double xpos;
	double ypos;
	int winWidth, winHeight;
	glfwGetWindowSize(window, &winWidth, &winHeight);
	glfwGetCursorPos(window, &xpos, &ypos);
	ImGuiLayer* layer = FLEngine::Instance().Get<FLSys>()->GetGuiLayer();
	glm::vec4 mousePos = glm::vec4(xpos - (winWidth / 2.0f), -(ypos - (winHeight / 2.0f)), 0, 1);

	if (layer && !layer->fs)
	{
		glm::vec3 windowCenter = glm::vec3(layer->xPos, -layer->yPos, 1);

		glm::mat3 translate = glm::mat3(1.0f);
		translate[2][0] = -.5f * winWidth;
		translate[2][1] = .5f * winHeight;
		
		windowCenter = translate * windowCenter;
		return mousePos - glm::vec4(windowCenter.x, windowCenter.y, 0, 1);
	}


	

	//printf("Mouse X: %f --- Mouse Y: %f\n", mousePos.x, mousePos.y);
	


	return mousePos;
}

glm::vec2 Input::MouseTranslationInWorld()
{
	glm::vec2 mouseTranslation = Input::MouseTranslation();
	Camera* camera = FLEngine::Instance().Get<FLCameraController>()->GetMainCamera();

	GLFWwindow* window = glfwGetCurrentContext();
	int winWidth = 0, winHeight = 0;
	glfwGetWindowSize(window, &winWidth, &winHeight);

	mouseTranslation.x *= (1920.0f / winWidth);
	mouseTranslation.y *= (1080.0f / winHeight);

	if (camera)
	{
		glm::vec3 cameraTranslation = camera->GetTranslationVec3();


		glm::vec4 mouseTranslated = glm::vec4(mouseTranslation.x + cameraTranslation.x, mouseTranslation.y + cameraTranslation.y, 0, 1);
		glm::mat4 cameraView = camera->GetViewTransform();

		//mouseTranslated = cameraView * mouseTranslated;


		return mouseTranslated;
	}
	//mouseTranslated = cameraZoom * mouseTranslated;

	return mouseTranslation;
	
}