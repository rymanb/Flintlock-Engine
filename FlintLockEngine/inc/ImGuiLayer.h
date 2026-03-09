#pragma once
#include "stdafx.h"
#include "Core.h"
#include "Module.h"
#include "ImGuiPannel.h"

class FL_API ImGuiLayer : public Module
{
public:
	ImGuiLayer(): mPannel(0) {}
	~ImGuiLayer(){ glDeleteFramebuffers(1, &fb); }
	void Init() override;
	void Update() override;
	void Render();
	void Shutdown() override;
	void Recompile();

	void NewScene();
	void OpenScene();

	void DrawPanel()
	{
		mPannel->Pannel();
	}

private:
	ImGuiPannel* mPannel;
	unsigned fb;
	Texture tex;

	void ScreenshotGame();
};