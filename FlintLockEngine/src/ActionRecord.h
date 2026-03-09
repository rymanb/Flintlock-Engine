//------------------------------------------------------------------------------
//
// File Name:	ActionRecord.h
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



typedef std::pair<std::function<void()>, std::string> ActionPair;


// undo and redo
class ActionRecord
{
public:
	// 
	static void LogAction(std::function<void()> action, std::function<void()> undo, std::string name = "Action")
	{
		
		mTempActions.push_back({ action, name });
		mUndoActions.push_back({ undo, name });

		// if list has more than 10 actions, remove the first one
		if (mTempActions.size() > 10)
		{
			mTempActions.erase(mTempActions.begin());
			mUndoActions.erase(mUndoActions.begin());
		}

	}

	static void Undo()
	{
		if (mUndoActions.size() > 0)
		{
			mUndoActions.back().first();

			mActions.push_back(mTempActions.back());
			mTempActions.pop_back();
			
			mTempActions.push_back(mUndoActions.back());
			mUndoActions.pop_back();
			
			

		}
	}

	static void Redo()
	{
		if (mActions.size() > 0)
		{
			mActions.back().first();
			
			mUndoActions.push_back(mTempActions.back());
			mTempActions.pop_back();
			
			mTempActions.push_back(mActions.back());
			mActions.pop_back();
			
			//mTempActions.pop_back();


		}
	}

	static void viewChanges();

	static void Update();

	static bool showChanges;

private:

	
	static std::vector<ActionPair> mActions;
	static std::vector<ActionPair> mTempActions;
	static std::vector<ActionPair> mUndoActions;

	friend class ImGuiPannel;

};