//------------------------------------------------------------------------------
//
// File Name:	Editor.cpp
// Author(s):	Ryman Barnett
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

//******************************************************************************//
// Includes																        //
//******************************************************************************//
#include "stdafx.h"
#include "FLRenderer.h"
#include "FLShaderManager.h"
#include "FLMeshManager.h"
#include "Mesh.h"
#include "SpriteSource.h"
#include "Shader.h"
#include "FLEngine.h"
#include "Camera.h"
#include "FLSpriteSourceManager.h"
#include "FLInput.h"
#include "Collider.h"
#include "Random.h"
#include "FLGraphics.h"
#include "FLNavigationMesh.h"
#include "FLTime.h"
#include "PointLight.h"
//******************************************************************************//
// Public Variables															    //
//******************************************************************************//

static float farthestZ = 5000;
static float nearestZ = -5000;

//******************************************************************************//
// Function Declarations												        //
//******************************************************************************//

void FLRenderer::InitGLSettings(void)
{
	glEnable(GL_STENCIL_TEST);
	glEnable(GL_DEPTH_TEST);
	glDepthFunc(GL_LEQUAL);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);
	glStencilFunc(GL_ALWAYS, 1, 0xFF);
}

void FLRenderer::ClearRender()
{
	glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
}

void FLRenderer::StartStencilRendering()
{
	glStencilFunc(GL_NOTEQUAL, 1, 0xFF);
	glStencilMask(0x00);
}

void FLRenderer::EndStencilRendering()
{
	glStencilMask(0xFF);
	glStencilFunc(GL_ALWAYS, 1, 0xFF);
}

void FLRenderer::SetBlendMode(BlendMode blendmode)
{
	switch (blendmode)
	{
	case BlendMode::DEFAULT:
		glBlendEquation(GL_FUNC_ADD);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
		break;

	case BlendMode::LIGHTING:
		glBlendEquation(GL_MAX);
		glBlendFunc(GL_SRC_ALPHA, GL_CONSTANT_COLOR);
		break;
	}
}

void FLRenderer::Init()
{
	InitGLSettings();
	debugCircle = GetParent()->Get<FLSpriteSourceManager>()->GetSpriteSource("debugCircle", 1, 1);
	debugRect = GetParent()->Get<FLSpriteSourceManager>()->GetSpriteSource("debugRect", 1, 1);
	debugMesh = GetParent()->Get<FLMeshManager>()->GetMesh(1, 1);
}

void FLRenderer::Update()
{
	GLFWwindow* window = glfwGetCurrentContext();
	int winWidth, winHeight;
	glfwGetWindowSize(window, &winWidth, &winHeight);
	if (mWinWidth != winWidth || mWinHeight != winHeight)
	{
		mWinWidth = winWidth;
		mWinHeight = winHeight;
	}
	if (Time::DeltaTime())
	{
		time += Time::DeltaTime();
	}
	else if(Time::EditorDt())
	{
		time += Time::EditorDt();
	}

	
}

void FLRenderer::RenderDebug(Camera* camera, glm::mat4 transform, ColliderType colliderType, glm::vec4 tintColor)
{
	SetBlendMode(BlendMode::DEFAULT);
	Shader* shader = GetParent()->Get<FLShaderManager>()->Get("default");
	shader->use();

	shader->setVec4("tintColor", tintColor);
	glm::mat4 view = camera->GetViewTransform();
	float uSize = 0;
	float vSize = 0;
	shader->setTextureOffset(uSize, vSize);
	shader->setFullTransform(transform, view, GetProjection(false));

	switch (colliderType)
	{
	case ColliderType::Square:
		debugMesh->render(debugRect);
		break;
	case ColliderType::Circle:
		debugMesh->render(debugCircle);
		break;
	}

	shader->remove(); 
}

