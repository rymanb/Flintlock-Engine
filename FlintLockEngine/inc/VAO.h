#pragma once
#include "stdafx.h"
#include "Core.h"


class FL_API VAO
{
public:
	//! Default constructor for VAO
	VAO() : ID(0), vboID(0), eboID(0), vNum(0), iNum(0)
	{
	}

	//! Constructor for VAO
	//! \param float* vertices - vertices data, int vertNum - number of vertices passed, unsigned int* indices data, int indicesNum - number of indices passed
	VAO(float* vertices, int vertNum, unsigned int* indices, int indicesNum);

	//! \returns the id of the VAO
	unsigned int getID();

	//! \returns the number of vertices in VBO
	unsigned int getVerticesNum();

	//! \returns the number of indices in EBO
	unsigned int getIndicesNum();
private:
	//! ID of the VAO
	unsigned int ID;
	//! ID of the vbo
	unsigned int vboID;
	//! ID of the ebo
	unsigned int eboID;

	//number of vertices
	unsigned int vNum;

	//number of indices
	unsigned int iNum;
};