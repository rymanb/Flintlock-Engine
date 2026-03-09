//------------------------------------------------------------------------------
//
// File Name:	ImguiLayer.h
// Author(s):	Ryman Barnett 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#pragma once
#include "stdafx.h"
#include "Core.h"
#include "Module.h"
#include "ImGuiPannel.h"

class FL_API ImGuiLayer : public Module
{
public:
	ImGuiLayer(): mPannel(0), fb(0) {}
	~ImGuiLayer(){ glDeleteFramebuffers(1, &fb); }
	void Init() override;
	void Update() override;
	void Render();
	void Shutdown() override;
	void Recompile();

	void NewScene();
	void SaveScene(std::string currentLayer);
	void ShortCuts();

	void OpenScene();

	void DrawPanel()
	{
		mPannel->Pannel();
	}

	Texture tex;
	float x = 1920;
	float y = 1080;
	float xPos = 0;
	float yPos = 0;
	bool fs = false;

	enum class Style
	{
		Light,
		Dark

	};

	void setColors(Style style, float alpha_ = 1);

	Style currStyle = Style::Dark;
	ImGuiPannel* mPannel;
private:

	unsigned fb;

	std::string iniPath = "";

	void ScreenshotGame();

	friend class FLSys;
	friend class ParticleEditor;
};