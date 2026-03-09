//------------------------------------------------------------------------------
//
// File Name:	PointLight.cpp
// Author(s):	Ryman Barnett
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#include "stdafx.h"
#include "PointLight.h"
#include "FLShaderManager.h"
#include "FLEngine.h"
#include "FLRenderer.h"

#define MAX_LIGHTS 100

PointLight PointLight::mInstance;

std::vector<Light> PointLight::GetNDCPoints()
{
	std::vector<Light> points = mInstance.lights;
	mInstance.NDCpoints.clear();



	glm::mat4 projection = FLEngine::Instance().Get<FLRenderer>()->GetProjection(false);
	auto cam = FLEngine::Instance().Get<FLCameraController>()->GetMainCamera();
	if (cam)
	{
		glm::mat4 camera = FLEngine::Instance().Get<FLCameraController>()->GetMainCamera()->GetViewTransform();
		for (int i = 0; i < points.size(); ++i)
		{
			glm::vec4 pos = glm::vec4(points[i].position);
			pos = projection * camera * pos;
			
			mInstance.NDCpoints.push_back({ glm::vec4( 0, 0, pos.x, pos.y), points[i].color, points[i].radius });
			

		}
	}

	mInstance.lights.clear();
	return mInstance.NDCpoints;
}

void PointLight::GenerateTextureBuffer()
{
	std::vector<Light> ndc = lights;
	
	if (mLightBuffer == 0 && ndc.size() != 0)
	{
		Shader* shader = FLEngine::Instance().Get<FLShaderManager>()->Get("pointLighting");
		shader->use();

		glGenBuffers(1, &mLightBuffer);
		glBindBuffer(GL_SHADER_STORAGE_BUFFER, mLightBuffer);

		glBufferStorage(GL_SHADER_STORAGE_BUFFER, MAX_LIGHTS * sizeof(Light), &lights[0], GL_MAP_WRITE_BIT | GL_MAP_PERSISTENT_BIT | GL_MAP_COHERENT_BIT);

		mLightBufferPtr = glMapBufferRange(GL_SHADER_STORAGE_BUFFER, 0, MAX_LIGHTS * sizeof(Light), GL_MAP_WRITE_BIT | GL_MAP_PERSISTENT_BIT | GL_MAP_COHERENT_BIT);
		glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 0, mLightBuffer);

		shader->remove();
	}
}

void PointLight::AddLight(glm::vec3 position, glm::vec3 color, float radius)
{

	
	mInstance.lights.push_back({ {position, 0}, color, radius });
	mInstance.GenerateTextureBuffer();
}
