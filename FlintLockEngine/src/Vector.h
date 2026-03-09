//------------------------------------------------------------------------------
//
// File Name:	Vector.h
// Author(s):	Ryman Barnett 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#pragma once

//******************************************************************************//
// Include		  																//
//******************************************************************************//
#include "stdafx.h"
#include "Core.h"
#define _USE_MATH_DEFINES
#include <math.h>

//******************************************************************************//
// Class		  																//
//******************************************************************************//

//! 2D vector
class __declspec(dllexport) vector2D
{
public:
	//! x value
	float _x = 0;
	//! y value
	float _y = 0;

	// Constructors
	//! Construct from values
	/*!
		\param x x value
		\param y y value
	*/
	vector2D(float x, float y) : _x(x), _y(y) {}
	//! Construct empty vector
	vector2D() = default;

	glm::vec2 glm();

	// Operators

	//! Addition (Modifies Self)
	vector2D& operator+=(const vector2D& other);

	//! Subtraction (Modifies Self)
	vector2D& operator-=(const vector2D& other);

	//! Multiply by value (Modifies Self)
	vector2D& operator*=(const float m);

	//! Negate (Modifies Self)
	vector2D& operator-();

	//! Addition
	vector2D operator+(const vector2D& other) const;

	//! Subtraction
	vector2D operator-(const vector2D& other) const;

	//! Multiply by constant
	vector2D operator*(const float m) const;

	//! Dot Product
	float operator*(const vector2D& other) const;

	//! Assignment
	vector2D& operator=(const vector2D& other) = default;

	//! Equal Comparison
	bool operator==(const vector2D& other) const;

	bool Zero();

	//! Length Squared of vector
	float SquareLength() const;

	//! Length of vector
	float Length() const;

	//! Unit/Normalized vector (Modifies Self)
	vector2D& Normalize();

	vector2D& Lerp(const vector2D& other, float lerpFactor);

	vector2D& ScaleAdd(const vector2D& other, float scale);

	vector2D& Scale(float scale);

	vector2D& Set(float x, float y);

	vector2D& Square();

	vector2D& VecFromAngleDeg(float angle);
	vector2D& VecFromAngleRad(float rad);

	vector2D NormalVecX();

	vector2D NormalVecY();

	vector2D Rotate(float angle);

	vector2D RandomUnitVector();


	float VectorToAngleDeg()
	{
		float radians = atan2f(_y, _x);
		float degrees = radians * (180.0f / (float)M_PI);

		return degrees;
	}

	float VectorToAngleRad()
	{
		float radians = atan2f(_y, _x);

		return radians;
	}

	bool VectorInSameDir(vector2D& other)
	{
		if ((this->_x > 0 && other._x > 0) ||
			(this->_x < 0 && other._x < 0) &&
			(this->_y > 0 && other._y > 0) ||
			(this->_y < 0 && other._y < 0))
		{
			return true;
		}
		else
		{
			return false;
		}
	}


	int VectorQuadrant()
	{
		if (fabsf(_x) > fabs(_y))
		{
			if (_x > 0)
			{
				return 2;
			}
			else
			{
				return 4;
			}
		}
		else
		{
			if (_y > 0)
			{
				return 1;
			}
			else
			{
				return 3;
			}
		}

	}

	int VectorOctrant()
	{
		float absx = fabsf(_x);
		float absy = fabsf(_y);
		if (_y >= 0) // top
		{
			if (_x >= 0) //top right
			{
				if (absy / absx > 1) //top of topright
				{
					return 0;
				}
				else //bot of topright
				{
					return 1;
				}
			}
			else//top left
			{
				if (absy / absx > 1) //top of topright
				{
					return 7;
				}
				else //bot of topright
				{
					return 6;
				}
			}
		}
		else//bot
		{
			if (_x >= 0)//bot right
			{
				if (absy / absx < 1) //top of botright
				{
					return 2;
				}
				else //bot of bot right
				{
					return 3;
				}
			}
			else //bot left
			{
				if (absy / absx < 1) //top of bot left
				{
					return 5;
				}
				else //bot of bot left
				{
					return 4;
				}
			}
		}
	}
};