void FLRenderer::RenderScene(Camera* camera, bool drawDepth, const RenderData& render, bool flip, bool ui, float alpha)
{
	SetBlendMode(BlendMode::DEFAULT);
	const Shader* shader = render.mesh->GetShader();
	if (render.shader != "")
	{
		Shader* inputShader = FLEngine::Instance().Get<FLShaderManager>()->Get(render.shader);
		if (inputShader != nullptr)
			shader = inputShader;
	}

	shader->use();

	shader->setVec4("tintColor", render.tintColor);
	shader->setBool("drawDepth", drawDepth);
	shader->setFloat("farthestZ", farthestZ);
	shader->setFloat("nearestZ", nearestZ);
	shader->setFloat("time", time);
	shader->setFloat("alpha", alpha);

	float inputZ = 0;

	switch (render.drawOrder)
	{
	case DrawOrder::BACKGROUND:
		inputZ = .99;
		break;
	case DrawOrder::FOREGROUND:
		inputZ = -1;
		break;
	}
	shader->setFloat("inputZ", inputZ);

	if (render.DrawDepthOffset)
		shader->setFloat("zOffset", render.DrawDepthOffset);
	else
		shader->setFloat("zOffset", 0);


	glm::mat4 view = camera->GetViewTransform();
	glm::mat4 transform = render.transform;

	shader->setFullTransform(render.transform, view, GetProjection(flip));

	float uSize = 0;
	float vSize = 0;
	if (render.spriteSrc)
		render.spriteSrc->GetUV(render.frameIndex, &uSize, &vSize);
	shader->setTextureOffset(uSize, vSize);

	if (render.outline.enabled)
	{
		glStencilFunc(GL_ALWAYS, 1, 0xFF);
		glStencilMask(0xFF);
	}
	else
	{

	}
		glStencilMask(0x00);

	if (render.mesh)
	{
		render.mesh->render(render.spriteSrc, ui);
	}
	shader->remove();
}

void FLRenderer::RenderOutline(Camera* camera, const SpriteSource* spriteSrc, const Mesh* mesh, const glm::mat4& transform, const int& frameIndex,
	const glm::vec4& tintColor, const DrawOrder& drawOrder, const Outline::ColorThickness& outline, bool drawOnTop, const bool& drawDepth)
{
	SetBlendMode(BlendMode::DEFAULT);
	const Shader* shader = Get<FLShaderManager>()->Get("outline");
	shader->use();

	shader->setBool("drawDepth", drawDepth);
	shader->setFloat("farthestZ", farthestZ);
	shader->setFloat("nearestZ", nearestZ);

	shader->setBool("drawOnTop", drawOnTop);

	shader->setVec4("outlineColor", outline.first);
	shader->setFloat("outlineThickness", 1 + outline.second);

	float inputZ = 0;
	switch (drawOrder)
	{
	case DrawOrder::BACKGROUND:
		inputZ = 1;
		break;
	case DrawOrder::FOREGROUND:
		inputZ = -1;
		break;
	}
	shader->setFloat("inputZ", inputZ);

	glm::mat4 view = camera->GetViewTransform();
	shader->setFullTransform(transform, view, GetProjection(false));

	float uSize = 0;
	float vSize = 0;
	if (spriteSrc)
		spriteSrc->GetUV(frameIndex, &uSize, &vSize);
	shader->setTextureOffset(uSize, vSize);

	if (!mesh)
		mesh = Get<FLMeshManager>()->GetMesh(1, 1);
	mesh->render(spriteSrc);
	shader->remove();
}


