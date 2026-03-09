//------------------------------------------------------------------------------
//
// File Name:	PointLight.h
// Author(s):	Ryman Barnett
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#pragma once
#include "stdafx.h"



struct Light
{
	glm::vec4 position;
	glm::vec3 color;
	float radius;
};

class PointLight
{
public:
	static PointLight Instance() { return mInstance; }
	
	PointLight(){}
	~PointLight(){}

	std::vector<Light> GetNDCPoints();

	void GenerateTextureBuffer();

	void AddLight(glm::vec3 position, glm::vec3 color, float radius);

	GLuint GetBufferID() { return mLightBuffer; }

	void* mLightBufferPtr = nullptr;

private:

	std::vector<Light> NDCpoints;
	std::vector<Light> lights;

	GLuint mLightBuffer = 0;

	static PointLight mInstance;
	
};
