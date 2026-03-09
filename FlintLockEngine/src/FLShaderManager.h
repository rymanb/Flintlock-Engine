//------------------------------------------------------------------------------
//
// File Name:	FLShaderManager.h
// Author(s):	Cyrus Bozorgzad 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

/*
Code adapted from https://learnopengl.com
Made by Joey de Vries https://twitter.com/JoeyDeVriez\
LearnOpenGl license: https://creativecommons.org/licenses/by/4.0/legalcode
*/
#include "stdafx.h"
#include "Core.h"
#include "Module.h"
#include "Shader.h"
#include "Trace.h"
// FLShaderManager Class
class FL_API FLShaderManager : public Module
{
public:
	void Init();
	void Update() {}
	void Shutdown();
	
	Shader* Get(std::string name);
	void LoadShaders();
	void NewShader(std::string name);
	void Reload();
	std::vector<std::string> GetShaderList();
	static std::string_view Name() { return "FLShaderManager"; }
private:
	std::vector<std::pair<Shader*, std::string>> shaders;
	std::vector<std::string> shaderPaths;
};