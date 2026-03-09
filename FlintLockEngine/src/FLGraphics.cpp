//------------------------------------------------------------------------------
//
// File Name:	FLGraphics.cpp
// Author(s):	Cyrus Bozorgzad 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

/*
Code adapted from https://learnopengl.com
Made by Joey de Vries https://twitter.com/JoeyDeVriez\
LearnOpenGl licesnse: https://creativecommons.org/licenses/by/4.0/legalcode
*/

#include "stdafx.h"
#include "FLSystem.h"
#include "FLGraphics.h"
#include "Shader.h"
#include "Texture.h"
#include "VAO.h"
#define STB_IMAGE_IMPLEMENTATION
#include <stb/stb_image.h>
#include "FLInput.h"
#include "SpriteSource.h"
#include "Sprite.h"
#include "Camera.h"
#include "FLEngine.h"
#include "FLMeshManager.h"
#define _USE_MATH_DEFINES
#include <math.h>'
#include "FLSpriteSourceManager.h"
#include "FLShaderManager.h"
#include "FrameBuffer.h"
#include "FLTime.h"
#include "FLRenderer.h"
#include "FLCameraController.h"
#include "BezierCurve.h"
#include "FLNavigationMesh.h"
#include "FLEventList.h"

#define nice 69
static GLenum glError;
#define GL(function) \
while(glGetError() != GL_NO_ERROR); \
function; \
glError = glGetError(); \
if(glError != GL_NO_ERROR) \
{ \
  std::cout << "OpenGL Error [" << glError << "]" << std::endl;\
  assert(false);\
} \


int blurPasses = 1;
bool bloom = false;
bool drawDepth = false;
float cutoff = 0.5f;
float bloomValue = .15f;

Camera* mainCam;

GLFWwindow* FLGfx::InitWindow(FLSysInitInfo* sysInfo)
{
	return glfwGetCurrentContext();
}

void FLGfx::Init()
{

	GLFWwindow* window = glfwGetCurrentContext();
	int winWidth, winHeight;
	glfwGetWindowSize(window, &winWidth, &winHeight);
	mWinWidth = winWidth;
	mWinHeight = winHeight;
	
	mFramebuffers.insert({ "sceneBuffer", FrameBuffer(winWidth, winHeight) });
	mFramebuffers.insert({ "lightingBuffer", FrameBuffer(winWidth, winHeight) });
	mFramebuffers.insert({ "blurVBuffer", FrameBuffer(winWidth, winHeight) });
	mFramebuffers.insert({ "brightFilterBuffer", FrameBuffer(winWidth, winHeight) });
	mFramebuffers.insert({ "blurHBuffer", FrameBuffer(winWidth, winHeight) });

	// Subscribes for pausing and resuming
	
	//Draw::Init();
	Action<int>& pauseEvent = EventList::PauseGameEvent();
	if (pauseEvent.HasCallback("PauseVignette") == false)
	{
		pauseEvent.SubscribeMember(FLGfx, PauseVignette, "PauseVignette");
	}
	if (pauseEvent.HasCallback("PauseLighting") == false)
	{
		pauseEvent.SubscribeMember(FLGfx, PauseLighting, "PauseLighting");
	}
	Action<int>& resumeEvent = EventList::ResumeGameEvent();
	if (resumeEvent.HasCallback("ResumeVignette") == false)
	{
		resumeEvent.SubscribeMember(FLGfx, ResumeVignette, "ResumeVignette");
	}
	if (resumeEvent.HasCallback("ResumeLighting") == false)
	{
		resumeEvent.SubscribeMember(FLGfx, ResumeLighting, "ResumeLighting");
	}

}

void FLGfx::Update()
{

	if (Input::KeyReleased(GLFW_KEY_PAGE_DOWN))
	{
		mHideUI = !mHideUI;
	}

	GLFWwindow* window = glfwGetCurrentContext();
	int winWidth, winHeight;
	glfwGetWindowSize(window, &winWidth, &winHeight);

	glm::vec2 newDimensions(winWidth, winHeight);
	if (glm::vec2(mWinWidth, mWinHeight) != newDimensions)
	{
		for (auto& fb : mFramebuffers)
		{
			if (fb.second.GetDimensions() != newDimensions)
			{
				fb.second.Resize(newDimensions);
			}
		}
	}

	mWinWidth = (int)newDimensions.x;
	mWinHeight = (int)newDimensions.y;
}