void FLRenderer::RenderLighting(Camera* camera, glm::vec2 lightPos, float radius, unsigned int textureID, float ambience, glm::vec4 color)
{
	SetBlendMode(BlendMode::LIGHTING);
	Shader* shader = GetParent()->Get<FLShaderManager>()->Get("lighting");
	shader->use();

	shader->setVec4("lightColor", color);
	shader->setBool("isAmbience", ambience > 0);
	if (ambience > 0)
	{
		shader->setFloat("ambience", ambience);
	}

	glm::mat4 view = camera->GetViewTransform();
	const auto translation = glm::translate(glm::mat4(1), glm::vec3(lightPos, 0));
	const auto scale = glm::scale(glm::mat4(1), glm::vec3(radius * 2, radius * 2, 1));

	shader->setVec4("lightCoords", glm::vec4(lightPos, 0, 1));
	shader->setFloat("radius", radius);
	shader->setFullTransform(translation * scale, view, GetProjection(false));

	Mesh* mesh = GetParent()->Get<FLMeshManager>()->GetMesh(1, 1);
	mesh->renderTextureID(textureID);
	shader->remove();
}

void FLRenderer::RenderBlur(unsigned int textureID, bool horizontal)
{
	SetBlendMode(BlendMode::DEFAULT);
	Shader* shader;
	if (horizontal)
		shader = GetParent()->Get<FLShaderManager>()->Get("blurHorizontal");
	else
		shader = GetParent()->Get<FLShaderManager>()->Get("blurVertical");

	shader->use();

	if (horizontal)
		shader->setFloat("targetWidth", (float)mWinWidth);
	else
		shader->setFloat("targetHeight", (float)mWinHeight);

	const auto translate = glm::mat4(1.0f);
	const auto scale = glm::scale(glm::mat4(1), glm::vec3(mWinWidth, mWinHeight, 1));
	shader->setFullTransform(translate * scale, glm::mat4(1.0f), GetProjection(false));

	Mesh* mesh = GetParent()->Get<FLMeshManager>()->GetMesh(1, 1);
	mesh->renderTextureID(textureID);
	shader->remove();
}

void FLRenderer::RenderBrightFilter(unsigned int textureID, float cutoff)
{
	SetBlendMode(BlendMode::DEFAULT);
	Shader* shader = GetParent()->Get<FLShaderManager>()->Get("brightFilter");
	shader->use();

	shader->setFloat("cutoff", cutoff);

	const auto translate = glm::mat4(1.0f);
	const auto scale = glm::scale(glm::mat4(1), glm::vec3(mWinWidth, mWinHeight, 1));
	shader->setFullTransform(translate * scale, glm::mat4(1.0f), GetProjection(false));

	Mesh* mesh = GetParent()->Get<FLMeshManager>()->GetMesh(1, 1);
	mesh->renderTextureID(textureID);
	shader->remove();
}

void FLRenderer::RenderCombined(const RenderSettings& settings, unsigned int scene, unsigned int brightfilter, float bloomValue, bool flip)
{
	SetBlendMode(BlendMode::DEFAULT);
	Shader* shader;
	shader = GetParent()->Get<FLShaderManager>()->Get("combineFilter");
	if (shader)
	{
		shader->use();

		auto texture0 = glGetUniformLocation(shader->ID, "texture0");
		auto texture1 = glGetUniformLocation(shader->ID, "texture1");

		//Then bind the uniform samplers to texture units:

		glUniform1i(texture0, 0);
		glUniform1i(texture1, 1);
		shader->setFloat("bloomValue", bloomValue);
		shader->setFloat("chromaAberrationValue", settings.chromaticAberrationValue);
		shader->setFloat("desaturationValue", settings.desaturationValue);
		shader->setFloat("vignetteIntensity", settings.vignetteIntensity);
		shader->setVec4("vignetteColor", glm::vec4(settings.vignetteColor, 1.0f));
		shader->setFloat("alpha", settings.alpha);

		const auto translate = glm::mat4(1.0f);
		glm::mat4 scale;
		if(flip)
			scale = glm::scale(glm::mat4(1), glm::vec3(mWinWidth, -mWinHeight, 1));
		else
			scale = glm::scale(glm::mat4(1), glm::vec3(mWinWidth, mWinHeight, 1));

		Polymap* map = nullptr;
		if (GetParent()->Get<FLNavigationMesh>())
		{
			map = GetParent()->Get<FLNavigationMesh>()->GetPolymap();
		}
		bool proj = true;
		if (map) proj = false;
		shader->setFullTransform(translate * scale, glm::mat4(1.0f), GetProjection(proj));

		Mesh* mesh = GetParent()->Get<FLMeshManager>()->GetMesh(1, 1);
		mesh->renderTextureID(scene, brightfilter);
		shader->remove();
	}
}

