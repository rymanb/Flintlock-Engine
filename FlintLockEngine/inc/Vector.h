#pragma once

//******************************************************************************//
// Include		  																//
//******************************************************************************//
#include "stdafx.h"
#include "Core.h"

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
	vector2D& operator+=(const vector2D& other)
	{
		_x += (other._x);
		_y += (other._y);

		return *this;
	}

	//! Subtraction (Modifies Self)
	vector2D& operator-=(const vector2D& other)
	{
		_x -= (other._x);
		_y -= (other._y);

		return *this;
	}

	//! Multiply by value (Modifies Self)
	vector2D& operator*=(const float m)
	{
		_x *= m;
		_y *= m;

		return *this;
	}

	//! Negate (Modifies Self)
	vector2D& operator-()
	{
		*this *= -1;
		return *this;
	}

	//! Addition
	vector2D operator+(const vector2D& other) const
	{
		vector2D vec(*this);
		vec += other;

		return vec;
	}

	//! Subtraction
	vector2D operator-(const vector2D& other) const
	{
		vector2D vec(*this);
		vec -= other;

		return vec;
	}

	//! Multiply by constant
	vector2D operator*(const float m) const
	{
		vector2D vec(*this);
		vec *= m;

		return vec;
	}

	//! Dot Product
	float operator*(const vector2D& other) const
	{
		return (_x * other._x) + (_y * other._y);
	}

	//! Assignment
	vector2D& operator=(const vector2D& other) = default;

	//! Equal Comparison
	bool operator==(const vector2D& other) const
	{
		return (_x == other._x && _y == other._y);
	}

	//! Length Squared of vector
	float SquareLength() const
	{
		return (_x * _x) + (_y * _y);
	}

	//! Length of vector
	float Length() const
	{
		float toRoot = this->SquareLength();
		return sqrt(toRoot);
	}

	//! Unit/Normalized vector (Modifies Self)
	vector2D& Normalize()
	{
		if (_x != 0 || _y != 0)
		{
			float magnitude = this->Length();
			_x *= 1 / magnitude;
			_y *= 1 / magnitude;
		}

		return *this;
	}

	vector2D& Lerp(const vector2D& other, float lerpFactor)
	{
		vector2D difference = *this - other;
		difference *= lerpFactor;
		*this += difference;
		return *this;
	}

	vector2D& ScaleAdd(const vector2D& other, float scale)
	{
		vector2D newVec = other * scale;
		*this = newVec + *this;

		return *this;
	}

	vector2D& Set(float x, float y)
	{
		_x = x;
		_y = y;

		return *this;
	}
};