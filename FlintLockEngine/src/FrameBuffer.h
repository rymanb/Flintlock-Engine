//------------------------------------------------------------------------------
//
// File Name:	FrameBuffer.h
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

class FL_API FrameBuffer
{
public:
	FrameBuffer() = default;
	FrameBuffer(int width, int height, int attachments = 1);

	FrameBuffer& Get();

	void BeginRender();
	void EndRender();
	void ClearRender() const;
	void UseTexture(unsigned int id = 0);
	void RemoveTexture();
	void Resize(glm::vec2 newDimensions);
	unsigned int GetID() const;
	unsigned int GetTextureID(unsigned int id = 0) const;
	glm::vec2 GetDimensions() const;
private:
	unsigned int ID;
	unsigned int rboID;
	unsigned int numAttachments;
	std::vector<unsigned int> textureIDs;
	glm::vec2 dimensions;
};