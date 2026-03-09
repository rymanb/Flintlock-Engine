//------------------------------------------------------------------------------
//
// File Name:	Camera.h
// Author(s):	Cyrus Bozorgzad 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#include "stdafx.h"
#include "Camera.h"
#include "FLSystem.h"
#define _USE_MATH_DEFINES
#include <math.h>

#include "BezierCurve.h"

//! \brief Constructor for camera
//! \param glm::vec2 translation : translation of camera
//! \param glm::vec2 zoom : zoom of camera
//! \param float rotation : rotation of camera
Camera::Camera(glm::vec2 translation, float rotation, glm::vec2 zoom)
	:mTransform(glm::mat4(1.0f)), mTranslation(glm::mat4(1.0f)), mZoom(glm::mat4(1.0f)), mRotation(glm::mat4(1.0f)), isDirty(true)
{
	mTranslation[3][0] = translation.x;
	mTranslation[3][1] = translation.y;
	mZoom[0][0] = zoom.x;
	mZoom[1][1] = zoom.y;
	mRotationf = rotation;
	float radians = rotation * ((float)M_PI / 180.0f);
	mRotation = glm::rotate(mRotation, radians, glm::vec3(0.0f, 0.0f, 1.0f));
	mTransform = GetViewTransform();
}

//! \param glm::mat4 model : input model transform
//! \return the glm::mat4 transform of the model transformed to view space
glm::mat4 Camera::ModelToView(glm::mat4 model)
{
	if (isDirty)
	{
		return GetViewTransform() * model;
	}
	else
		return mTransform * model;
}

glm::vec2 Camera::ScreenToWorld(glm::vec2 screenPos)
{
	// move screenpos by zoom
	screenPos.x *= mZoom[0][0];
	screenPos.y *= mZoom[1][1];
	
	



	return screenPos;
}

//! \return the view transform
glm::mat4 Camera::GetViewTransform()
{
		UpdateTransform();
		return mTransform;
}

//! \brief a private function for updating the camera transform
void Camera::UpdateTransform()
{
	if (isDirty)
	{
		glm::mat4 L = mRotation * mZoom;
		glm::mat4 inverseL = glm::inverse(L);
		glm::mat4 inverseT = mTranslation;
		inverseT[3][0] = -inverseT[3][0];
		inverseT[3][1] = -inverseT[3][1];
		mTransform = inverseL * inverseT;

		isDirty = false;
	}
}

//! \return the glm::mat4 translation transform of camera
glm::mat4 Camera::GetTranslationMat4()
{
	return mTranslation;
}

//! \return the glm::vec3 translation transform of camera
glm::vec3 Camera::GetTranslationVec3()
{
	return glm::vec3(mTranslation[3][0], mTranslation[3][1], 1);
}

glm::mat2 Camera::GetZoomMat2()
{
	return glm::mat2(mZoom[0][0], mZoom[0][1], mZoom[1][0], mZoom[1][1]);
}

//! \brief sets the translation of the camera given x,y
//! \param float x : x component of translation
//! \param float y : y component of translation
void Camera::SetTranslationXY(float x, float y)
{
	mTranslation = glm::mat4(1.0f);
	mTranslation[3][0] = x;
	mTranslation[3][1] = y;
	isDirty = true;
}

void Camera::SetTranslationVec3(glm::vec3 translation)
{
	mTranslation = glm::mat4(1.0f);
	mTranslation[3] = glm::vec4(translation, 1);
	isDirty = true;
}

//! \brief sets the translation of the camera given glm::mat4
//! \param glm::mat4 translation : mat4 that will become new camera translation
void Camera::SetTranslationMat4(glm::mat4 translation)
{
	mTranslation = translation;
	isDirty = true;
}

//! \brief sets the zoom of the camera given x,y
//! \param float x : x component of zoom
//! \param float y : y component of zoom
void Camera::SetZoomXY(float x, float y)
{
	mZoom = glm::mat4(1.0f);
	mZoom[0][0] = x;
	mZoom[1][1] = y;
	isDirty = true;
}

void Camera::SetZoomVec3(glm::vec3 zoom)
{
	mZoom = glm::mat4(1.0f);
	mZoom[0][0] = zoom.x;
	mZoom[1][1] = zoom.y;
	isDirty = true;
}

//! \brief sets the rotation of the camera given x,y
//! \param float x : x component of rotation
//! \param float y : y component of rotation
void Camera::SetRotationXY(float rotation)
{
	mRotationf = rotation;
	mRotation = glm::mat4(1.0f);
	float radians = rotation * ((float)M_PI / 180.0f);
	mRotation = glm::rotate(mRotation, radians, glm::vec3(0.0f, 0.0f, 1.0f));
	isDirty = true;
}

//! \brief increments the translation of the camera given x,y
//! \param float x : x component of translation increment
//! \param float y : y component of translation increment
void Camera::IncrementTranslationXY(float x, float y)
{
	mTranslation[3][0] += x;
	mTranslation[3][1] += y;
	isDirty = true;
}

//! \brief increments the zoom of the camera given x,y
//! \param float x : x component of zoom increment
//! \param float y : y component of zoom increment
void Camera::IncrementZoomXY(float x, float y)
{
	mZoom[0][0] += x;
	mZoom[1][1] += y;
	isDirty = true;
}

//! \brief increments the rotation of the camera given x,y
//! \param float x : x component of rotation increment
//! \param float y : y component of rotation increment
void Camera::IncrementRotationXY(float rotation)
{
	mRotationf += rotation;
	mRotation = glm::mat4(1.0f);
	float radians = mRotationf * ((float)M_PI / 180.0f);
	mRotation = glm::rotate(mRotation, radians, glm::vec3(0.0f, 0.0f, 1.0f));
	isDirty = true;
}

glm::vec2 Camera::TranslateVec2(glm::vec2 pos)
{
	glm::mat4 posMat4 = glm::mat4(1.0f);
	posMat4[3][0] = pos.x;
	posMat4[3][1] = pos.y;
	posMat4 = mTransform * posMat4;
	return glm::vec2(posMat4[3][0], posMat4[3][1]);
}


const vector2D Camera::WindowSize()
{
	GLFWwindow* window = glfwGetCurrentContext();
	int winWidth = 0, winHeight = 0;
	glfwGetWindowSize(window, &winWidth, &winHeight);

	return vector2D((float)winWidth, (float)winHeight);
}

vector2D Camera::GetBounds()
{
	vector2D windowSize = WindowSize();
	vector2D bounds = vector2D(windowSize._x / mZoom[0][0], windowSize._y / mZoom[1][1]);
	return bounds;
}

void Camera::ShowBounds()
{
	// get window size
	vector2D windowSize = WindowSize();

	// get camera bounds
	vector2D cameraBounds = GetBounds();

	// get camera position
	glm::vec3 cameraPos = GetTranslationVec3();

	// get camera zoom
	glm::mat2 cameraZoom = GetZoomMat2();
	
	// draw camera bounds
	Draw::Line({ 0,0 }, { 1920,1080 }, { 255, 0,0,255 }, 10);
	
	
	
}