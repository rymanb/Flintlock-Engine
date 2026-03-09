//------------------------------------------------------------------------------
//
// File Name:	ContentBrowser.cpp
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
#include <filesystem>
#include "Texture.h"
#include <map>

class ContentBrowserPannel
{
public:
	ContentBrowserPannel();
	~ContentBrowserPannel();
	void Render();

private:
	std::filesystem::path m_CurrentDir;
	Texture* m_FileIcon;
	Texture* m_DirIcon;
	std::map<std::string, Texture*> icons;
};