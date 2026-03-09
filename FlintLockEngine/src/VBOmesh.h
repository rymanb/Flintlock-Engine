#pragma once
//------------------------------------------------------------------------------
//
// File Name:	filename.h
// Author(s):	First Name 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

//******************************************************************************//
// Includes																        //
//******************************************************************************//
#include "stdafx.h"
#include "Core.h"
#include "Module.h"

//******************************************************************************//
// Definitions  														        //
//******************************************************************************//

class FL_API VBO
{
public:
	struct Vert
	{
		glm::vec3 position;
		glm::vec4 color;
		glm::vec2 texture;
	};
	
	VBO() = default;
	VBO(std::vector<Vert> vertices);
	~VBO() { glDeleteBuffers(1, &mID); }

	inline void Bind() { glBindBuffer(GL_ARRAY_BUFFER, mID); }
	inline void Unbind() { glBindBuffer(GL_ARRAY_BUFFER, 0); }

	inline unsigned int GetVertCount() { return mVertCount; }
	inline std::vector<Vert> GetVertices() { return mVertices; }
private:
	GLuint mID = 0;

	int mVertCount = 0;
	std::vector<Vert> mVertices;
};

//******************************************************************************//
// Public constants														        //
//******************************************************************************//

//******************************************************************************//
// Public structures													        //
//******************************************************************************//