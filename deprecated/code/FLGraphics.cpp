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

//Mesh* m1;
Mesh* m2;
Mesh* m3;
//Mesh* m4;
Mesh* lightingM;
//Texture t1;
//Texture t2;
//SpriteSource* headSS;
SpriteSource* torsoSS;
SpriteSource* s3;
//SpriteSource* legsSS;

bool showLight = false;
bool selfLight = false;
bool bloom = false;
float cutoff = .19f;
float bloomValue = 1.0f;

glm::vec2 bodypos;
glm::vec2 headpos;
glm::vec2 legspos;

glm::vec4 lightingpos;

int headFI = 0;
int torsoFI = 0;
int legsFI = 0;

float timer = 0;
int animationframe = 0;

enum class bodytypes {HEAD, TORSO, LEGS};

static int getFrameIndex(float degrees, bodytypes type)
{
	int frameIndex = 0;
	if (degrees > 0)
	{
		degrees = abs(degrees - 180);
		if (type == bodytypes::HEAD)
		{
			degrees += (180.0f / 16.0f);
			frameIndex = (int)(degrees / (180.0f / 8.0f));
		}
		else if (type == bodytypes::TORSO)
		{
			degrees += (180.0f / 8.0f);
			frameIndex = (int)(degrees / (180.0f / 4));
		}
		else
		{
			degrees += (180.0f / 4.0f);
			frameIndex = (int)(degrees / (180.0f / 2));
		}
	}
	else
	{
		degrees = abs(degrees);
		if (type == bodytypes::HEAD)
		{
			degrees += (180.0f / 16.0f);
			frameIndex = (int)(degrees / (180.0f / 8));
			frameIndex += 8;
		}
		else if (type == bodytypes::TORSO)
		{
			degrees += (180.0f / 8.0f);
			frameIndex = (int)(degrees / (180.0f / 4));
			frameIndex += 4;
		}
		else
		{
			degrees += (180.0f / 4.0f);
			frameIndex = (int)(degrees / (180.0f / 2));
			frameIndex += 2;
		}
	}
	return frameIndex;
}


GLFWwindow* FLGfx::InitWindow(FLSysInitInfo* sysInfo)
{
	return glfwGetCurrentContext();
}

FLGfx::FLGfx()
{

}

void FLGfx::Init()
{
	//glEnable(GL_DEPTH_TEST);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	GetParent()->Get<FLCameraController>()->AddCamera("default", glm::vec3(0.0f, 0.0f, 1.0f), 0, glm::vec3(.5f, .5f, 0.0f));
	//m1 = (*GetParent()).Get<FLMeshManager>()->GetMesh(4, 4);
	m2 = (*GetParent()).Get<FLMeshManager>()->GetMesh(12, 8);
	m3 = (*GetParent()).Get<FLMeshManager>()->GetMesh(1, 1);
	lightingM = (*GetParent()).Get<FLMeshManager>()->GetMesh(1, 1);
	//m4 = (*GetParent()).Get<FLMeshManager>()->GetMesh(4, 2);
	//m1 = Mesh(Mesh::MeshType::QUAD, "1x1", .5f, .5f, 1, 1);
	//t1 = Texture("./Data/testSpriteSheet.png");
	//t2 = Texture("./Data/TestmanSprite.png");
	torsoSS = GetParent()->Get<FLSpriteSourceManager>()->GetSpriteSource("./Data/Ch_Ani_Sp_WalkCyclePrototype1_12FPS.png", 12, 8);
	//legsSS = GetParent()->Get<FLSpriteSourceManager>()->GetSpriteSource("./Data/AnglemanLegs.png", 4, 2);
	//headSS = GetParent()->Get<FLSpriteSourceManager>()->GetSpriteSource("./Data/AnglemanHead.png", 4, 4);
	s3 = GetParent()->Get<FLSpriteSourceManager>()->GetSpriteSource("./Data/concept_environment1.png", 1,1);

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
}

void FLGfx::Update()
{
	//BeginRender();
	//GetParent()->Get<FLRenderer>()->ClearRender();
	//RenderScene();
	//EndRender();
}

