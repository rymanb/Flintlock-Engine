//------------------------------------------------------------------------------
//
// File Name:	SquareMesh.h
// Author(s):	Cyrus Bozorgzad 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#pragma once
#include "stdafx.h"
#include "Core.h"
#include "Layout.h"
#include "VBO.h"
#include "EBO.h"

class FL_API SquareMesh
{
public:
	SquareMesh(float xHalfSize, float yHalfSize, int uRows, int vCols, glm::vec4 meshColor);
	~SquareMesh();
	VBO& GetVBO(void) { return mVBO; }
	EBO& GetEBO(void) { return mEBO; }
private:
	VBO mVBO;
	EBO mEBO;
};