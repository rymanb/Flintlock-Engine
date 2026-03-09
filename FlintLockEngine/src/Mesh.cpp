//------------------------------------------------------------------------------
//
// File Name:	Mesh.cpp
// Author(s):	Cyrus Bozorgzad 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#include "stdafx.h"
#include "Mesh.h"
#include "VAO.h"
#include "VBO.h"
#include "EBO.h"
#include "SpriteSource.h"
#include "FLEngine.h"
#include "FLShaderManager.h"
#include "SquareMesh.h"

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

Mesh::Mesh(MeshType meshType, std::string name, float xHalfSize, float yHalfSize, int uRows, int vCols, float* meshColor)
	: name(name), meshType(meshType), xHalfSize(xHalfSize), yHalfSize(xHalfSize), uRows(uRows), vCols(vCols)
{
	if (meshType == MeshType::QUAD || meshType == MeshType::QUADCOLOR)
	{
		glm::vec4 colorData = glm::vec4(*color, *(color + 1), *(color + 2), *(color + 3));
		SquareMesh mesh = SquareMesh(xHalfSize, yHalfSize, uRows, vCols, colorData);

		mVAO.AttachVBO(mesh.GetVBO());
		mVAO.AttachEBO(mesh.GetEBO());

		//mVAO.AttachVBO(*instance);

		if (mVAO.Instances())
		{
			mShader = FLEngine::Instance().Get<FLShaderManager>()->Get("instance");
		}
		else
		{
			mShader = FLEngine::Instance().Get<FLShaderManager>()->Get("default");
		}
	}
}



Mesh::Mesh(MeshType meshType, std::string name, float xHalfSize, float yHalfSize, int uRows, int vCols)
{
	float color[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
	*this = Mesh(meshType, name, xHalfSize, yHalfSize, uRows, vCols, color);
}

Mesh::Mesh(std::string name, int uRows, int vCols, std::vector<VBO::Instance> instances)
	:name(name), mShader(NULL), meshType(Mesh::MeshType::QUAD)
{
	glm::vec4 colorData = glm::vec4(*color, *(color + 1), *(color + 2), *(color + 3));
	SquareMesh mesh = SquareMesh(.5f, .5f, uRows, vCols, colorData);

	mVAO.AttachVBO(mesh.GetVBO());
	mVAO.AttachEBO(mesh.GetEBO());

	std::vector<Layout> instancesLayouts;

	instancesLayouts.push_back({ 4, GL_FLOAT, 4 * sizeof(float) });
	instancesLayouts.push_back({ 4, GL_FLOAT, 4 * sizeof(float) });
	instancesLayouts.push_back({ 4, GL_FLOAT, 4 * sizeof(float) });
	instancesLayouts.push_back({ 4, GL_FLOAT, 4 * sizeof(float) });
	instancesLayouts.push_back({ 2, GL_FLOAT, 2 * sizeof(float) });

	VBO instance = VBO(instances, instancesLayouts, true);

	mVAO.AttachVBO(instance);

	mShader = FLEngine::Instance().Get<FLShaderManager>()->Get("instance");
}

void Mesh::Read(rapidjson::Value& component)
{

}

void Mesh::SetShader(Shader* newShader)
{
	mShader = newShader;
}

int Mesh::GetRows() const
{
	return uRows;
}

int Mesh::GetCols() const
{
	return vCols;
}

void Mesh::renderMesh()
{
	GL(glBindVertexArray(mVAO.getID()));
	GL(glDrawElements(mVAO.DrawType(), mVAO.ElementCount(), GL_UNSIGNED_INT, 0));

	GL(glBindTexture(GL_TEXTURE_2D, 0));

	GL(glBindVertexArray(0));
}

void Mesh::render(const SpriteSource* spriteSrc, bool ui) const
{
	if (spriteSrc != NULL && spriteSrc->GetTexture() != NULL)
		spriteSrc->GetTexture()->use();
	
	if (ui)
	{
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	}

	GL(glBindVertexArray(mVAO.getID()));

	if (mVAO.Instances())
	{
		glDrawElementsInstanced(mVAO.DrawType(), mVAO.ElementCount(), GL_UNSIGNED_INT, 0, (GLsizei)mVAO.Instances());
	}
	else
	{
		GL(glDrawElements(mVAO.DrawType(), mVAO.ElementCount(), GL_UNSIGNED_INT, 0));
	}

	if (spriteSrc != NULL && spriteSrc->GetTexture() != NULL)
		spriteSrc->GetTexture()->remove();

	GL(glBindVertexArray(0));
}

void Mesh::renderTextureID(unsigned int ID, unsigned int ID1)
{
	GL(glActiveTexture(GL_TEXTURE0));
	GL(glBindTexture(GL_TEXTURE_2D, ID));
	glBindSampler(1, 1);


	if (ID1)
	{
		GL(glActiveTexture(GL_TEXTURE1));
		GL(glBindTexture(GL_TEXTURE_2D, ID1));
		glBindSampler(0,0);
	}	

	GL(glBindVertexArray(mVAO.getID()));
	GL(glDrawElements(mVAO.DrawType(), mVAO.ElementCount(), GL_UNSIGNED_INT, 0));

	GL(glBindTexture(GL_TEXTURE_2D, 0));

	GL(glBindVertexArray(0));
}


