//------------------------------------------------------------------------------
//
// File Name:	SquareMesh.cpp
// Author(s):	Cyrus Bozorgzad 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#include "stdafx.h"
#include "SquareMesh.h"
#include "VBO.h"
#include "EBO.h"

SquareMesh::SquareMesh(float xHalfSize, float yHalfSize, int uRows, int vCols, glm::vec4 meshColor)
{
		std::vector<VBO::Vertex> vertices;
		std::vector<Layout> meshLayouts;

		meshLayouts.push_back({ 3, GL_FLOAT, 3 * sizeof(float) });
		meshLayouts.push_back({ 4, GL_FLOAT, 4 * sizeof(float) });
		meshLayouts.push_back({ 2, GL_FLOAT, 2 * sizeof(float) });

		vertices.push_back({ glm::vec3(xHalfSize, yHalfSize, 0), meshColor, glm::vec2(1.0f / vCols, 0) });
		vertices.push_back({ glm::vec3(xHalfSize, -yHalfSize, 0), meshColor, glm::vec2(1.0f / vCols, 1.0f / uRows) });
		vertices.push_back({ glm::vec3(-xHalfSize, -yHalfSize, 0), meshColor, glm::vec2(0, 1.0f / uRows) });
		vertices.push_back({ glm::vec3(-xHalfSize, yHalfSize, 0), meshColor, glm::vec2(0,0) });

		//vertices.push_back({ glm::vec3(xHalfSize, yHalfSize, 0), meshColor, glm::vec2(1.0f / vCols, 1.0f / uRows) });
		//vertices.push_back({ glm::vec3(xHalfSize, -yHalfSize, 0), meshColor, glm::vec2(1.0f / vCols, 0.0f) });
		//vertices.push_back({ glm::vec3(-xHalfSize, -yHalfSize, 0), meshColor, glm::vec2(0.0f, 0.0f) });
		//vertices.push_back({ glm::vec3(-xHalfSize, yHalfSize, 0), meshColor, glm::vec2(0.0f, 1.0f / uRows) });

		mVBO = VBO(vertices, meshLayouts);

		std::vector<EBO::Face> faces;

		faces.push_back({ 0,2,1 });
		faces.push_back({ 0,3,2 });

		mEBO = EBO(faces, GL_TRIANGLES);
}


SquareMesh::~SquareMesh()
{
}