void FLRenderer::RenderPolymapLighting(unsigned int scene, unsigned int polymap, unsigned int lightmap)
{
	SetBlendMode(BlendMode::DEFAULT);
	Shader* shader;
	shader = GetParent()->Get<FLShaderManager>()->Get("polymapLighting");
	if (shader)
	{
		shader->use();

		glActiveTexture(GL_TEXTURE0);
		glBindTexture(GL_TEXTURE_2D, scene);
		glBindSampler(0, glGetUniformLocation(shader->ID, "samplers"));
		
		// poly map is an GL_ARRAY_BUFFER
		// pass it to the shader
		//glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 0, polymap);

		glm::vec4* lightMask = (glm::vec4*)GetParent()->Get<FLNavigationMesh>()->GetPolymap()->mLightBufferPtr;
		LightingData* poly = (LightingData*)GetParent()->Get<FLNavigationMesh>()->GetPolymap()->mPointBufferPtr;
		static GLsync gSync;



		static bool first = true;

		int size = 0;
		
		if (first && lightmap && polymap)
		{

			// anothe ssb for the lightmap
			//glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 1, lightmap);
			auto NDC = GetParent()->Get<FLNavigationMesh>()->GetPolymap()->GetLightPointsNDC();
			size = NDC.size();
			

			auto NDCP = GetParent()->Get<FLNavigationMesh>()->GetPolymap()->GetVisiblePointsNDC();
			//memcpy(poly, NDCP.data(), NDCP.size() * sizeof(LightingData));

			// send the POINTS to the shader ssbo
			// polymap
			glBindBuffer(GL_SHADER_STORAGE_BUFFER, polymap);
			glBufferData(GL_SHADER_STORAGE_BUFFER, NDCP.size() * sizeof(LightingData), NDCP.data(), GL_DYNAMIC_DRAW);
			glBindBuffer(GL_SHADER_STORAGE_BUFFER, 0);
			
			// lightmap
			glBindBuffer(GL_SHADER_STORAGE_BUFFER, lightmap);
			glBufferData(GL_SHADER_STORAGE_BUFFER, NDC.size() * sizeof(glm::vec4), NDC.data(), GL_DYNAMIC_DRAW);
			glBindBuffer(GL_SHADER_STORAGE_BUFFER, 0);
			
			
			

		}
		
		
		

		shader->setInt("polymapVertCount", GetParent()->Get<FLNavigationMesh>()->GetPolymap()->GetVertCount());
		shader->setInt("lightmapVertCount", size);
		shader->setFloat("ambience", GetParent()->Get<FLNavigationMesh>()->GetPolymap()->GetAmbience());

		const auto translate = glm::mat4(1.0f);
		const auto scale = glm::scale(glm::mat4(1), glm::vec3(mWinWidth, -mWinHeight, 1));
		shader->setFullTransform(translate * scale, glm::mat4(1.0f), GetProjection(false));
		Mesh* mesh = GetParent()->Get<FLMeshManager>()->GetMesh(1, 1);

		Camera* camera = GetParent()->Get<FLCameraController>()->GetMainCamera();
		if(camera)
			shader->setMat4("camera", camera->GetViewTransform());

		mesh->renderMesh();

		shader->remove();
	}
}

