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
class SpriteSource;
class Mesh;

/*
Code adapted from https://learnopengl.com
Made by Joey de Vries https://twitter.com/JoeyDeVriez\
LearnOpenGl licesnse: https://creativecommons.org/licenses/by/4.0/legalcode
*/


// Graphics Class
class FL_API FLGfx: public Module
{
public:

	FLGfx();
	GLFWwindow* InitWindow(FLSysInitInfo* sysInfo);


	void Init(); // Initialize FL Graphics Engine
	void Update();
	void Shutdown();

	void BeginRender();
	void EndRender();
	void Render(SpriteSource* spriteSrc, glm::mat4 transform, int frameIndex = 0);
	void RenderLight(glm::vec2 lightPos, float radius, float ambience = 0, glm::vec4 color = glm::vec4(1.0f, 1.0f, 1.0f, 1.0f));
	void ApplyPostFx();

	void RenderScene();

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

	static std::string Name() { return "Graphics"; }
private:
	bool lighting;
	std::unordered_map<std::string, FrameBuffer> mFramebuffers;
	int mWinWidth, mWinHeight;
};