void FLGfx::RenderScene()
{
	GLFWwindow* window = glfwGetCurrentContext();
	int winWidth, winHeight;
	glfwGetWindowSize(window, &winWidth, &winHeight);
	glm::mat4 camtransf = GetParent()->Get<FLCameraController>()->GetCamera("default")->GetViewTransform();
	glm::vec3 camtran = GetParent()->Get<FLCameraController>()->GetCamera("default")->GetTranslationVec3();

	glm::vec4 mouse = glm::vec4(Input::MouseX() - (winWidth / 2.0f), -(Input::MouseY() - (winHeight / 2.0f)), 0, 1);
	mouse = camtransf * mouse;


	//body transf
	auto scale = glm::scale(glm::mat4(1), glm::vec3(75, 75, 1));
	auto translate = glm::translate(glm::mat4(1), glm::vec3(bodypos.x, bodypos.y, 1));
	auto rotate = glm::rotate(glm::mat4(1), 0.0f, glm::vec3(0, 0, 1));
	glm::mat4 model = translate * rotate * scale;

	//head transf
	scale = glm::scale(glm::mat4(1), glm::vec3(75, 75, 1));
	translate = glm::translate(glm::mat4(1), glm::vec3(bodypos.x, bodypos.y, 1));
	glm::mat4 model1 = translate * scale;

	//legs transf
	scale = glm::scale(glm::mat4(1), glm::vec3(75, 75, 1));
	translate = glm::translate(glm::mat4(1), glm::vec3(bodypos.x, bodypos.y, 1));
	glm::mat4 model2 = translate * scale;

	glm::vec2 result1 = { -camtransf[3][0] + mouse.x, camtransf[3][1] - mouse.y };

	float radians1 = atan2f(result1.x, result1.y);
	float degrees1 = (radians1 * 180.0f / (float)M_PI);

	float speed = 150.0f;
	bool keydown = false;
	glm::vec2 velocity = { 0,0 };
	if (Input::KeyDown(GLFW_KEY_A))
	{
		keydown = true;
		velocity.x = -1;
	}
	if (Input::KeyDown(GLFW_KEY_D))
	{
		keydown = true;
		velocity.x = 1;
	}
	if (Input::KeyDown(GLFW_KEY_W))
	{
		keydown = true;
		velocity.y = 1;
	}
	if (Input::KeyDown(GLFW_KEY_S))
	{
		keydown = true;
		velocity.y = -1;
	}
	if (Input::KeyDown(GLFW_KEY_RIGHT))
	{
		GetParent()->Get<FLCameraController>()->GetCamera("default")->IncrementRotationXY(.5f);
	}
	if (Input::KeyDown(GLFW_KEY_LEFT))
	{
		GetParent()->Get<FLCameraController>()->GetCamera("default")->IncrementRotationXY(-.5f);
	}

	if (Input::KeyDown(GLFW_KEY_UP))
	{
		GetParent()->Get<FLCameraController>()->GetCamera("default")->IncrementZoomXY(.001f, .001f);
	}
	if (Input::KeyDown(GLFW_KEY_DOWN))
	{
		GetParent()->Get<FLCameraController>()->GetCamera("default")->IncrementZoomXY(-.001f, -.001f);
	}

	if (Input::KeyDown(GLFW_KEY_KP_SUBTRACT))
	{
		if (Input::KeyDown(GLFW_KEY_LEFT_SHIFT))
			cutoff -= .005f;
		else
			bloomValue -= .005f;
	}

	if (Input::KeyDown(GLFW_KEY_KP_ADD))
	{
		if (Input::KeyDown(GLFW_KEY_LEFT_SHIFT))
			cutoff += .005f;
		else
			bloomValue += .005f;
	}

	if (Input::KeyPressed(GLFW_KEY_I))
		selfLight = !selfLight;

	if (Input::KeyPressed(GLFW_KEY_O))
		showLight = !showLight;

	//velocity = glm::normalize(velocity);
	velocity *= speed * Time::DeltaTime();
	bodypos += velocity;
	
	if (keydown)
	{
		if (timer <= 0)
		{
			if (++animationframe > 11)
			{
				animationframe = 0;
			}
			timer = .06f;
		}
		else
			timer -= Time::DeltaTime();
	}

	headFI = getFrameIndex(degrees1, bodytypes::HEAD);
	torsoFI = getFrameIndex(degrees1, bodytypes::TORSO);
	torsoFI *= 12;
	torsoFI += animationframe;
	legsFI = getFrameIndex(degrees1, bodytypes::TORSO);

	scale = glm::scale(glm::mat4(1), glm::vec3(1920, 1080, 0));
	translate = glm::translate(glm::mat4(1), glm::vec3(0, 0, 1));
	glm::mat4 modelp = translate * scale;

	lightingpos = glm::vec4(.5f, .5f, .5f, 1);

	scale = glm::scale(glm::mat4(1), glm::vec3(winWidth, winHeight, 0));
	translate = glm::translate(glm::mat4(1), glm::vec3(0, 0, 1));
	glm::mat4 lightingModel = translate * scale;

	glm::vec3 modeltran = glm::vec3(bodypos.x, bodypos.y, 1);

	glm::vec3 dif = modeltran - camtran;
	dif *= .01f;
	camtran += dif;

	//printf("HEAD: %d --- TORSO: %d --- LEGS: %d \n", headFI, torsoFI, legsFI);

	GetParent()->Get<FLCameraController>()->GetCamera("default")->SetTranslationXY(camtran.x, camtran.y);

	glm::vec2 newDimensions(winWidth, winHeight);
	if (glm::vec2(mWinWidth, mWinHeight) != newDimensions)
	{
		for (auto fb : mFramebuffers)
		{
			if (fb.second.GetDimensions() != newDimensions)
			{
				fb.second.Resize(newDimensions);
			}
		}
	}

	mWinWidth = (int)newDimensions.x;
	mWinHeight = (int)newDimensions.y;

	/*
	//mFramebuffers.at("sceneBuffer").ClearRender();
	//mFramebuffers.at("sceneBuffer").BeginRender();
	//ScenePass(s3, modelp);
	//ScenePass(torsoSS, model, torsoFI);
	//mFramebuffers.at("sceneBuffer").EndRender();

	//mFramebuffers.at("lightingBuffer").ClearRender();
	//mFramebuffers.at("lightingBuffer").BeginRender();
	//LightingPass({ camtran.x,camtran.y }, (float)winWidth, mFramebuffers.at("sceneBuffer").GetTextureID(), .7f);
	//LightingPass({ 200,0 }, 200, mFramebuffers.at("sceneBuffer").GetTextureID());
	//LightingPass({ 700, 0 }, 300, mFramebuffers.at("sceneBuffer").GetTextureID(), 0, glm::vec4(.7f, 0.0f, 0.0f, 1.0f));
	//mFramebuffers.at("lightingBuffer").EndRender();


	//mFramebuffers.at("brightFilterBuffer").ClearRender();
	//mFramebuffers.at("brightFilterBuffer").BeginRender();
	//BrightFilterPass(mFramebuffers.at("lightingBuffer").GetTextureID());
	//mFramebuffers.at("brightFilterBuffer").EndRender();

	//mFramebuffers.at("blurHBuffer").ClearRender();
	//mFramebuffers.at("blurHBuffer").BeginRender();
	//BlurPass(mFramebuffers.at("brightFilterBuffer").GetTextureID(), true);
	//mFramebuffers.at("blurHBuffer").EndRender();
	*/

	Render(s3, modelp);
	Render(torsoSS, model, torsoFI);

	if (showLight)
	{
		RenderLight({ camtran.x,camtran.y }, (float)winWidth, .7f);
		RenderLight({ 200,0 }, 200);
	}

	if(selfLight)
		RenderLight({ model[3][0], model[3][1] }, 200);
	//RenderLight({ 200,0 }, 200, mFramebuffers.at("sceneBuffer").GetTextureID());
	//RenderLight({ 700, 0 }, 300, mFramebuffers.at("sceneBuffer").GetTextureID(), 0, glm::vec4(.7f, 0.0f, 0.0f, 1.0f));
	//RenderLighting(lightingM, { 300, 0}, 300, fb.GetTextureID());
	//Render(m4, legsSS, model2, legsFI);
	//Render(m1, headSS, model, headFI);

}

