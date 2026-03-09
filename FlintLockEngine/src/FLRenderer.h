#pragma once
//------------------------------------------------------------------------------
//
// File Name:	FLRenderer.h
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
#include "SpriteSource.h"
#include "Mesh.h"
#include "Camera.h"
#include "Texture.h"
#include "CollisionTypes.h"
#include "GraphicsTypes.h"
//******************************************************************************//
// Definitions  														        //
//******************************************************************************//


class FL_API FLRenderer : public Module
{
public:
	void Init();
	void Update();
	void Shutdown()  {}

	glm::mat4 GetProjection(bool inverted);

	friend class FLGfx;

	static std::string_view Name() { return "FLRenderer"; }
private:
	int mWinWidth, mWinHeight;
	enum class BlendMode { DEFAULT, LIGHTING };
	void RenderDebug(Camera* camera, glm::mat4 transform, ColliderType colliderType, glm::vec4 tintColor);
	void RenderScene(Camera* camera, bool drawDepth, const RenderData& render, bool flip, bool ui = false, float alpha = 1);
	void RenderOutline(Camera* camera, const SpriteSource* spriteSrc, const Mesh* mesh, const glm::mat4& transform, const int& frameIndex,
		const glm::vec4& tintColor, const DrawOrder& drawOrder, const Outline::ColorThickness& outline,bool drawOnTop, const bool& drawDepth = false);
	void RenderLighting(Camera* camera, glm::vec2 lightPos, float radius, unsigned int textureID, float ambience, glm::vec4 color);
	void RenderBlur(unsigned int textureID, bool horizontal);
	void RenderBrightFilter(unsigned int textureID, float cutoff);
	void RenderCombined(const RenderSettings& settings, unsigned int scene, unsigned int brightfilter, float bloomValue, bool flip);
	void RenderPolymapLighting(unsigned int scene, unsigned int polymap, unsigned int lightmap);
	void RenderAA(unsigned int scene);
	void RenderPointLighting(unsigned int scene);
	void RenderStencil(unsigned int stencil);
	void SetBlendMode(BlendMode blendmode);

	static void StartStencilRendering();
	static void EndStencilRendering();

	static void ClearRender();
	static void InitGLSettings(void);

	SpriteSource* debugRect;
	SpriteSource* debugCircle;

	Mesh* debugMesh;

	float time = 0;

	friend FrameBuffer;
	friend class FLNavigationMesh;
	friend class ParticleEmitter;
};


//******************************************************************************//
// Public constants														        //
//******************************************************************************//

//******************************************************************************//
// Public structures													        //
//******************************************************************************//