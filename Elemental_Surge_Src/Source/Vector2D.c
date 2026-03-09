//------------------------------------------------------------------------------
//
// Filename: Vector2D.c
// Authors : Cyrus Bozorgzad
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "Vector2D.h"
#define _USE_MATH_DEFINES
#include <math.h>
#include "System.h"

//------------------------------------------------------------------------------
// Private Constants:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Private Structures:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Variables:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Private Variables:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Private Function Declarations:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------

// This function sets the coordinates of the 2D vector (pResult) to 0
void Vector2DZero(Vector2D* pResult)
{
	pResult->x = 0;
	pResult->y = 0;
}

// This function sets the coordinates of the 2D vector (pResult) to x & y
void Vector2DSet(Vector2D* pResult, float x, float y)
{
	pResult->x = x;
	pResult->y = y;
}

// In this function, pResult will be set to the opposite of pVec0 (e.g. x = -x & y = -y)
void Vector2DNeg(Vector2D* pResult, const Vector2D* pVec0)
{
	pResult->x = -(pVec0->x);
	pResult->y = -(pVec0->y);
}

// In this function, pResult will be the sum of pVec0 and pVec1 (x result = x0 + x1)
void Vector2DAdd(Vector2D* pResult, const Vector2D* pVec0, const Vector2D* pVec1)
{
	pResult->x = pVec0->x + pVec1->x;
	pResult->y = pVec0->y + pVec1->y;
}

// In this function, pResult will be the difference between pVec0 and pVec1 (specifically, pVec0 - pVec1)
void Vector2DSub(Vector2D* pResult, const Vector2D* pVec0, const Vector2D* pVec1)
{
	pResult->x = pVec0->x - pVec1->x;
	pResult->y = pVec0->y - pVec1->y;
}

// In this function, pResult will be the unit vector of pVec0
// (NOTE: Care must be taken when pResult = pVec0!)
void Vector2DNormalize(Vector2D* pResult, const Vector2D* pVec0)
{
	float length = Vector2DLength(pVec0);
	pResult->x = (1 / length) * pVec0->x;
	pResult->y = (1 / length) * pVec0->y;
}

// In this function, pResult will be the vector pVec0 scaled by the value 'scale'
void Vector2DScale(Vector2D* pResult, const Vector2D* pVec0, float scale)
{
	pResult->x = scale * pVec0->x;
	pResult->y = scale * pVec0->y;
}

// In this function, pResult will be the vector pVec0 scaled by 'scale' and added to pVec1
void Vector2DScaleAdd(Vector2D* pResult, const Vector2D* pVec0, const Vector2D* pVec1, float scale)
{
	pResult->x = (pVec0->x * scale) + pVec1->x;
	pResult->y = (pVec0->y * scale) + pVec1->y;
}

// In this function, pResult will be the vector pVec0 scaled by 'scale' and pVec1 will be subtracted from it
void Vector2DScaleSub(Vector2D* pResult, const Vector2D* pVec0, const Vector2D* pVec1, float scale)
{
	pResult->x = (pVec0->x * scale) - pVec1->x;
	pResult->y = (pVec0->y * scale) - pVec1->y;
}

// This function returns the length of the vector pVec0
float Vector2DLength(const Vector2D* pVec0)
{
	return sqrtf(Vector2DSquareLength(pVec0));
}

// This function returns the square of pVec0's length.
// NOTE: The square root function must NOT be called by this function.
float Vector2DSquareLength(const Vector2D* pVec0)
{
	return ((pVec0->x * pVec0->x) + (pVec0->y * pVec0->y));
}

// This function returns to distance between two points.
float Vector2DDistance(const Vector2D* pVec0, const Vector2D* pVec1)
{
	Vector2D result;
	Vector2DSub(&result, pVec0, pVec1);
	return Vector2DLength(&result);
}

// This function returns to distance between two points.
// NOTE: The square root function must NOT be called by this function.
float Vector2DSquareDistance(const Vector2D* pVec0, const Vector2D* pVec1)
{
	Vector2D result;
	Vector2DSub(&result, pVec0, pVec1);
	return Vector2DSquareLength(&result);
}

// This function returns the dot product between pVec0 and pVec1
float Vector2DDotProduct(const Vector2D* pVec0, const Vector2D* pVec1)
{
	return ((pVec0->x * pVec1->x) + (pVec0->y * pVec1->y));
}

