#pragma once
//------------------------------------------------------------------------------
//
// File Name:	filename.h
// Author(s):	First Name 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

//******************************************************************************//
// Includes																        //
//******************************************************************************//
#include "stdafx.h"
#include "Core.h"
#include "Module.h"
#include "SpriteSource.h"
#include "Mesh.h"
#include "Camera.h"
//******************************************************************************//
// Definitions  														        //
//******************************************************************************//

class FL_API FLRenderer : public Module
{
public:
	void Init() {}
	void Update();
	void Shutdown()  {}

	glm::mat4 GetProjection(bool inverted);

	friend class FLGfx;

	static std::string Name() { return "FLRenderer"; }
private:
	int mWinWidth, mWinHeight;
	enum class BlendMode { DEFAULT, LIGHTING };
	void RenderScene(Camera* camera,SpriteSource* spriteSrc,Mesh* mesh, glm::mat4 transform, int frameIndex);
	void RenderLighting(Camera* camera, glm::vec2 lightPos, float radius, unsigned int textureID, float ambience, glm::vec4 color);
	void RenderBlur(unsigned int textureID, bool horizontal);
	void RenderBrightFilter(unsigned int textureID, float cutoff);
	void RenderCombined(unsigned int scene, unsigned int brightfilter, float bloomValue);

	void SetBlendMode(BlendMode blendmode);

	void ClearRender();
};


//******************************************************************************//
// Public constants														        //
//******************************************************************************//

//******************************************************************************//
// Public structures													        //
//******************************************************************************//