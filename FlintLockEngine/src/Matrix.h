//------------------------------------------------------------------------------
//
// File Name:	Matrix.h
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

//******************************************************************************//
// Class		  																//
//******************************************************************************//

//! Matrix 3x3
class __declspec(dllexport) Matrix
{
public:
	//! Matrix holder
	float m[3][3];

	Matrix()
	{
		this->Identity();
	}

	//! Identity matrix, converts matrix it is ran on
	void Identity()
	{
		m[0][0] = 1;
		m[0][1] = 0;
		m[0][2] = 0;

		m[1][0] = 0;
		m[1][1] = 1;
		m[1][2] = 0;

		m[2][0] = 0;
		m[2][1] = 0;
		m[2][2] = 1;
	}

	//! Transposes current matrix
	void Transpose()
	{
		Matrix mtxCpy = *this;

		for (int i = 0; i < 3; i++)
		{
			for (int j = 0; j < 3; j++)
			{
				m[i][j] = mtxCpy.m[j][i];
			}
		}
	}

	//! Transposes this another matrix into this one
	/*!
		\param pOriginal matrix to transpose into this
	*/
	void Transpose(Matrix* pOriginal)
	{
		Matrix mtxCpy = *pOriginal;

		for (int i = 0; i < 3; i++)
		{
			for (int j = 0; j < 3; j++)
			{
				m[i][j] = mtxCpy.m[j][i];
			}
		}
	}


	Matrix& Translate(float x, float y)
	{
		this->Identity();

		this->m[0][2] = x;
		this->m[1][2] = y;

		return *this;
	}

	Matrix& Concat(Matrix* pMtx0, Matrix* pMtx1)
	{
		if (pMtx0 && pMtx1)
		{

			Matrix temp;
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
					this->m[i][j] = temp.m[i][j];
				}
			}
		}

		return *this;
	}

	//! Dot product
	/*!
		\param other Matrix to dot product with
		\return resulting matrix
	*/
	Matrix& operator*=(const Matrix& other)
	{
		Matrix mtx0Cpy = *this;
		Matrix mtx1Cpy = *&other;

		for (int i = 0; i < 3; i++)
		{
			for (int j = 0; j < 3; j++)
			{
				m[i][j] = 0;
				for (int k = 0; k < 3; k++)
				{
					m[i][j] += mtx0Cpy.m[i][k] * mtx1Cpy.m[k][j];
				}
			}
		}

		return *this;
	}
	


};