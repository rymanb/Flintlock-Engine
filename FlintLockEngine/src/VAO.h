//------------------------------------------------------------------------------
//
// File Name: VAO.h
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
#include "Core.h"
#include "VBO.h"
#include "EBO.h"
#include "Layout.h"

class FL_API VAO
{
public:

	//! Constructor for VAO
	//! \param float* vertices - vertices data, int vertNum - number of vertices passed, unsigned int* indices data, int indicesNum - number of indices passed
	VAO();
	~VAO();

	//VAO(const VAO&) = delete;
	//VAO& operator=(const VAO&) = delete;

	//VAO(VAO&& other) noexcept;
	//VAO& operator=(VAO&& rhs) noexcept;

	//! \returns the id of the VAO
	unsigned int getID() const;
	//! \returns the number of indices in EBO
	unsigned int ElementCount() const;
	unsigned int DrawType() const { return mDrawType; }
	unsigned int Instances() const { return mInstances; }


	inline void Bind() const;
	inline void Unbind() const;

	void AttachVBO(const VBO& vbo);
	void AttachEBO(const EBO& ebo);

private:
	enum class AttributePosition { POSITION, COLOR, TEXTURE, INSTPOS, INSTFRAME };

	unsigned int layoutCounter = 0;
	//! ID of the VAO
	unsigned int ID = 0;

	unsigned elementCount = 0;

	unsigned int mDrawType;

	unsigned int mInstances = 0;

};