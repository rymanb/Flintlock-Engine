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
LearnOpenGl licesnse: https://creativecommons.org/licenses/by/4.0/legalcode
*/

#pragma once
#include "stdafx.h"
#include "FLShaderManager.h"
#include "rapidjson/prettywriter.h"
#include "Stream.h"
#include <filesystem>


void FLShaderManager::Init()
{
	LoadShaders();
}

void FLShaderManager::Shutdown()
{
	for (std::pair<Shader*, std::string> shader : shaders)
	{
		delete shader.first;
	}
}

Shader* FLShaderManager::Get(std::string name)
{
	for (std::pair<Shader*, std::string> shader : shaders)
	{
		if (shader.second == name)
			return shader.first;
	}
	Trace::log("Unable to find shader!\n");
	return nullptr;
}

void FLShaderManager::LoadShaders()
{
	// Create path to file
	std::string fileP = std::string("./Data/Shaders/") + std::string("paths") + std::string(".json");

	// Open file
	Stream file;
	file.Open(fileP);

	// Open it as a Json document
	rapidjson::Document doc;
	rapidjson::IStreamWrapper is(*file.File());

	// Parse it into Document
	doc.ParseStream(is);

	// Make sure file is open
	if (file.File()->is_open())
	{
		// And no parse errors
		if (!doc.HasParseError())
		{
			rapidjson::Value& list = doc["list"];  // Object array

			for (rapidjson::SizeType i = 0; i < list.Size(); i++)
			{
				shaderPaths.push_back(list[i]["path"].GetString());
			}
		}
	}

	file.Close();

	// Init each scene in path list and read its objects
	for (auto& path : shaderPaths)
	{
		Shader* newShader = new Shader();
		newShader->Read(path);
		shaders.push_back({ newShader, newShader->mName });
	}
}

void FLShaderManager::NewShader(std::string name)
{
	{
		// Create path to shader folder
		std::string fileP = std::string("./Data/Shaders/") + name + std::string(".json");
		Stream file;
		file.OpenTruc(fileP);

		rapidjson::StringBuffer sb;
		rapidjson::PrettyWriter<rapidjson::StringBuffer> writer(sb);

		writer.StartObject();
		writer.Key("name");
		writer.String(name.c_str());

		writer.Key("vertex");
		std::string vertexPath = name + std::string("V");
		writer.String(vertexPath.c_str());

		writer.Key("fragment");
		std::string fragmentPath = name + std::string("F");
		writer.String(fragmentPath.c_str());

		writer.EndObject();

		file.WriteToken(sb.GetString());
		file.Close();
	}
	
	
	
	// Create path to default shader
	std::string defaultF = std::string("./Data/Shaders/Data/defaultF.glsl");
	std::string defaultV = std::string("./Data/Shaders/Data/defaultV.glsl");
	
	// Create path to new shader
	std::string newF = std::string("./Data/Shaders/Data/") + name + std::string("F.glsl");
	std::string newV = std::string("./Data/Shaders/Data/") + name + std::string("V.glsl");
	
	// Copy default shader to new shader using filesystem
	std::filesystem::copy(defaultF, newF);
	std::filesystem::copy(defaultV, newV);

	{

		// serialize new shader path to paths.json

		std::string fileP = std::string("./Data/Shaders/") + std::string("paths") + std::string(".json");

		Stream file;
		file.OpenTruc(fileP);

		rapidjson::StringBuffer sb;
		rapidjson::PrettyWriter<rapidjson::StringBuffer> writer(sb);

		writer.StartObject();

		writer.Key("list");
		writer.StartArray();

		for (auto& s : shaders)
		{
			writer.StartObject();
			writer.Key("path");
			writer.String(s.second.c_str());
			writer.EndObject();
		}

		writer.StartObject();
		writer.Key("path");
		writer.String(name.c_str());
		writer.EndObject();
		
		writer.EndArray();
		writer.EndObject();

		file.WriteToken(sb.GetString());
		file.Close();
		
		
	}

	// Init new shader
	//Shutdown();
	shaders.clear();
	shaderPaths.clear();
	Init();
	
	
	
}

void FLShaderManager::Reload()
{
	shaders.clear();
	shaderPaths.clear();
	Init();
}

std::vector<std::string> FLShaderManager::GetShaderList()
{
	std::vector<std::string> shaderList;
	for (std::pair<Shader*, std::string> shader : shaders)
	{
		shaderList.push_back(shader.second);
	}
	return shaderList;
}
