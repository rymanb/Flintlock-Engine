//------------------------------------------------------------------------------
//
// File Name:	Texture.cpp
// Author(s):	Cyrus Bozorgzad 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#include "stdafx.h"
#include "Texture.h"
#include <stb/stb_image.h>
#include "Trace.h"
#include "FLEngine.h"
/*
Code adapted from https://learnopengl.com
Made by Joey de Vries https://twitter.com/JoeyDeVriez
LearnOpenGl licesnse: https://creativecommons.org/licenses/by/4.0/legalcode
*/

void Texture::Load()
{


	// load image, create texture and generate mipmaps
	// The FileSystem::getPath(...) is part of the GitHub repository so we can find files on any IDE/platform; replace it with your own image path.



	mData = stbi_load(filePath.c_str(), &mWidth, &mHeight, &mBPP, 4);



	mLoaded = true;

}

//! Constructor for the texture class
//! \params const std::string fp : file path to the src image used for texture

Texture::Texture(const std::string_view fp) 
	: ID(0), filePath("default"), mWidth(0), mHeight(0), mBPP(0)
{


	//generate texture ID and bind
	glGenTextures(1, &ID);
	filePath = fp;
	
	//Load();


	FLEngine::Instance().Get<FLSys>()->AddTask([this]()
		{
			Load();
		});





}

void Texture::Validate()
{
	if (mLoaded)
	{
		use();
		if (mData)
		{

			//default wrapping and filtering settings
			wfSettings[WRAPS] = GL_REPEAT;
			wfSettings[WRAPT] = GL_REPEAT;
			wfSettings[MINFILTER] = GL_NEAREST;
			wfSettings[MAGFILTER] = GL_NEAREST;
			applyWFSettings();
			glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, mWidth, mHeight, 0, GL_RGBA, GL_UNSIGNED_BYTE, mData);
			glGenerateMipmap(GL_TEXTURE_2D);
		}
		else
		{
			//Trace::log("Failed to load texture\n");
		}
		mLoaded = false;


		stbi_image_free(mData);
		remove();

	}
}

void Texture::use(unsigned int slot)
{


	
	glActiveTexture(GL_TEXTURE0 + slot);
	glBindTexture(GL_TEXTURE_2D, ID);


}

void Texture::remove()
{


	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, 0);



}

//! Applies the current wrapping and filter settings to the texture
void Texture::applyWFSettings()
{
	// set texture wrapping to GL_REPEAT (default wrapping method)
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, wfSettings[WRAPS]);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, wfSettings[WRAPT]);
	// set texture filtering parameters


		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	
}

//! \returns the id of the texture
const unsigned int Texture::getID()
{
	if (mLoaded)
	{
		use();
		if (mData)
		{

			//default wrapping and filtering settings
			wfSettings[WRAPS] = GL_REPEAT;
			wfSettings[WRAPT] = GL_REPEAT;
			wfSettings[MINFILTER] = GL_NEAREST_MIPMAP_LINEAR;
			wfSettings[MAGFILTER] = GL_NEAREST_MIPMAP_LINEAR;
			applyWFSettings();
			// set mipmapping
			
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, 7);
			
			glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, mWidth, mHeight, 0, GL_RGBA, GL_UNSIGNED_BYTE, mData);
			
			// Generate mipmaps 0-7
			glGenerateMipmap(GL_TEXTURE_2D);
			
		}
		else
		{
			//Trace::log("Failed to load texture\n");
		}
		mLoaded = false;


		stbi_image_free(mData);
		remove();

	}
	
	return ID;
}

void Texture::SetDimensions(glm::uvec2 dims)
{
	if (mWidth == 0 && mHeight == 0)
	{
		glGenTextures(1, &ID);
		applyWFSettings();
	}

	glBindTexture(GL_TEXTURE_2D, ID);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, dims.x, dims.y, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
	glGenerateMipmap(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, 0);
	mWidth = dims.x;
	mHeight = dims.y;
}