void FLGfx::Shutdown()
{
	Action<int>& pauseEvent = EventList::PauseGameEvent();
	pauseEvent.Unsubscribe("PauseVignette");
	pauseEvent.Unsubscribe("PauseLighting");
	Action<int>& resumeEvent = EventList::ResumeGameEvent();
	resumeEvent.Unsubscribe("ResumeVignette");
	resumeEvent.Unsubscribe("ResumeLighting");
}

void FLGfx::BeginRender()
{
	mNontransparentRenderCalls.clear();
	mTransparentRenderCalls.clear();
	mDebugRenderCalls.clear();
	mOutlineRenderCalls.clear();
	mLineRenderCalls.clear();
	mUIRenderCalls.clear();

	mFramebuffers.at("sceneBuffer").ClearRender();
	mFramebuffers.at("lightingBuffer").ClearRender();
	FLEngine::Instance().Get<FLRenderer>()->ClearRender();
	lighting = false;
}

void FLGfx::EndRender()
{
	mainCam = GetParent()->Get<FLCameraController>()->GetMainCamera();

	for (int i = 0; i < mNontransparentRenderCalls.size(); ++i)
	{
		Render(mNontransparentRenderCalls[i]);
	}

	for (int i = 0; i < mTransparentRenderCalls.size(); ++i)
	{
		Render(mTransparentRenderCalls[i]);
	}

	FLRenderer::StartStencilRendering();
	for (const OutlineRenderData& outlineRenderData : mOutlineRenderCalls)
	{
		const RenderData* render = NULL;
		if (outlineRenderData.renderType == RenderType::NOTTRANSPARENT)
		{
			render = &mNontransparentRenderCalls[outlineRenderData.renderDataId];
		}
		else if (outlineRenderData.renderType == RenderType::ISTRANSPARENT)
		{
			render = &mTransparentRenderCalls[outlineRenderData.renderDataId];
		}

		RenderOutline(render->spriteSrc, render->mesh, render->transform, render->frameIndex, render->tintColor, render->drawOrder, outlineRenderData.outlineData, outlineRenderData.drawOnTop, render->transparent);
	}
	FLRenderer::EndStencilRendering();

	glDisable(GL_DEPTH);
	glClear(GL_DEPTH_BUFFER_BIT);
	for (const DebugRenderData& render : mDebugRenderCalls)
	{
		RenderDebug(render.transform, render.type, render.tintColor);
	}
	for (const LineRenderData& render : mLineRenderCalls)
	{
		RenderDebug(CalculateLineTransform(render), ColliderType::Square, render.tintColor);
	}



	if(bloom)
		ApplyPostFx();

	if (Input::KeyPressed(GLFW_KEY_J))
	{
		bloom = !bloom;
	}
	if (Input::KeyPressed(GLFW_KEY_K))
	{
		drawDepth = !drawDepth;
	}
	if (Input::KeyPressed(GLFW_KEY_HOME))
	{
		ColliderDebugDraw = !ColliderDebugDraw;
	}
	if (Input::KeyPressed(GLFW_KEY_F4))
	{
		PathfindingDebugDraw = !PathfindingDebugDraw;
	}
	if (Input::KeyPressed(GLFW_KEY_F1))
	{
		VelocityDebugDraw = !VelocityDebugDraw;
	}
	if (Input::KeyPressed(GLFW_KEY_F2))
	{
		SightDebugDraw = !SightDebugDraw;
	}

	unsigned int sceneID;

	if (lighting)
		sceneID = mFramebuffers.at("lightingBuffer").GetTextureID();
	else
		sceneID = mFramebuffers.at("sceneBuffer").GetTextureID();

	unsigned int postfx = 0;
	if (bloom)
		postfx = mFramebuffers.at("blurVBuffer").GetTextureID();
	
	// get GL_ARRAY_BUFFER from polymap
	Polymap* poly = nullptr;
	if (GetParent()->Get<FLNavigationMesh>())
		poly= GetParent()->Get<FLNavigationMesh>()->GetPolymap();

	if (poly && mRunLighting)
	{
		mFramebuffers.at("lightingBuffer").BeginRender();

		GetParent()->Get<FLRenderer>()->RenderPolymapLighting(sceneID, poly->GetTextureBufferID(), poly->GetLightBufferID());
		GetParent()->Get<FLRenderer>()->RenderPointLighting(sceneID);

		//GetParent()->Get<FLRenderer>()->RenderAA(sceneID);

		mFramebuffers.at("lightingBuffer").EndRender();

		GetParent()->Get<FLRenderer>()->RenderCombined(mRenderSettings, mFramebuffers.at("lightingBuffer").GetTextureID(), postfx, bloomValue, false);
	}
	else if(poly && !mRunLighting)
	{
		GetParent()->Get<FLRenderer>()->RenderCombined(mRenderSettings, sceneID, postfx, bloomValue, true	);
	}
	else
	{
		GetParent()->Get<FLRenderer>()->RenderCombined(mRenderSettings, sceneID, postfx, bloomValue, false);
	}
	if (!mHideUI)
	{
		for (const std::pair<int, RenderData> render : mUIRenderCalls)
		{
			RenderToMainFramebuffer(render.second, true);
		}
	}

}


