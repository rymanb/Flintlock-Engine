//------------------------------------------------------------------------------
//
// File Name:	Texture.h
// Author(s):	Cyrus Bozorgzad 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#pragma once
#include "stdafx.h"
#include "Core.h"

/*
Code adapted from https://learnopengl.com
Made by Joey de Vries https://twitter.com/JoeyDeVriez\
LearnOpenGl licesnse: https://creativecommons.org/licenses/by/4.0/legalcode

https://www.youtube.com/watch?v=n4k7ANAFsIQ&ab_channel=TheCherno
*/

class FL_API Texture
{
public:
	//! Default constructor for the texture class
	Texture() : ID(0), mWidth(0), mHeight(0), mData(0), mBPP(0)
	{
		wfSettings[WRAPS] = GL_REPEAT;
		wfSettings[WRAPT] = GL_REPEAT;
		wfSettings[MINFILTER] = GL_MIRRORED_REPEAT;
		wfSettings[MAGFILTER] = GL_MIRRORED_REPEAT;
	}

	//! Constructor for the texture class
	//! \params const std::string fp : file path to the src image used for texture
	Texture(const std::string_view fp);

	void use(unsigned int slot = 0);
	void remove();

	//! Applies the current wrapping and filter settings to the texture
	void applyWFSettings();

	//! \returns the id of the texture
	const unsigned int getID();

	inline int GetWidth() const { return mWidth; }
	inline int GetHeight() const { return mHeight; }
	inline std::string GetPath() const { return filePath; }

	void SetDimensions(glm::uvec2 dims);
	
	void Load();

	void Validate();

	enum WrappingFilter { WRAPS, WRAPT, MINFILTER, MAGFILTER };
private:
	//! ID used to identify texture
	unsigned int ID;

	//! filepath to source of texture
	std::string filePath;

	//! holds settings for wrapping and filtering
	unsigned int wfSettings[4];

	unsigned char* mData;

	int mWidth, mHeight, mBPP;

	bool mLoaded = false;

	bool ui = false;

};