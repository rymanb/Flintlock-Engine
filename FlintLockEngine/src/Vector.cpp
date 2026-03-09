//------------------------------------------------------------------------------
//
// File Name:	Vector.cpp
// Author(s):	Ryman Barnett 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "Vector.h"
#include "Random.h"

glm::vec2 vector2D::glm()
{
    return glm::vec2(_x, _y);
}

//! Addition (Modifies Self)
vector2D& vector2D::operator+=(const vector2D& other)
{
	_x += (other._x);
	_y += (other._y);

	return *this;
}

//! Subtraction (Modifies Self)
vector2D& vector2D::operator-=(const vector2D& other)
{
	_x -= (other._x);
	_y -= (other._y);

	return *this;
}

//! Multiply by value (Modifies Self)
vector2D& vector2D::operator*=(const float m)
{
	_x *= m;
	_y *= m;

	return *this;
}

//! Negate (Modifies Self)
vector2D& vector2D::operator-()
{
	*this *= -1;
	return *this;
}

//! Addition
vector2D vector2D::operator+(const vector2D& other) const
{
	vector2D vec(*this);
	vec += other;

	return vec;
}

//! Subtraction
vector2D vector2D::operator-(const vector2D& other) const
{
	vector2D vec(*this);
	vec -= other;

	return vec;
}

//! Multiply by constant
vector2D vector2D::operator*(const float m) const
{
	vector2D vec(*this);
	vec *= m;

	return vec;
}

//! Dot Product
float vector2D::operator*(const vector2D& other) const
{
	return (_x * other._x) + (_y * other._y);
}


//! Equal Comparison
bool vector2D::operator==(const vector2D& other) const
{
	return ((_x == other._x) && (_y == other._y));
}

bool vector2D::Zero()
{
	return _x == 0 && _y == 0;
}

//! Length Squared of vector
float vector2D::SquareLength() const
{
	return fabs((_x * _x) + (_y * _y));
}

//! Length of vector
float vector2D::Length() const
{
	float toRoot = this->SquareLength();
	return sqrt(toRoot);
}

//! Unit/Normalized vector (Modifies Self)
vector2D& vector2D::Normalize()
{
	if (_x != 0 || _y != 0)
	{
		float magnitude = this->Length();
		_x *= 1 / magnitude;
		_y *= 1 / magnitude;
	}

	return *this;
}

vector2D& vector2D::Lerp(const vector2D& other, float lerpFactor)
{
	vector2D difference = other - *this;
	difference *= lerpFactor;
	*this += difference;
	return *this;
}

vector2D& vector2D::ScaleAdd(const vector2D& other, float scale)
{
	vector2D newVec = other * scale;
	*this = newVec + *this;

	return *this;
}

vector2D& vector2D::Scale(float scale)
{
	vector2D newVec = *this * scale;
	*this = newVec;

	return *this;
}

vector2D& vector2D::Set(float x, float y)
{
	_x = x;
	_y = y;

	return *this;
}

vector2D& vector2D::Square()
{
	_x = _x * _x;
	_y = _y * _y;

	return *this;
}

vector2D& vector2D::VecFromAngleDeg(float angle)
{
	float radians = 0;

	radians = (angle * (float)M_PI) / 180.0f;

	_x = cosf(radians);
	_y = sinf(radians);

	return *this;

}

vector2D& vector2D::VecFromAngleRad(float rad)
{

	_x = cosf(rad);
	_y = sinf(rad);

	return *this;

}

vector2D vector2D::NormalVecX()
{
	vector2D normal(_y, -_x);

	return normal;
}

vector2D vector2D::NormalVecY()
{
	vector2D normal(-_y, _x);

	return normal;
}

vector2D vector2D::Rotate(float angle)
{
	float radians = 0;

	radians = (angle * (float)M_PI) / 180.0f;
	
	float cos = std::cosf(radians);
	float sin = std::sinf(radians);

	float x = _x * cos - _y * sin;
	float y = _x * sin + _y * cos;


	return vector2D(x, y);
}

vector2D vector2D::RandomUnitVector()
{
	vector2D vec(Random::RangeFloat(-1.0f, 1.0f), Random::RangeFloat(-1.0f, 1.0f));
	vec.Normalize();
	return vec;
}
