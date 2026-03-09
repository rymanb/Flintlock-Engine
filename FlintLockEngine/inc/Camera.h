#pragma once
#include "stdafx.h"
#include "Core.h"

class FL_API Camera
{
public:

	//!brief Default Constructor for the camera class
	Camera() : mTransform(glm::mat4(1.0f)), mTranslation(glm::mat4(1.0f)), mZoom(glm::mat4(1.0f)), mRotation(glm::mat4(1.0f)), mRotationf(0), isDirty(true){}
	Camera(glm::vec2 translation, float rotation, glm::vec2 zoom);

	glm::mat4 ModelToView(glm::mat4 model);

	glm::mat4 GetViewTransform();
	glm::mat4 GetTranslationMat4();
	glm::vec3 GetTranslationVec3();

	glm::vec2 TranslateVec2(glm::vec2 pos);

	void IncrementRotationXY(float rotation);
	void IncrementZoomXY(float x, float y);
	void IncrementTranslationXY(float x, float y);
	void SetRotationXY(float rotation);
	void SetZoomXY(float x, float y);
	void SetTranslationXY(float x, float y);
	void SetTranslation(glm::mat4 translation);

private:
	void UpdateTransform();

	glm::mat4 mTranslation;
	glm::mat4 mZoom;

	float mRotationf;
	glm::mat4 mRotation;

	glm::mat4 mTransform;

	bool isDirty;
};