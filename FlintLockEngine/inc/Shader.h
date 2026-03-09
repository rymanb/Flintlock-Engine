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

class FL_API Shader
{
public:
	//! ID used to identify shader
	unsigned int ID;

	glm::mat4 mProjection;

	//! Default constructor for Shader
	Shader() 
		: ID(0), mName("unintialized"), mFP("unintialized"), mVertexFP("unintialized"), mFragmentFP("unintialized"), mProjection(glm::mat4(1.0f))
	{
	}

	//! Constructor for Shader
	//! \param const char* vertexPath - filepath for vertex shader .glsl, const char* fragmentPath - filepath for fragment shdaer .glsl
	Shader(const char* vertexPath, const char* fragmentPath);

	void Read(std::string path);
	
	//! activates the shader for use
	void use();

	void remove();

	//! used to set a bool uniform in the shader
	//! \param const std::string& name - name of the uniform, bool value - value you are setting
	void setBool(const std::string& name, bool value) const;
	//! used to set a int uniform in the shader
	//! \param const std::string& name - name of the uniform, float value - value you are setting
	void setInt(const std::string& name, int value) const;
	//! used to set a float uniform in the shader
	//! \param const std::string& name - name of the uniform, float value - value you are setting
	void setFloat(const std::string& name, float value) const;

	void setFloat2v(const std::string& name, const GLfloat* vector);

	void setVec4(const std::string& name, const glm::vec4 vector);

	void setMat4(const std::string& name, const glm::mat4 matrix);

	void setFullTransform(glm::mat4 model,glm::mat4 view, glm::mat4 projection);

	void setTextureOffset(float uSize, float vSize);
	//!error checks a given shader or shader program
	//! \param unsigned int shader - shader ID, bool isProgram - does shader ID belong to program
	void check(unsigned int shader, bool isProgram);

	friend class FLShaderManager;
private:
	void Init(const char* vertexPath, const char* fragmentPath);
	std::string mName;
	std::string mFP;
	std::string mVertexFP;
	std::string mFragmentFP;
};

#endif