void FLGfx::AddRenderCall(const RenderData& render)
{
	int id = 0;
	RenderType renderType = RenderType::INVALID;

	if (render.layer != 0)
	{
		mUIRenderCalls.emplace(std::pair<int, RenderData>(render.layer, RenderData(render)));
	}
	else
	{
		if (render.transparent)
		{
			mTransparentRenderCalls.emplace_back(RenderData(render));
			renderType = RenderType::ISTRANSPARENT;
			id = (int)mTransparentRenderCalls.size() - 1;
		}
		else
		{
			mNontransparentRenderCalls.emplace_back(RenderData(render));
			renderType = RenderType::NOTTRANSPARENT;
			id = (int)mNontransparentRenderCalls.size() - 1;
		}
		if (render.outline.enabled)
		{
			for (auto& data : render.outline.colorThickness)
			{
				mOutlineRenderCalls.emplace_back(OutlineRenderData{ id, renderType, std::make_pair(data.first, data.second), render.outline.drawOnTop });
			}
		}
	}
}

void FLGfx::AddLineRenderCall(const glm::vec4& start, glm::vec4& end, glm::vec4 tintColor, float thickness, bool normalize)
{
	mLineRenderCalls.emplace_back(LineRenderData{ start, end, tintColor, thickness, normalize});
}

void FLGfx::AddDebugRenderCall(const glm::mat4& transform, ColliderType type, glm::vec4 tintColor)
{
	mDebugRenderCalls.emplace_back(DebugRenderData{ transform, type, tintColor});
}

void FLGfx::RenderToMainFramebuffer(const RenderData& render, bool ui)
{
	glBindFramebuffer(GL_FRAMEBUFFER, 0);

	if (mainCam)
		GetParent()->Get<FLRenderer>()->RenderScene(mainCam, drawDepth, render, true, ui, mRenderSettings.alpha);

}

void FLGfx::Render(const RenderData& render)
{
	mFramebuffers.at("sceneBuffer").BeginRender();

	if(mainCam)
		GetParent()->Get<FLRenderer>()->RenderScene(mainCam, drawDepth, render, false);
	
	//BezierCurve bcurve;
	//// set the control points of the curve to a u shape
	//// draw curve in relation to camera

	//bcurve.SetControlPoints(glm::vec2(-1, -1), glm::vec2(0, 0), glm::vec2(1, 0), glm::vec2(0, 1));
	//	
	//bcurve.SetDrawCurve(true);
	//bcurve.SetThickness(10);
	////bcurve.SetDrawTangents(true);
	//bcurve.Draw();


	mFramebuffers.at("sceneBuffer").EndRender();
}

void FLGfx::RenderOutline(const SpriteSource* spriteSrc, const Mesh* mesh, const glm::mat4& transform, const int& frameIndex, const glm::vec4& tintColor,
	const DrawOrder& drawOrder, const Outline::ColorThickness& outline, bool drawOnTop, const bool& transparent)
{	
	mFramebuffers.at("sceneBuffer").BeginRender();
	if (mainCam)
		GetParent()->Get<FLRenderer>()->RenderOutline(mainCam, spriteSrc, mesh, transform, frameIndex, tintColor, drawOrder, outline, drawOnTop, drawDepth);
	mFramebuffers.at("sceneBuffer").EndRender();
}

void FLGfx::RenderDebug(glm::mat4 transform, ColliderType colliderType, glm::vec4 tintColor)
{
	mFramebuffers.at("sceneBuffer").BeginRender();
	if (mainCam)
		GetParent()->Get<FLRenderer>()->RenderDebug(mainCam, transform, colliderType, tintColor);
	
	mFramebuffers.at("sceneBuffer").EndRender();
}

