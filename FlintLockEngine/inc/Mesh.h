#pragma once
#include "stdafx.h"
#include "Core.h"
#include "VAO.h"
#include "Texture.h"

class SpriteSource;

class FL_API Mesh
{
public:
	enum class MeshType { TRI, QUAD, QUADCOLOR, INVALID = -1 };
	Mesh() :name("error"), meshType(MeshType::INVALID), mVAO(VAO()) {}
	Mesh(MeshType meshType, std::string name, float xHalfSize, float yHalfSize, int uRows, int vCols, float* meshColor);
	Mesh(MeshType meshType, std::string name, float xHalfSize, float yHalfSize, int uRows, int vCols);

	int GetRows();
	int GetCols();
	
	void Read(rapidjson::Value& component);

	void render(SpriteSource* spriteSrc);
	void renderTextureID(unsigned int ID, unsigned int ID1 = 0);
private:
	//name of the mesh, ie "1x1", "2x2", "3x6"
	std::string name;

	MeshType meshType;

	//vertex array object that holds mesh data
	VAO mVAO;

	//size of mesh
	float xHalfSize = 0;
	float yHalfSize = 0;

	//number of rows and cols in texture
	int uRows = 0;
	int vCols = 0;

	float color[4] = {0.0f, 0.0f, 0.0f, 0.0f};
};