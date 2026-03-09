//------------------------------------------------------------------------------
//
// File Name:	Shader.h
// Author(s):	Cyrus Bozorgzad 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#ifndef SHADER_H
#define SHADER_H

#include "stdafx.h"
#include "Core.h"
#include <string>
#include <fstream>
#include <sstream>
#include <iostream>

/*
Code adapted from https://learnopengl.com
Made by Joey de Vries https://twitter.com/JoeyDeVriez\
LearnOpenGl licesnse: https://creativecommons.org/licenses/by/4.0/legalcode
*/

struct ShaderSource
{
	unsigned int type;
	std::string source;
};

class FL_API Shader
{
public:
	//! ID used to identify shader
	unsigned int ID;

	glm::mat4 mProjection;

	//! Default constructor for Shader
	Shader() 
		: ID(0), mName("unintialized"), mFP("unintialized"), mProjection(glm::mat4(1.0f))
	{
	}

	//! Constructor for Shader
	//! \param const char* vertexPath - filepath for vertex shader .glsl, const char* fragmentPath - filepath for fragment shdaer .glsl
	Shader(const char* vertexPath, const char* fragmentPath);

	void Read(std::string path);
	
	//! activates the shader for use
	void use() const;

	void remove() const;

	//! used to set a bool uniform in the shader
	//! \param const std::string& name - name of the uniform, bool value - value you are setting
	void setBool(const std::string& name, bool value) const;
	//! used to set a int uniform in the shader
	//! \param const std::string& name - name of the uniform, float value - value you are setting
	void setInt(const std::string& name, int value) const;
	//! used to set a float uniform in the shader
	//! \param const std::string& name - name of the uniform, float value - value you are setting
	void setFloat(const std::string& name, float value) const;

	void setFloat2v(const std::string& name, const GLfloat* vector) const;

	void setVec4(const std::string& name, const glm::vec4 vector) const;

	void setMat4(const std::string& name, const glm::mat4 matrix) const;

	void setFullTransform(glm::mat4 model,glm::mat4 view, glm::mat4 projection) const;

	void setTextureOffset(float uSize, float vSize) const;
	//!error checks a given shader or shader program
	//! \param unsigned int shader - shader ID, bool isProgram - does shader ID belong to program
	void check(unsigned int shader, bool isProgram) const;

	friend class FLShaderManager;
private:
	void Init(std::vector<ShaderSource> shaders);
	std::string mName;
	std::string mFP;

	std::vector<ShaderSource> mShaders;
};

#endif