void FLGfx::RenderLight(glm::vec2 lightPos, float radius, float ambience, glm::vec4 color)
{
	lighting = true;
	mFramebuffers.at("lightingBuffer").BeginRender();
	if (mainCam)
		GetParent()->Get<FLRenderer>()->RenderLighting(mainCam, lightPos, radius, mFramebuffers.at("sceneBuffer").GetTextureID(), ambience, color);
	mFramebuffers.at("lightingBuffer").EndRender();
}

void FLGfx::ApplyPostFx()
{
	mFramebuffers.at("brightFilterBuffer").ClearRender();
	mFramebuffers.at("brightFilterBuffer").BeginRender();
	if(lighting)
		GetParent()->Get<FLRenderer>()->RenderBrightFilter(mFramebuffers.at("lightingBuffer").GetTextureID(), cutoff);
	else
		GetParent()->Get<FLRenderer>()->RenderBrightFilter(mFramebuffers.at("sceneBuffer").GetTextureID(), cutoff);
	mFramebuffers.at("brightFilterBuffer").EndRender();

	mFramebuffers.at("blurHBuffer").ClearRender();
	mFramebuffers.at("blurHBuffer").BeginRender();
	GetParent()->Get<FLRenderer>()->RenderBlur(mFramebuffers.at("brightFilterBuffer").GetTextureID(), true);
	mFramebuffers.at("blurHBuffer").EndRender();

	mFramebuffers.at("blurVBuffer").ClearRender();
	mFramebuffers.at("blurVBuffer").BeginRender();
	GetParent()->Get<FLRenderer>()->RenderBlur(mFramebuffers.at("blurHBuffer").GetTextureID(), false);
	mFramebuffers.at("blurVBuffer").EndRender();

	for (int i = 0; i < blurPasses; ++i)
	{
		mFramebuffers.at("blurHBuffer").ClearRender();
		mFramebuffers.at("blurHBuffer").BeginRender();
		GetParent()->Get<FLRenderer>()->RenderBlur(mFramebuffers.at("blurVBuffer").GetTextureID(), true);
		mFramebuffers.at("blurHBuffer").EndRender();

		mFramebuffers.at("blurVBuffer").ClearRender();
		mFramebuffers.at("blurVBuffer").BeginRender();
		GetParent()->Get<FLRenderer>()->RenderBlur(mFramebuffers.at("blurHBuffer").GetTextureID(), false);
		mFramebuffers.at("blurVBuffer").EndRender();
	}
}

void FLGfx::FrameBufferBeginRender(std::string name)
{
	mFramebuffers.at(name).BeginRender();
}

void FLGfx::FrameBufferEndRender(std::string name)
{
	mFramebuffers.at(name).EndRender();
}

void FLGfx::PauseVignette(int placeholder)
{
	mPausedVignetteIntensity = mRenderSettings.vignetteIntensity;
	mRenderSettings.vignetteIntensity = 0;
}

void FLGfx::ResumeVignette(int placeholder)
{
	mRenderSettings.vignetteIntensity = mPausedVignetteIntensity;
}

void FLGfx::PauseLighting(int placeholder)
{
	mPausedRunLighting = mRunLighting;
	mRunLighting = false;
}

void FLGfx::ResumeLighting(int placeholder)
{
	if (!LightingDisabled)
		mRunLighting = true;
}

glm::mat4 FLGfx::CalculateLineTransform(const LineRenderData& line)
{
	//calc mid point
	glm::vec4 vecBetween = -line.startPos + line.endPos;
	if (line.normalize)
		vecBetween = glm::normalize(vecBetween) * glm::vec4(nice);
	glm::vec4 midpoint = line.startPos + (vecBetween * .5f);

	//calc length of line
	float length = glm::length(vecBetween);

	//calc rotation (start to pos)
	float rotation = atan2f(vecBetween.y, vecBetween.x);


	//start creating final matrix
	glm::mat4 transform = glm::mat4(1);

	//scale
	transform[0][0] = length;
	transform[1][1] = line.thickness;

	//rotate
	glm::mat4 rotationMatrix = glm::mat4(1);
	rotationMatrix[0][0] = cosf(rotation);
	rotationMatrix[1][0] = -sinf(rotation);
	rotationMatrix[0][1] = sinf(rotation);
	rotationMatrix[1][1] = cosf(rotation);

	transform = rotationMatrix * transform;
	
	//translation
	glm::mat4 translationMatrix = glm::mat4(1);
	translationMatrix[3][0] = midpoint.x;
	translationMatrix[3][1] = midpoint.y;

	transform = translationMatrix * transform;

	return transform;
}

