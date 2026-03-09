#pragma once
//------------------------------------------------------------------------------
//
// File Name:	EBO.h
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
//******************************************************************************//
// Includes																        //
//******************************************************************************//
#include "stdafx.h"
#include "Core.h"
#include "Module.h"
#include "Layout.h"

//******************************************************************************//
// Definitions  														        //
//******************************************************************************//

class FL_API EBO
{
public:

	struct Edge
	{
		unsigned int mIndex1, mIndex2;

		Edge(int index1 = 0, int index2 = 0)
			:mIndex1(index1), mIndex2(index2) {
		}
	};
	struct Face
	{
		unsigned int mIndex1, mIndex2, mIndex3;
	};

	EBO() = default;

	EBO(const EBO&) = delete;
	EBO& operator=(const EBO&) = delete;

	EBO(EBO&& other) noexcept;
	EBO& operator=(EBO&& rhs) noexcept;
	
	template <typename T>
	EBO(std::vector<T> data, unsigned int type)
		:mCount((unsigned int)data.size() * (sizeof(T) / sizeof(unsigned int))), mType(type)
	{
			//generate buffer and bind
			glGenBuffers(1, &mID);
			glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mID);

			//set buffer data with edges given
			glBufferData(GL_ELEMENT_ARRAY_BUFFER, data.size() * sizeof(T), data.data(), GL_STATIC_DRAW);

			//clear bind
			glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
	}

	//~EBO() { glDeleteBuffers(1, &mID); }

	inline unsigned int ID() const { return mID; }

	inline void Bind() const { glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mID); }
	inline void Unbind() const { glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0); }

	inline unsigned int Count() const { return mCount; }
	inline unsigned int Type() const { return mType; }
private:
	GLuint mID = 0;
	unsigned int mCount = 0;
	unsigned int mType;
};

//******************************************************************************//
// Public constants														        //
//******************************************************************************//

//******************************************************************************//
// Public structures													        //
//******************************************************************************//