#pragma once

//******************************************************************************//
// Include		  																//
//******************************************************************************//
#include "stdafx.h"
#include "Core.h"
#include "FLGameStateTable.h"
#include "Module.h"

//******************************************************************************//
// Class		  																//
//******************************************************************************//

//! Manager for game state handeling
class FL_API GameStateManager : public Module
{
public:
	static Gs	current;	/* Index of the current game state. */
	static Gs	previous;	/* Index of the previous game state. */
	static Gs	next;		/* Index of the next game state. */

	// Virts for running state
	void Init() override;
	void Update() override;
	void Shutdown() override;

	// Actions for states
	static bool IsRestarting();
	static bool IsRunning();
	static void SetNextState(Gs nextState);

	virtual ~GameStateManager() = default;
	static GameStateManager* Instance()
	{
		if (mInstance == nullptr)
		{
			mInstance = new GameStateManager;
		}

		return mInstance;
	}

private:
	static GameStateManager* mInstance;
};