// This function computes the coordinates of the unit vector represented by the angle "angle", which is in Degrees.
// Converting from degrees to radians can be performed as follows:
//	 radians = (angle * M_PI) / 180.0f
// M_PI is defined in "math.h", which may be included as follows:
//   #define _USE_MATH_DEFINES
//   #include <math.h>
void Vector2DFromAngleDeg(Vector2D* pResult, float angle)
{
	angle = (angle * (float)M_PI) / 180.0f;
	pResult->x = cosf(angle);
	pResult->y = sinf(angle);
}

// This function computes the coordinates of the unit vector represented by the angle "angle", which is in Radians.
// HINT: x = cos(angle), y = sin(angle).
void Vector2DFromAngleRad(Vector2D* pResult, float angle)
{
	pResult->x = cosf(angle);
	pResult->y = sinf(angle);
}

// This function computes the angle, in radians, of the specified vector.
// HINT: Angle (radians) = atan2f(direction Y, direction X).
// NOTE: If the pointer is NULL, then return 0.0f.
float Vector2DToAngleRad(const Vector2D* pVec)
{
	if (pVec)
		return atan2f(pVec->y, pVec->x);
	else
		return 0.0f;
}

float Vector2DToAngleDeg(const Vector2D* pVec)
{
	if (pVec)
	{
		float radians = atan2f(pVec->y, pVec->x);
		float degrees = (radians * 180.0f / (float)M_PI);

		return degrees;
	}
	else
		return 0.0f;
}


// This function sets the coordinates of the 2D vector (pResult) to x & y
void Vector2DAbsolute(Vector2D* pResult, float x, float y)
{
	pResult->x = fabsf(x);
	pResult->y = fabsf(y);
}

void Vector2DMakeFromRadScalar(Vector2D* pResult, float magnitude, float angle)
{
	pResult->x = magnitude * cosf(angle);
	pResult->y = magnitude * sinf(angle);
}

void Vector2DMakeFromDegScalar(Vector2D* pResult, float magnitude, float angle)
{
	angle = (angle * (float)M_PI) / 180.0f;
	pResult->x = magnitude * cosf(angle);
	pResult->y = magnitude * sinf(angle);
}

float Vector2DAngleBetweenRad(Vector2D* pVec0, Vector2D* pvec1)
{
	if (pVec0 && pvec1)
	{
		float radians =  acosf(Vector2DDotProduct(pVec0, pvec1) / (Vector2DLength(pVec0) * Vector2DLength(pvec1)));

		return radians;
	}

	return 0;
}


float Vector2DAngleBetweenDeg(Vector2D* pVec0, Vector2D* pvec1)
{
	if (pVec0 && pvec1)
	{
		float radians =  acosf(Vector2DDotProduct(pVec0, pvec1) / (Vector2DLength(pVec0) * Vector2DLength(pvec1)));

		float degrees = (radians * 180.0f / (float)M_PI);

		return degrees;
	}

	return 0;
}

//Lerp from pVec0 to pVec1 by a magnitude of scale (0-1) and places it into pResult
void Vector2DLerp(Vector2D* pResult, const Vector2D* start, const Vector2D* end, float percent)
{
	if (start && end)
	{
		Vector2D difference; Vector2DSub(&difference, end, start);
		Vector2DScale(&difference, &difference, percent);
		Vector2DAdd(pResult, start, &difference);
	}
}


void Vector2DCopy(Vector2D* pResult, const Vector2D* pVec0)
{
	if (pVec0)
	{
		Vector2DSet(pResult, pVec0->x, pVec0->y);
	}
}

void Vector2DApplyWindowScaling(Vector2D* pResult)
{
	Vector2D windowScale;

	windowScale = SystemGetWindowScale();

	pResult->x *= windowScale.x;
	pResult->y *= windowScale.y;
}

void Vector2DReverseWindowScaling(Vector2D* pResult)
{
	Vector2D windowScale;

	windowScale = SystemGetWindowScale();

	pResult->x /= windowScale.x;
	pResult->y /= windowScale.y;
}

void Vector2DNormalVectorY(Vector2D* pResult, Vector2D* pvec0)
{
	if (pvec0)
	{
		Vector2DSet(pResult, -pvec0->y, pvec0->x);
	}
}

void Vector2DNormalVectorX(Vector2D* pResult, Vector2D* pvec0)
{
	if (pvec0)
	{
		Vector2DSet(pResult, pvec0->y, -pvec0->x);
	}
}

bool Vector2DEqual(Vector2D* pvec0, Vector2D* pvec1)
{
	if ((pvec0->x == pvec1->x && pvec0->y == pvec1->y))
	{
		return true;
	}
	return false;
}

//------------------------------------------------------------------------------
// Private Functions:
//------------------------------------------------------------------------------

