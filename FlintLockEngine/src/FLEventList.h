#pragma once
//------------------------------------------------------------------------------
//
// File Name:	FLEventList.h
// Author(s):	Riley Durbin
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
#include "FLEvent.h"


//******************************************************************************//
// Definitions  														        //
//******************************************************************************//



//******************************************************************************//
// Public constants														        //
//******************************************************************************//

//******************************************************************************//
// Public structures													        //
//******************************************************************************//

class FL_API EventList
{
public:
	static EventList& Instance()
	{
		static EventList instance;
		return instance;
	}

	static void Init();

	static void Shutdown();

	static Action<int>& PlayerWinEvent() { return playerWinEvent; }
	static Action<int>& RestartMainGameEvent() { return restartMainGame; }
	static Action<int>& StopMainGameEvent() { return stopMainGame; }
	static Action<int>& StartMainGameEvent() { return startMainGame; }
	static Action<int>& PlayerReloadFinish() { return playerReloadFinish; };
	static Action<int>& RoomStartEvent() { return roomStart; };
	static Action<int>& RoomFinishEvent() { return roomFinish; };
	static Action<int>& LevelFinishEvent() { return levelFinish; }
	static Action<int>& PauseGameEvent() { return pauseGame; }
	static Action<int>& ResumeGameEvent() { return resumeGame; }
	static Action<int>& PlayerReloadSuccessEvent() { return reloadSuccess; }
	static Action<int>& PlayerReloadFailEvent() { return reloadFail; }
	static Action<int>& PlayerReloadPassEvent() { return reloadPass; }
	static Action<int>& EnemyDefeated() { return enemyDefeated; }
private:
	static Action<int>playerWinEvent;
	static Action<int>restartMainGame;
	static Action<int>stopMainGame;
	static Action<int>startMainGame;
	static Action<int>playerReloadFinish;
	static Action<int>roomStart;
	static Action<int>roomFinish;
	static Action<int>levelFinish;
	static Action<int>pauseGame;
	static Action<int>resumeGame;
	static Action<int>reloadSuccess;
	static Action<int>reloadFail;
	static Action<int>reloadPass;
	static Action<int>enemyDefeated;


	//static void ResetScenes(int placeholder);

	EventList() = default;
	~EventList() {};
};