//------------------------------------------------------------------------------
//
// File Name:	Camera.cpp
// Author(s):	Cyrus Bozorgzad 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#pragma once
#include "stdafx.h"
#include "Core.h"
#include "Vector.h"

class FL_API Camera
{
public:

	//!brief Default Constructor for the camera class
	Camera() : mTransform(glm::mat4(1.0f)), mTranslation(glm::mat4(1.0f)), mZoom(glm::mat4(1.0f)), mRotation(glm::mat4(1.0f)), mRotationf(0), isDirty(true){}
	Camera(glm::vec2 translation, float rotation, glm::vec2 zoom);

	glm::mat4 ModelToView(glm::mat4 model);

	// screen to world
	glm::vec2 ScreenToWorld(glm::vec2 screenPos);

	glm::mat4 GetViewTransform();
	glm::mat4 GetTranslationMat4();
	glm::vec3 GetTranslationVec3();
	glm::mat2 GetZoomMat2();

	glm::vec2 TranslateVec2(glm::vec2 pos);

	void IncrementRotationXY(float rotation);
	void IncrementZoomXY(float x, float y);
	void IncrementTranslationXY(float x, float y);
	void SetRotationXY(float rotation);
	void SetZoomXY(float x, float y);
	void SetZoomVec3(glm::vec3 translation);
	void SetTranslationXY(float x, float y);
	void SetTranslationMat4(glm::mat4 translation);
	void SetTranslationVec3(glm::vec3 translation);

	static const vector2D WindowSize();

	vector2D GetBounds();

	void ShowBounds();

	glm::mat4 GetProjectionMatrix()
	{
		glm::mat4 projection = glm::ortho(0.0f, (float)WindowSize()._x, 0.0f, (float)WindowSize()._y, -1.0f, 1.0f);

		return projection;
	}

	// This is for scene Gizmos Idk why other transform is not working
	glm::mat4 GetTranslation()

	{

		glm::vec3 zoom = glm::vec3(mZoom[0][0], mZoom[1][1], 1.0f);
		
		glm::vec3 pos = GetTranslationVec3();
		
		glm::quat rot = glm::quat(glm::vec3(0, 0, mRotationf));
		
		glm::mat4 view = glm::translate(glm::mat4(1.0f), pos) * glm::mat4_cast(rot);
		
		glm::mat4 scale = glm::scale(glm::mat4(1.0f), zoom);
		
		view *= scale;
		
		view = glm::inverse(view);

		return view;
	}

private:
	void UpdateTransform();

	glm::mat4 mTranslation;
	glm::mat4 mZoom;

	float mRotationf;
	glm::mat4 mRotation;

	glm::mat4 mTransform;

	bool isDirty;

};