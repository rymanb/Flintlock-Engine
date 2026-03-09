#pragma once
//------------------------------------------------------------------------------
//
// File Name:	BezierCurve.h
// Author(s):	Ryman Barnett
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

//******************************************************************************//
// Definitions  														        //
//******************************************************************************//

typedef class VAO VAO;
typedef class VBO VBO;

class BezierCurve
{
public:
	BezierCurve();
	~BezierCurve();
	
	void SetControlPoints(const std::vector<glm::vec2>& controlPoints);
	void SetControlPoints(const glm::vec2& p0, const glm::vec2& p1, const glm::vec2& p2, const glm::vec2& p3);
	
	//void SetControlPoint(int index, const glm::vec2& point);
	
	//glm::vec2 GetControlPoint(int index) const;

	void SetColor(const glm::vec4& color);

	glm::vec4 GetColor() const;

	void SetThickness(float thickness);

	float GetThickness() const;

	void SetDrawControlPoints(bool drawControlPoints);

	bool GetDrawControlPoints() const;

	void SetDrawCurve(bool drawCurve);

	bool GetDrawCurve() const;

	void SetDrawTangents(bool drawTangents);

	bool GetDrawTangents() const;

	
	void Draw();
	

private:
	std::vector<glm::vec2> m_controlPoints;
	glm::vec4 m_color;
	

	
	float m_thickness;
	bool m_drawControlPoints;
	bool m_drawCurve;
	bool m_drawTangents;
};
	

//******************************************************************************//
// Public constants														        //
//******************************************************************************//

//******************************************************************************//
// Public structures													        //
//******************************************************************************//

class Draw
{
public:
	static void Init();
	static void Point(const glm::vec2& point, const glm::vec4& color, float thickness);
	static void Line(const glm::vec2& p0, const glm::vec2& p1, const glm::vec4& color, float thickness);

	static GLuint vsc;
	static GLuint fsc;
	static GLuint shaderProgramc;

	
	static VBO* mVBO;
	static VAO* mVAO;
};