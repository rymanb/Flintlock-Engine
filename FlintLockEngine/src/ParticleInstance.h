#pragma once
//------------------------------------------------------------------------------
//
// File Name:	Particles.h
// Author(s):	Cyrus Bozorgzad 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

//******************************************************************************//
// Includes																        //
//******************************************************************************//
#include "stdafx.h"
#include "Core.h"
#include "Module.h"
#include "Vector.h"

#define MAX_PARTICLES 200


//******************************************************************************//
// Definitions  														        //
//******************************************************************************//



//******************************************************************************//
// Public constants														        //
//******************************************************************************//

//******************************************************************************//
// Public structures													        //
//******************************************************************************//

struct ParticleInstance
{
	bool mIsReusable = true;
	bool mIsAlive = false;
	float mLifetime = 0;
	float mInitialLifetime = 0;
	glm::vec4 mTint = { 1,1,1,1 };
	unsigned int mFrameIndex = 1;
	
	float mAnimationTimer = 0;
	
	glm::vec2 mPosition = { 0,0 };
	glm::vec2 mScale = {50,50};
	glm::vec2 mAcceleration = { 0,0 };
	float mRotation = 0;
	float mAlpha = 1;

	glm::vec2 mVelocity = { 0,0 };
	glm::vec2 mOffset = { 0,0 };
	glm::vec2 mSpawnLoc = { 0,0 };
};

