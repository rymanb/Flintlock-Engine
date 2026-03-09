//------------------------------------------------------------------------------
//
// File Name:	ParticleEditor.h
// Author(s):	Ryman Barnett 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#pragma once

#include "stdafx.h"
#include "Core.h"
#include "ParticleEmitter.h"
#include "FrameBuffer.h"
#include "Camera.h"
#include "ECS.h"
#include "Scene.h"

class ParticleEditor
{
public:
	ParticleEditor(ImGuiPannel* pannel);
	~ParticleEditor();

	void loadParticle(std::string, EntityID);

	void Render();
	
private:
	std::vector<ParticleEmitter*> m_emitter;
	ParticleEmitter* m_selectedEmitter = nullptr;
	FrameBuffer m_frameBuffer;
	float mWidth;
	float mHeight;
	
	Camera m_camera;
	ECS* ecs;
	ECSArchetype* ecsA;

	ImGuiPannel* m_pannel;

	bool fullscreen = true;
	
};