//------------------------------------------------------------------------------
//
// File Name:	FrameBuffer.cpp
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
#include "stdafx.h"
#include "FrameBuffer.h"
#include "Trace.h"
#include "FLRenderer.h"

FrameBuffer::FrameBuffer(int width, int height, int attachments) : dimensions(width, height)
{

	glGenFramebuffers(1, &ID);
	glGenRenderbuffers(1, &rboID);
	glBindFramebuffer(GL_FRAMEBUFFER, ID);
	glBindRenderbuffer(GL_RENDERBUFFER, rboID);

	numAttachments = attachments;

	for (int i = 0; i < attachments; i++)
	{
		unsigned int newID = 0;
		glGenTextures(1, &newID);
		textureIDs.push_back(newID);
		glBindTexture(GL_TEXTURE_2D, textureIDs[i]);
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, (GLsizei)dimensions.x, (GLsizei)dimensions.y, 0, GL_RGB, GL_UNSIGNED_BYTE, NULL);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
		glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, textureIDs[i], 0);
		auto fboStatus = glCheckFramebufferStatus(GL_FRAMEBUFFER);
		if (fboStatus != GL_FRAMEBUFFER_COMPLETE)
		{
			Trace::log("FrameBuffer Error: \n" + std::to_string(fboStatus));
			assert(false);
		}
		glBindTexture(GL_TEXTURE_2D, 0);
	}
	glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, (GLsizei)dimensions.x, (GLsizei)dimensions.y);
	glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, rboID);
	glBindRenderbuffer(GL_RENDERBUFFER, 0);
	glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

FrameBuffer& FrameBuffer::Get()
{
	return *this;
}

void FrameBuffer::BeginRender()
{
	glBindFramebuffer(GL_FRAMEBUFFER, ID);
}

void FrameBuffer::EndRender()
{
	glBindFramebuffer(GL_FRAMEBUFFER, 0);
}


void FrameBuffer::ClearRender() const
{
	glBindFramebuffer(GL_FRAMEBUFFER, ID);
	FLRenderer::ClearRender();
	glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void FrameBuffer::UseTexture(unsigned int id)
{
	glBindTexture(GL_TEXTURE_2D, textureIDs[id]);
}

void FrameBuffer::RemoveTexture()
{
	glBindTexture(GL_TEXTURE_2D, 0);
}

void FrameBuffer::Resize(glm::vec2 newDimensions)
{
	dimensions = newDimensions;
	for (unsigned int i = 0; i < numAttachments; ++i)
	{
		UseTexture();
		glBindRenderbuffer(GL_RENDERBUFFER, rboID);
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, (GLsizei)newDimensions.x, (GLsizei)newDimensions.y, 0, GL_RGB, GL_UNSIGNED_BYTE, NULL);
		glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, (GLsizei)dimensions.x, (GLsizei)dimensions.y);
		glBindRenderbuffer(GL_RENDERBUFFER, 0);
		RemoveTexture();
	}
}
unsigned int FrameBuffer::GetID() const
{
	return ID;
}

unsigned int FrameBuffer::GetTextureID(unsigned int id) const
{
	return textureIDs[id];
}

glm::vec2 FrameBuffer::GetDimensions() const
{
	return dimensions;
}
