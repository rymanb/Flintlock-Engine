//------------------------------------------------------------------------------
//
// File Name:	BezierCurve.cpp
// Author(s):	Ryman Barnett
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#include "stdafx.h"
#include "BezierCurve.h"
#include "VAO.h"
#include "VBO.h"
#include "Camera.h"
#include "FLCameraController.h"
#include "FLEngine.h"
#include "FLRenderer.h"
#include "FLEngine.h"

GLuint Draw::vsc;
GLuint Draw::fsc;
GLuint Draw::shaderProgramc;
VAO* Draw::mVAO;
VBO* Draw::mVBO;

BezierCurve::BezierCurve()
{
	m_color = glm::vec4(1.0f, 1.0f, 1.0f, 1.0f);
	m_thickness = 1.0f;
	m_drawControlPoints = true;
	m_drawCurve = true;
	m_drawTangents = false;


}

BezierCurve::~BezierCurve()
{
	
}

void BezierCurve::SetControlPoints(const std::vector<glm::vec2>& controlPoints)
{
	m_controlPoints = controlPoints;
}

void BezierCurve::SetControlPoints(const glm::vec2& p0, const glm::vec2& p1, const glm::vec2& p2, const glm::vec2& p3)
{
	m_controlPoints.clear();
	m_controlPoints.push_back(p0);
	m_controlPoints.push_back(p1);
	m_controlPoints.push_back(p2);
	m_controlPoints.push_back(p3);
}

void BezierCurve::SetColor(const glm::vec4& color)
{
	m_color = color;
	
}

glm::vec4 BezierCurve::GetColor() const
{
	return m_color;
}

void BezierCurve::SetThickness(float thickness)
{
	m_thickness = thickness;
}

float BezierCurve::GetThickness() const
{
	return m_thickness;
}

void BezierCurve::SetDrawControlPoints(bool drawControlPoints)
{
	m_drawControlPoints = drawControlPoints;
}

bool BezierCurve::GetDrawControlPoints() const
{
	return m_drawControlPoints;
}

void BezierCurve::SetDrawCurve(bool drawCurve)
{
	m_drawCurve = drawCurve;
}

bool BezierCurve::GetDrawCurve() const
{
	return m_drawCurve;
}

void BezierCurve::SetDrawTangents(bool drawTangents)
{
	m_drawTangents = drawTangents;
}

bool BezierCurve::GetDrawTangents() const
{
	return m_drawTangents;
}


void BezierCurve::Draw()
{
	//if (m_drawControlPoints)
	//{
	//	for (int i = 0; i < m_controlPoints.size(); i++)
	//	{
	//		//Core::DrawPoint(m_controlPoints[i], glm::vec4(1.0f, 0.0f, 0.0f, 1.0f), 10.0f);
	//	}
	//}

	if (m_drawCurve)
	{
		for (float t = 0.0f; t < 1;)
		{
			glm::vec2 p0 = m_controlPoints[0];
			glm::vec2 p1 = m_controlPoints[1];
			glm::vec2 p2 = m_controlPoints[2];
			glm::vec2 p3 = m_controlPoints[3];
			
			glm::vec2 p01 = glm::mix(p0, p1, t);
			glm::vec2 p12 = glm::mix(p1, p2, t);
			glm::vec2 p23 = glm::mix(p2, p3, t);
			
			glm::vec2 p012 = glm::mix(p01, p12, t);
			glm::vec2 p123 = glm::mix(p12, p23, t);
				
			glm::vec2 p0123 = glm::mix(p012, p123, t);

			t += 0.01f;
			
			glm::vec2 p01_ = glm::mix(p0, p1, t);
			glm::vec2 p12_ = glm::mix(p1, p2, t);
			glm::vec2 p23_ = glm::mix(p2, p3, t);
			
			glm::vec2 p012_ = glm::mix(p01_, p12_, t);
			glm::vec2 p123_ = glm::mix(p12_, p23_, t);
			
			glm::vec2 p0123_ = glm::mix(p012_, p123_, t);
			
			Draw::Line(p0123, p0123_, m_color, m_thickness);

		}
	}

	if (m_drawTangents)
	{
		for (float t = 0.0f; t < 1.0f; t += 0.01f)
		{

			glm::vec2 p0 = m_controlPoints[0];
			glm::vec2 p1 = m_controlPoints[1];
			glm::vec2 p2 = m_controlPoints[2];
			glm::vec2 p3 = m_controlPoints[3];

			glm::vec2 p01 = glm::mix(p0, p1, t);
			glm::vec2 p12 = glm::mix(p1, p2, t);
			glm::vec2 p23 = glm::mix(p2, p3, t);

			glm::vec2 p012 = glm::mix(p01, p12, t);
			
			glm::vec2 p123 = glm::mix(p12, p23, t);
			
			glm::vec2 p0123 = glm::mix(p012, p123, t);
			
			glm::vec2 tangent = glm::normalize(p123 - p012);
			
			glm::vec2 normal = glm::vec2(-tangent.y, tangent.x);

			Draw::Line(p0123, p0123 + normal * 10.0f, glm::vec4(1.0f, 0.0f, 0.0f, 1.0f), 2.0f);

		}
	}

	if (m_drawCurve)
	{
		for (int i = 0; i < m_controlPoints.size(); i++)
		{
			glm::vec4 col = glm::vec4(1.0f, 0.0f, 0.0f, 1.0f);
			Draw::Line(m_controlPoints[i], m_controlPoints[i+1], col, 2.0f);
			i++;
		}
	}
		
}


