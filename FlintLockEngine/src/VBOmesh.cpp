//------------------------------------------------------------------------------
//
// File Name:	filename.cpp
// Author(s):	firstname Lastname 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

//******************************************************************************//
// Includes																        //
//******************************************************************************//
#include "stdafx.h"
#include "VBO.h"

//******************************************************************************//
// Public Variables															    //
//******************************************************************************//

//******************************************************************************//
// Function Declarations												        //
//******************************************************************************//

VBO::VBO(std::vector<Vert> vertices)
	:mVertices(vertices)
{
	//set vert count
	mVertCount = vertices.size();

	//generate buffer and bind
	glGenBuffers(1, &mID);
	glBindBuffer(GL_ARRAY_BUFFER, mID);

	//set buffer data with vertices given
	glBufferData(GL_ARRAY_BUFFER, sizeof(mVertices), &mVertices[0], GL_STATIC_DRAW);
	
	//clear bind
	glBindBuffer(GL_ARRAY_BUFFER, 0);
}
