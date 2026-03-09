//------------------------------------------------------------------------------
//
// Filename: Matrix2D.c
// Authors : Anthon Reid
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

#include "stdafx.h"


#include "Matrix2D.h"
#define _USE_MATH_DEFINES
#include <math.h>
#include "Vector2D.h"
#include "LevelOverseer.h"
#include "GameStateBossLevel.h"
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


// This function sets the matrix equal to the identity matrix.
void Matrix2DIdentity(Matrix2D* pResult)
{
	if (pResult)
	{
		for (int i = 0; i <= 2; i++)
		{
			for (int j = 0; j <= 2; j++)
			{
				if (i == j)
				{
					pResult->m[i][j] = 1;
				}
				else
				{
					pResult->m[i][j] = 0;
				}
			}
		}
	}
}

void Matrix2DApplyWindowScaling(Matrix2D* pResult)
{
	Vector2D windowScale;

	windowScale = SystemGetWindowScale();

	pResult->m[0][0] *= windowScale.x;
	pResult->m[1][1] *= windowScale.y;
	pResult->m[0][2] *= windowScale.x;
	pResult->m[1][2] *= windowScale.y;
}

// This function calculates the transpose matrix of Mtx and saves it in the result matrix.
// (NOTE: Care must be taken when pResult = pMtx.)
void Matrix2DTranspose(Matrix2D* pResult, Matrix2D* pMtx)
{

		Matrix2D temp;
		for (int i = 0; i <= 2; i++)
		{
			for (int j = 0; j <= 2; j++)
			{
				temp.m[i][j] = pMtx->m[j][i];
			}
		}


		for (int i = 0; i <= 2; i++)
		{
			for (int j = 0; j <= 2; j++)
			{
				pResult->m[i][j] = temp.m[i][j];
			}
		}
}

// This function multiplies Mtx0 with Mtx1 and saves the result in Result.
// Result = Mtx0*Mtx1
// (NOTE: Care must be taken when pResult = either pMtx0 or pMtx1.)
void Matrix2DConcat(Matrix2D* pResult, Matrix2D* pMtx0, Matrix2D* pMtx1)
{
	if (pResult && pMtx0 && pMtx1)
	{
	
		Matrix2D temp;
		for (int i = 0; i <= 2; i++)
		{
			for (int j = 0; j <= 2; j++)
			{
				temp.m[i][j] = 0;

				for (int k = 0; k <= 2; k++)
				{
					temp.m[i][j] += pMtx0->m[i][k] * pMtx1->m[k][j];
				}
			}
		}


		for (int i = 0; i <= 2; i++)
		{
			for (int j = 0; j <= 2; j++)
			{
				pResult->m[i][j] = temp.m[i][j];
			}
		}
	}

}

// This function creates a translation matrix from x & y and saves it in Result.
// (Hint: This function must initialize all matrix values.)
void Matrix2DTranslate(Matrix2D* pResult, float x, float y)
{
	if (pResult)
	{
		Matrix2DIdentity(pResult);

		pResult->m[0][2] = x;
		pResult->m[1][2] = y;
		
	}
}

// This function creates a scaling matrix from x & y and saves it in Result.
// (Hint: This function must initialize all matrix values.)
void Matrix2DScale(Matrix2D* pResult, float x, float y)
{
	if (pResult)
	{
		Matrix2DIdentity(pResult);

		pResult->m[0][0] = x;
		pResult->m[1][1] = y;
	}
}

// This matrix creates a rotation matrix from "Angle" whose value is in degrees.
// (Hint: This function must initialize all matrix values.)
// Converting from degrees to radians can be performed as follows:
//	 radians = (angle * M_PI) / 180.0f
// M_PI is defined in "math.h", which may be included as follows:
//   #define _USE_MATH_DEFINES
//   #include <math.h>
void Matrix2DRotDeg(Matrix2D* pResult, float angle)
{
	if (pResult)
	{
		Matrix2DIdentity(pResult);

		float radians = (angle * (float)M_PI) / 180.0f;
		pResult->m[0][0] =  cosf(radians);
		pResult->m[0][1] = -sinf(radians);
		pResult->m[1][0] =  sinf(radians);
		pResult->m[1][1] =  cosf(radians);

	}
}

// This matrix creates a rotation matrix from "Angle" whose value is in radians.
// (Hint: This function must initialize all matrix values.)
void Matrix2DRotRad(Matrix2D* pResult, float angle)
{
	if (pResult)
	{
		Matrix2DIdentity(pResult);
		 
		pResult->m[0][0] =  cosf(angle);
		pResult->m[0][1] = -sinf(angle);
		pResult->m[1][0] =  sinf(angle);
		pResult->m[1][1] =  cosf(angle);
	}
}

// This function multiplies the matrix Mtx with the vector Vec and saves the result in Result.
// Result = Mtx * Vec.
// (NOTE: Care must be taken when pResult = pVec.)
// (NOTE: Remember to treat the implied w component as 1.)
void Matrix2DMultVec(Vector2D* pResult, Matrix2D* pMtx, Vector2D* pVec)
{
	if (pResult && pMtx && pVec)
	{
		Vector2D temp;
		Vector2DZero(&temp);



		temp.x += pMtx->m[0][0] * pVec->x + pMtx->m[0][1] * pVec->y + pMtx->m[0][2] * 1;
		temp.y += pMtx->m[1][0] * pVec->x + pMtx->m[1][1] * pVec->y + pMtx->m[1][2] * 1;
		


		pResult->x = temp.x;
		pResult->y = temp.y;
	}
}

//------------------------------------------------------------------------------

#ifdef __cplusplus
}                       /* End of extern "C" { */
#endif

