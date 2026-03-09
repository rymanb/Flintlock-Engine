//------------------------------------------------------------------------------
//
// File Name:	ActionRecord.cpp
// Author(s):	Ryman Barnett 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "ActionRecord.h"
#include "FLInput.h"

std::vector<ActionPair> ActionRecord::mActions;
std::vector<ActionPair> ActionRecord::mUndoActions;
std::vector<ActionPair> ActionRecord::mTempActions;
bool ActionRecord::showChanges = false;

void ActionRecord::viewChanges()
{
	ImGui::Begin("Change Log");

	for (auto change : mUndoActions)
	{
		if (ImGui::TreeNodeEx(change.second.c_str()))
		{
			ImGui::TreePop();
		}
	}

	ImGui::End();
}

void ActionRecord::Update()
{
	if (Input::KeyPressed(GLFW_KEY_LEFT_CONTROL, GLFW_KEY_Z))
	{
		ActionRecord::Undo();
	}
	else if (Input::KeyPressed(GLFW_KEY_LEFT_CONTROL, GLFW_KEY_Y))
	{
		ActionRecord::Redo();
	}

	if (Input::KeyPressed(GLFW_KEY_F1))
	{
		showChanges = !showChanges;
	}

	if (showChanges)
	{
		ActionRecord::viewChanges();
	}
}