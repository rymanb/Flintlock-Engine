//------------------------------------------------------------------------------
//
// File Name:	Shader.cpp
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
#pragma once
#include "stdafx.h"
#include "Shader.h"
#include "Stream.h"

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

void Shader::Init(std::vector<ShaderSource> shaders)
{
  std::vector<std::string> shaderCodes(shaders.size());

  std::vector<std::ifstream> files(shaders.size());

  for (std::ifstream& file : files)
  {
    file.exceptions(std::ifstream::failbit | std::ifstream::badbit);
  }

  try
  {
    for (int i = 0; i < shaders.size(); ++i)
    {
      files[i].open(shaders[i].source);
    }

    std::vector<std::stringstream> streams(shaders.size());

    // read file's buffer contents into streams

    for (int i = 0; i < shaders.size(); ++i)
    {
      streams[i] << files[i].rdbuf();
    }

    // close file handlers
    
    for (std::ifstream& file : files)
    {
      file.close();
    }

    // convert stream into string
    for (int i = 0; i < shaders.size(); ++i)
    {
      shaderCodes[i] = streams[i].str();
    }
  }
  catch (std::ifstream::failure e)
  {
    std::cout << "ERROR::SHADER::FILE_NOT_SUCCESFULLY_READ" << std::endl;
  }

  std::vector<const char*> shaderCStrs(shaders.size());

  for (int i = 0; i < shaders.size(); ++i)
  {
    shaderCStrs[i] = shaderCodes[i].c_str();
  }

  std::vector<unsigned int> shaderIDs(shaders.size());
  for (int i = 0; i < shaders.size(); ++i)
  {
    GL(shaderIDs[i] = glCreateShader(shaders[i].type));
    GL(glShaderSource(shaderIDs[i], 1, &shaderCStrs[i], NULL));
    GL(glCompileShader(shaderIDs[i]));
    check(shaderIDs[i], false);
  }

  GL(ID = glCreateProgram());
  for (int i = 0; i < shaders.size(); ++i)
  {
    GL(glAttachShader(ID, shaderIDs[i]));
  }
  GL(glLinkProgram(ID));
  check(ID, true);

  for (int i = 0; i < shaders.size(); ++i)
  {
    glDeleteShader(shaderIDs[i]);
  }
}

////! Constructor for Shader
////! \param const char* vertexPath - filepath for vertex shader .glsl, const char* fragmentPath - filepath for fragment shdaer .glsl
//Shader::Shader(const char* vertexPath, const char* fragmentPath): mProjection(glm::mat4(1.0f))
//{
//  Init(vertexPath, fragmentPath);
//}

void Shader::Read(std::string path)
{
  // Create path to file
  std::string fileP = std::string("./Data/Shaders/") + path + std::string(".json");
  mFP = fileP;

  // Open file
  std::ifstream file(fileP);


  // Open it as a Json document
  rapidjson::Document doc;
  rapidjson::IStreamWrapper is(file);

  // Parse it into Document
  doc.ParseStream(is);

  // Make sure file is open
  if (file.is_open())
  {
    // And no parse errors
    if (!doc.HasParseError())
    {
      mName = doc["name"].GetString(); // Is the scene active
      if(doc.HasMember("vertex"))
        mShaders.push_back({GL_VERTEX_SHADER, doc["vertex"].GetString() });

      if (doc.HasMember("fragment"))
        mShaders.push_back({ GL_FRAGMENT_SHADER, doc["fragment"].GetString() });

      if (doc.HasMember("compute"))
        mShaders.push_back({ GL_COMPUTE_SHADER, doc["compute"].GetString() });
    }
    file.close();
  }

  for (ShaderSource& shader : mShaders)
  {
    shader.source = std::string("./Data/Shaders/Data/") + shader.source + std::string(".glsl");
  }
  
  Init(mShaders);
}

//! activates the shader for use
void Shader::use() const
{
  GL(glUseProgram(ID));
}

//! activates the shader for use
void Shader::remove() const 
{
  GL(glUseProgram(0));
}


//! used to set a bool uniform in the shader
 //! \param const std::string& name - name of the uniform, bool value - value you are setting
void Shader::setBool(const std::string& name, bool value) const
{
  glUniform1i(glGetUniformLocation(ID, name.c_str()), (int)value);
}

//! used to set a int uniform in the shader
//! \param const std::string& name - name of the uniform, float value - value you are setting
void Shader::setInt(const std::string& name, int value) const
{
  glUniform1i(glGetUniformLocation(ID, name.c_str()), value);
}
//! used to set a float uniform in the shader
//! \param const std::string& name - name of the uniform, float value - value you are setting
void Shader::setFloat(const std::string& name, float value) const
{
  glUniform1f(glGetUniformLocation(ID, name.c_str()), value);
}

void Shader::setMat4(const std::string& name, const glm::mat4 matrix) const
{
  glUniformMatrix4fv(glGetUniformLocation(ID, name.c_str()), 1, GL_FALSE, glm::value_ptr(matrix));
}

void Shader::setFloat2v(const std::string& name, const GLfloat* vector)const
{
  glUniform2fv(glGetUniformLocation(ID, name.c_str()), 1, vector);
}

void Shader::setVec4(const std::string& name, const glm::vec4 vector)const
{
  glUniform4fv(glGetUniformLocation(ID, name.c_str()), 1, glm::value_ptr(vector));
}


//!error checks a given shader or shader program
//! \param unsigned int shader - shader ID, bool isProgram - does shader ID belong to program
void Shader::check(unsigned int shader, bool isProgram)const
{
  int success = true;
  char infoLog[512];
  glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

  if (!success)
  {
    if (isProgram)
    {
      GL(glGetProgramInfoLog(ID, 512, NULL, infoLog));
      std::cout << "ERROR::SHADER::PROGRAM::LINKING_FAILED\n" << infoLog << std::endl;
    }
    else
    {
      GL(glGetShaderInfoLog(shader, 512, NULL, infoLog));
      std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << std::endl;
    }
    
    assert(false);
  }
}


void Shader::setTextureOffset(float uSize, float vSize)const
{
  GLfloat texOffset[2] = { 0,0 };
  texOffset[0] = uSize;
  texOffset[1] = vSize;
  setFloat2v("texOffset", texOffset);
}

void Shader::setFullTransform(glm::mat4 model, glm::mat4 view, glm::mat4 projection)const
{
  setMat4("model", model);
  setMat4("view", view);
  setMat4("projection", projection);
}
