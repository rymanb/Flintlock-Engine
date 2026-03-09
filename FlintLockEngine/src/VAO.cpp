//------------------------------------------------------------------------------
//
// File Name:	VAO.cpp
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
#include "VAO.h"
#include "FLEngine.h"
#include "FLShaderManager.h"
#include "Layout.h"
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

//struct InstanceData
//{
//	glm::vec4 position;
//	unsigned frameIndex;
//};
//
//std::vector<InstanceData> data;

//! Constructor for VAO
//! \param float* vertices - vertices data, int vertNum - number of vertices passed, unsigned int* indices data, int indicesNum - number of indices passed
VAO::VAO()
{
	GL(glGenVertexArrays(1, &ID));
}

VAO::~VAO()
{

}

//VAO::VAO(VAO&& other) noexcept:
//	ID(other.ID),
//	elementCount(other.elementCount),
//	mDrawType(other.mDrawType),
//	mInstances(other.mInstances)
//{
//	other.ID = 0;
//}
//
//VAO& VAO::operator=(VAO&& rhs) noexcept
//{
//	ID = rhs.ID;
//	rhs.ID = 0;
//	mDrawType = rhs.mDrawType;
//	mInstances = rhs.mInstances;
//	return *this;
//}

//! \returns the id of the VAO
unsigned int VAO::getID() const
{
	return ID;
}

//! \returns the number of indices in EBO
unsigned int VAO::ElementCount() const
{
	return elementCount;
}

void VAO::AttachVBO(const VBO& vbo)
{
	Bind();
	vbo.Bind();

	mInstances += vbo.Instances();

	size_t offset = 0;
	for(const Layout& layout : vbo.Layouts())
	{
		if (layout.glType == GL_INT)
		{
			GL(glVertexAttribIPointer(layoutCounter,
				layout.count, layout.glType, vbo.Stride(), (void*)offset));
		}
		else
		{
			GL(glVertexAttribPointer(layoutCounter,
				layout.count, layout.glType, GL_FALSE, vbo.Stride(), (void*)offset));
		}

		offset += layout.size;
		GL(glEnableVertexAttribArray(layoutCounter));
		
		if (vbo.Instances())
		{
			GL(glVertexAttribDivisor(layoutCounter, 1));
		}

		layoutCounter++;
	}
	Unbind();
	vbo.Unbind();
}

inline void VAO::Bind() const
{
	glBindVertexArray(ID);
}

inline void VAO::Unbind() const
{
	 glBindVertexArray(0); 
}

void VAO::AttachEBO(const EBO& ebo)
{
	Bind();
	ebo.Bind();


	elementCount = ebo.Count();
	mDrawType = ebo.Type();

	Unbind();
	ebo.Unbind();
}