void FLRenderer::RenderAA(unsigned int scene)
{
	SetBlendMode(BlendMode::DEFAULT);
	Shader* shader;
	shader = GetParent()->Get<FLShaderManager>()->Get("fxaa");
	if (shader)
	{
		shader->use();

		glActiveTexture(GL_TEXTURE0);
		glBindTexture(GL_TEXTURE_2D, scene);
		glBindSampler(0, glGetUniformLocation(shader->ID, "tex0"));

		const auto translate = glm::mat4(1.0f);
		const auto scale = glm::scale(glm::mat4(1), glm::vec3(mWinWidth, -mWinHeight, 1));
		shader->setFullTransform(translate * scale, glm::mat4(1.0f), GetProjection(false));
		Mesh* mesh = GetParent()->Get<FLMeshManager>()->GetMesh(1, 1);
		
		shader->setFloat("rt_w", mWinWidth);
		shader->setFloat("rt_h", mWinHeight);

		Camera* camera = GetParent()->Get<FLCameraController>()->GetMainCamera();
		if (camera)
			shader->setVec4("posPos", { camera->GetTranslationVec3(), 1.0f });

		mesh->renderMesh();

		shader->remove();
	}
}

void FLRenderer::RenderPointLighting(unsigned int scene)
{
	SetBlendMode(BlendMode::DEFAULT);
	Shader* shader;
	shader = GetParent()->Get<FLShaderManager>()->Get("pointLighting");
	if (shader)
	{
		shader->use();

		glActiveTexture(GL_TEXTURE0);
		glBindTexture(GL_TEXTURE_2D, scene);
		glBindSampler(0, glGetUniformLocation(shader->ID, "samplers"));

		// poly map is an GL_ARRAY_BUFFER
		// pass it to the shader
		//glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 0, polymap);

		Light* light = (Light*)PointLight::Instance().mLightBufferPtr;


		auto NDCP = PointLight::Instance().GetNDCPoints();

		for (int i = 0; i < NDCP.size(); i++)
		{
			light[i].position = NDCP[i].position;
			light[i].color = NDCP[i].color;
			light[i].radius = NDCP[i].radius;
		}

		shader->setInt("lightCount", NDCP.size());
		shader->setFloat("time", time);

		const auto translate = glm::mat4(1.0f);
		const auto scale = glm::scale(glm::mat4(1), glm::vec3(mWinWidth, -mWinHeight, 1));
		shader->setFullTransform(translate * scale, glm::mat4(1.0f), GetProjection(false));
		Mesh* mesh = GetParent()->Get<FLMeshManager>()->GetMesh(1, 1);

		Camera* camera = GetParent()->Get<FLCameraController>()->GetMainCamera();
		if (camera)
			shader->setMat4("camera", camera->GetViewTransform());

		mesh->renderMesh();

		shader->remove();
	}
}

void FLRenderer::RenderStencil(unsigned int scene)
{
	StartStencilRendering();
	SetBlendMode(BlendMode::DEFAULT);
	Shader* shader;
	shader = GetParent()->Get<FLShaderManager>()->Get("stencil");

	shader->use();

	auto texture0 = glGetUniformLocation(shader->ID, "texture0");

	// Then bind the uniform samplers to texture units:
	glUniform1i(texture0, 0);

	const auto translate = glm::mat4(1.0f);
	const auto scale = glm::scale(glm::mat4(1), glm::vec3(mWinWidth, mWinHeight, 1));
	shader->setFullTransform(translate * scale, glm::mat4(1.0f), GetProjection(false));

	Mesh* mesh = Get<FLMeshManager>()->GetMesh(1, 1);
	mesh->renderTextureID(scene);
	shader->remove();
	EndStencilRendering();
}

 
glm::mat4 FLRenderer::GetProjection(bool inverted)
{
	int invertsign = 1;
	if (inverted)
		invertsign = -1;

	glm::mat4 projection = glm::ortho(
		-(mWinWidth / 2.0f), (mWinWidth / 2.0f),
		(mWinHeight / 2.0f) * invertsign, -(mWinHeight / 2.0f) * invertsign
	);

	return projection;

}



