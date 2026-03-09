#pragma once
//------------------------------------------------------------------------------
//
// File Name:	GraphicsType.h
// Author(s):	Cyrus Bozorgzad 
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

//******************************************************************************//
// Definitions  														        //
//******************************************************************************//

//lord forgive me
enum class DrawOrder { DEFAULT, BACKGROUND, FOREGROUND };
// Note frome Riley, default and foreground are coded as the range for selecting these in the sprite editor view. If more are added, that'll want to be updated

enum class RenderType {NOTTRANSPARENT, ISTRANSPARENT, DEBUG, OUTLINE, INVALID = -1};

struct Outline
{
	typedef std::pair<glm::vec4, float> ColorThickness;

	bool enabled;
												//color		//thickness
	std::vector<ColorThickness> colorThickness;

	bool drawOnTop = false;

	Outline() :enabled(false), colorThickness(std::vector<ColorThickness>()) {}
};

struct RenderSettings
{
	float chromaticAberrationValue = 0;
	float desaturationValue = 1;
	float vignetteIntensity = 0;
	glm::vec3 vignetteColor = glm::vec3(0, 0, 0);
	float alpha = 1;
};

struct RenderData
{
	const SpriteSource* spriteSrc;
	const Mesh* mesh;
	glm::mat4 transform;
	int frameIndex;
	glm::vec4 tintColor;
	DrawOrder drawOrder;
	Outline outline;
	bool transparent;
	std::string shader = "";
	int layer = 0;
	float DrawDepthOffset = 0;
};

struct OutlineRenderData
{
	int renderDataId;
	RenderType renderType;
	Outline::ColorThickness outlineData;
	bool drawOnTop;
};

struct LineRenderData
{
	glm::vec4 startPos;
	glm::vec4 endPos;
	glm::vec4 tintColor;
	float thickness;
	bool normalize = true;
};


//******************************************************************************//
// Public constants														        //
//******************************************************************************//

//******************************************************************************//
// Public structures													        //
//******************************************************************************//