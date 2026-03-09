//------------------------------------------------------------------------------
//
// File Name:	FLGraphics.h
// Author(s):	Cyrus Bozorgzad 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#pragma once
#include "stdafx.h"
#include "Core.h"
#include "FLSystem.h"
#include "Vector.h"
#include "Shader.h"
#include "Texture.h"
#include "FLInput.h"
#include "FLTime.h"
#include "VAO.h"
#include "FrameBuffer.h"
#include "CollisionTypes.h"
#include "GraphicsTypes.h"

class SpriteSource;
class Mesh;

/*
Code adapted from https://learnopengl.com
Made by Joey de Vries https://twitter.com/JoeyDeVriez\
LearnOpenGl licesnse: https://creativecommons.org/licenses/by/4.0/legalcode
*/


	//struct IRenderData
	//{
	//	virtual 
	//}
 //



	//struct IRenderStrategy
	//{
	//	virtual void setGLSettings() const = 0;
	//	virtual void SetUniformData(Shader* shader) const = 0;
	//	virtual void Render() const = 0;
	//	virtual void EndRender() const = 0;
	//};
 ////
	////void Render(IRenderStrategy* strategy)
	////{
 ////
	////}


// Graphics Class
class FL_API FLGfx: public Module
{
public:
	
	FLGfx() = default;
	GLFWwindow* InitWindow(FLSysInitInfo* sysInfo);

	void Init(); // Initialize FL Graphics Engine
	void Update();
	void Shutdown();

	//void Render(IRenderStrategy* render);

	void BeginRender();
	void EndRender();
	void RenderDebug(glm::mat4 transform, ColliderType colliderType, glm::vec4 tintColor);
	
	void AddRenderCall(const RenderData& render);

	void AddDebugRenderCall(const glm::mat4& transform, ColliderType type, glm::vec4 tintColor = {1,1,1,1});

	void AddLineRenderCall(const glm::vec4& start, glm::vec4& end, glm::vec4 tintColor, float thickness, bool normalize = true);
	
	void AddUIRenderCall(int layer, const RenderData& render);
	
	void Render(const RenderData& render);
	void RenderToMainFramebuffer(const RenderData& render, bool ui = false);

	void RenderOutline(const SpriteSource* spriteSrc, const Mesh* mesh, const glm::mat4& transform, const int& frameIndex, const glm::vec4& tintColor,
		const DrawOrder& drawOrder, const Outline::ColorThickness& outline, bool drawOnTop, const bool& transparent);

	void RenderLight(glm::vec2 lightPos, float radius, float ambience = 0, glm::vec4 color = glm::vec4(1.0f, 1.0f, 1.0f, 1.0f));

	void ApplyPostFx();

	void FrameBufferBeginRender(std::string name);
	void FrameBufferEndRender(std::string name);

	bool DebugDrawEnabled(void) { return ColliderDebugDraw; }
	bool SightDebugDrawEnabled(void) { return SightDebugDraw; }
	bool PathfinderDebugDrawEnabled(void) { return PathfindingDebugDraw; }
	bool VelocityDebugDrawEnabled(void) { return VelocityDebugDraw; }

	void CheckError()
	{
		// Get the current error value
		GLenum error = glGetError();
		// Check if there is an error
		if (error != GL_NO_ERROR)
		{
			// Print the error value to the console
			std::cout << "Error: " << error << std::endl;
			// Use assert to stop the program so we can see what is happening
			assert(false);
		}
	}

	void PauseVignette(int placeholder);
	void ResumeVignette(int placeholder);

	void PauseLighting(int placeholder);
	void ResumeLighting(int placeholder);

	void SetChromaticAbberationValue(float newValue) { mRenderSettings.chromaticAberrationValue = newValue; }
	void SetDesaturationValue(float newValue) { mRenderSettings.desaturationValue = newValue; }
	void SetVignetteValue(float newValue) { mRenderSettings.vignetteIntensity = newValue; }
	void SetVignetteColor(glm::vec3 newValue) { mRenderSettings.vignetteColor = newValue; }
	float GetVignetteValue() { return mRenderSettings.vignetteIntensity; }
	void SetRunLighting(bool lightingOn) { mRunLighting = lightingOn; }
	bool GetRunLighting() { return mRunLighting; }

	RenderSettings& GetRenderSettings() { return mRenderSettings; }

	static std::string_view Name() { return "Graphics"; }

	bool LightingDisabled = false;
private:

	struct DebugRenderData
	{
		glm::mat4 transform;
		ColliderType type;
		glm::vec4 tintColor;
	};

	std::vector<RenderData> mNontransparentRenderCalls;
	std::vector<RenderData> mTransparentRenderCalls;
	std::vector<OutlineRenderData> mOutlineRenderCalls;
	std::vector<LineRenderData> mLineRenderCalls;
	std::vector<DebugRenderData> mDebugRenderCalls;
	std::multimap<int, RenderData> mUIRenderCalls;
	
	glm::mat4 CalculateLineTransform(const LineRenderData& line);

	//	
	//	enum class RenderLayer
	//	{
	//		Albedo, 
	//		Transparent,
	//		Lighting,
	//		Outline
	//	}
	//	

	// 
	// 
	// ex: data[RenderLayer::Albedo].push_back(renderData);
	// 
	// [RenderLayer, vector of renderdata]
	// std::vector<std::vector<IRenderData*>> data;

	bool ColliderDebugDraw = false;
	bool VelocityDebugDraw = false;
	bool SightDebugDraw = false;
	bool PathfindingDebugDraw = false;

	bool lighting;
	std::unordered_map<std::string, FrameBuffer> mFramebuffers;
	int mWinWidth, mWinHeight;

	RenderSettings mRenderSettings;

	bool mRunLighting = true;

	bool mHideUI = false;

	// paused saved variables
	float mPausedVignetteIntensity = 0;
	bool mPausedRunLighting = false;

	struct RenderCallSorter
	{
		bool operator()(auto left, auto right)const
		{
			return left.transform[3][1] < right.transform[3][1];
		}
	};

};