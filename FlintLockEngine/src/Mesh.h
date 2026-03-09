//------------------------------------------------------------------------------
//
// File Name:	Mesh.h
// Author(s):	Cyrus Bozorgzad 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#pragma once
#include "stdafx.h"
#include "Core.h"
#include "VAO.h"
#include "Texture.h"
#include "Layout.h"
#include "Shader.h"
#include "VBO.h";
class SpriteSource;

class FL_API Mesh
{
public:
	enum class MeshType { TRI, QUAD, QUADCOLOR, QUADWIRE, INVALID = -1 };
	Mesh() :name("error"), meshType(MeshType::INVALID), mVAO(VAO()) {}
	Mesh(MeshType meshType, std::string name, float xHalfSize, float yHalfSize, int uRows, int vCols, float* meshColor);
	Mesh(MeshType meshType, std::string name, float xHalfSize, float yHalfSize, int uRows, int vCols);

	Mesh(std::string name, int uRows, int vCols, std::vector<VBO::Instance> instances);

	int GetRows()const;
	int GetCols()const;

	inline const Shader* GetShader() const { return mShader; }


	
	void Read(rapidjson::Value& component);

	void SetShader(Shader* newShader);

	void renderMesh();
	void render(const SpriteSource* spriteSrc, bool ui = false) const;
	void renderTextureID(unsigned int ID, unsigned int ID1 = 0);
private:
	//name of the mesh, ie "1x1", "2x2", "3x6"
	std::string name;

	MeshType meshType;

	//vertex array object that holds mesh data
	VAO mVAO;

	// hold vbo or multiple vbos
	

	//size of mesh
	float xHalfSize = 0;
	float yHalfSize = 0;

	//number of rows and cols in texture
	int uRows = 0;
	int vCols = 0;

	float color[4] = {0.0f, 0.0f, 0.0f, 0.0f};

	Shader* mShader;
};