void Draw::Init()
{
	//mVBO = VBO();
	//*mVAO = VAO();

	//mVBO.Bind();
}

void Draw::Point(const glm::vec2& point, const glm::vec4& color, float thickness)
{
	
	glPointSize(10);

	if (!mVBO)
	{
		std::vector<glm::vec2> line = { point };
		std::vector<Layout> meshLayouts;

		meshLayouts.push_back({ 3, GL_FLOAT, 3 * sizeof(float) });
		meshLayouts.push_back({ 4, GL_FLOAT, 4 * sizeof(float) });
		meshLayouts.push_back({ 2, GL_FLOAT, 2 * sizeof(float) });

		glLineWidth(thickness);
		// buffer
		mVBO = new VBO(line, meshLayouts);
		mVAO = new VAO();

		mVAO->AttachVBO(*mVBO);
	}
	
	// bind vao and vbo
	mVBO->Bind();
	mVAO->Bind();
	
	// buffer
	glBufferData(GL_ARRAY_BUFFER, sizeof(glm::vec2), &point, GL_STATIC_DRAW);
	glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 0, 0);
	
	// draw
	glDrawArrays(GL_POINT, 0, 1);
	
	// clean up
	mVBO->Unbind();
	mVAO->Unbind();
	
}

void Draw::Line(const glm::vec2& p0, const glm::vec2& p1, const glm::vec4& color, float thickness)
{
	// put points into line
	Camera* cam = FLEngine::Instance().Get<FLCameraController>()->GetMainCamera();

	glm::mat4 camPos;
	glm::mat4 camProj;
	if (cam)
	{
		camPos = cam->GetTranslationMat4();
		camProj = FLEngine::Instance().Get<FLRenderer>()->GetProjection(false);
	}

	glm::vec4 p1t(0);
	glm::vec4 p2t(0);

	if (cam)
	{
		p1t[0] = p0[0];
		p1t[1] = p0[1];
					  
		p2t[0] = p1[0];
		p2t[1] = p1[1];
	

		p1t = camProj * camPos * p1t;
		p2t = camProj * camPos * p2t;
		

		//newp0 = cam->TranslateVec2(p1t);
		//newp1 = cam->TranslateVec2(p2t);
	}
	
	glm::vec2 lineB[2] = { p1t, p2t };
	glm::vec2 colorB[2] = { color, color };
	
	glLineWidth(thickness);

	// initialize buffer
	if (!mVBO)
	{
		std::vector<glm::vec2> line = { p0, p1 };
		std::vector<Layout> meshLayouts;

		meshLayouts.push_back({ 3, GL_FLOAT, 3 * sizeof(float) });
		meshLayouts.push_back({ 4, GL_FLOAT, 4 * sizeof(float) });
		meshLayouts.push_back({ 2, GL_FLOAT, 2 * sizeof(float) });


		// buffer
		mVBO = new VBO(line, meshLayouts);
		mVAO = new VAO();

		mVAO->AttachVBO(*mVBO);
	}

	// bind vao and vbo
	mVBO->Bind();
	mVAO->Bind();
	
	// set data
	glBufferData(GL_ARRAY_BUFFER, sizeof(lineB), lineB, GL_STATIC_DRAW);
	glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 0, 0);
	//glBufferData(GL_ARRAY_BUFFER, sizeof(colorB), colorB, GL_STATIC_DRAW);
	//glColorMask(3, GL_FLOAT, 0, 0);
	
	
	// draw
	glDrawArrays(GL_LINES, 0, 2);
	
	// clean up
	mVBO->Unbind();
	mVAO->Unbind();
	
}