void FLGfx::BeginRender()
{
	mFramebuffers.at("sceneBuffer").ClearRender();
	mFramebuffers.at("lightingBuffer").ClearRender();
	FLEngine::Instance().Get<FLRenderer>()->ClearRender();
	lighting = false;
}

void FLGfx::EndRender()
{
	ApplyPostFx();

	if (Input::KeyDown(GLFW_KEY_J))
	{
		bloom = true;
	}
	if (Input::KeyDown(GLFW_KEY_K))
	{
		bloom = false;
	}
	unsigned int sceneID;

	if (lighting)
		sceneID = mFramebuffers.at("lightingBuffer").GetTextureID();
	else
		sceneID = mFramebuffers.at("sceneBuffer").GetTextureID();

	unsigned int postfx = 0;
	if (bloom)
		postfx = mFramebuffers.at("blurVBuffer").GetTextureID();

	GetParent()->Get<FLRenderer>()->RenderCombined(sceneID, postfx, bloomValue);

}

void FLGfx::Render(SpriteSource* spriteSrc, glm::mat4 transform, int frameIndex)
{
	mFramebuffers.at("sceneBuffer").BeginRender();
	GetParent()->Get<FLRenderer>()->RenderScene(GetParent()->Get<FLCameraController>()->GetCamera("default"), spriteSrc, transform, frameIndex);
	mFramebuffers.at("sceneBuffer").EndRender();
}

void FLGfx::RenderLight(glm::vec2 lightPos, float radius, float ambience, glm::vec4 color)
{
	lighting = true;
	mFramebuffers.at("lightingBuffer").BeginRender();
	GetParent()->Get<FLRenderer>()->RenderLighting(GetParent()->Get<FLCameraController>()->GetCamera("default"), lightPos, radius, mFramebuffers.at("sceneBuffer").GetTextureID(), ambience, color);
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
}

void FLGfx::Shutdown()
{
}
