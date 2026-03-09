#pragma once
//------------------------------------------------------------------------------
//
// File Name:	VBO.h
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

//******************************************************************************//
// Includes																        //
//******************************************************************************//
#include "stdafx.h"
#include "Core.h"
#include "Module.h"
#include "Layout.h"

//******************************************************************************//
// Definitions  														        //
//******************************************************************************//

class FL_API VBO
{
public:
	struct Vertex
	{
		glm::vec3 position;
		glm::vec4 color;
		glm::vec2 tex;
	};

	struct Instance
	{
		glm::mat4 transform;
		glm::vec2 uv;
		Instance(glm::mat4 t, glm::vec2 u) :transform(t), uv(u) {}
	};

	struct ParticleInst
	{
		bool mIsReusable;

		float mLifetime;
		float mRotation;
		glm::vec4 mTint;

		glm::vec2 mScale;
		glm::vec2 mVelocity;
		glm::vec2 mPosition;
	};

	VBO() = default;

	template <typename T>
	VBO(std::vector<T> data, std::vector<Layout> layouts, bool instanced = false)
		:mLayouts(layouts), mCount((unsigned int)data.size()), mInstances(instanced * (unsigned int)data.size())
	{
		//generate buffer and bind
		glGenBuffers(1, &mID);
		glBindBuffer(GL_ARRAY_BUFFER, mID);
		
		glBufferData(GL_ARRAY_BUFFER, data.size() * sizeof(T), data.data(), GL_STATIC_DRAW);
		
		//clear bind
		glBindBuffer(GL_ARRAY_BUFFER, 0);
	}

	VBO(const VBO&) = delete;
	VBO& operator=(const VBO&) = delete;

	VBO(VBO&& other) noexcept;
	VBO& operator=(VBO&& rhs) noexcept;

	inline unsigned int ID() const { return mID; }

	inline void Bind() const { glBindBuffer(GL_ARRAY_BUFFER, mID); }
	inline void Unbind() const { glBindBuffer(GL_ARRAY_BUFFER, 0); }

	inline unsigned int Count() const { return mCount; }
	inline const std::vector<Layout>& Layouts() const {return mLayouts; }
	unsigned int Stride() const;
	unsigned int Instances() const { return mInstances; }
private:
	GLuint mID = 0;
	unsigned int mCount = 0;
	std::vector<Layout> mLayouts;
	unsigned int mInstances = 0;
};

//******************************************************************************//
// Public constants														        //
//******************************************************************************//

//******************************************************************************//
// Public structures													        //
//******************************************************************************//