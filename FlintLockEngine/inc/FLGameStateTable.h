#pragma once
#include "Core.h"

//******************************************************************************//
// Class		  																//
//******************************************************************************//
enum class FL_API Gs
{
	/* Special Game States */
	Quit = -3,
	Restart = -2,
	Invalid = -1,

	/* Normal Game States: */
	Stub,			// This is here as a placeholder only.
	Test,

	/* Bookkeeping States: */
	Num,
	Last = Num - 1,

	/* Specify the initial game state */
	Initial = Stub,
};

//******************************************************************************//
// Public Functions		  														//
//******************************************************************************//

// Determine if the game state is valid.
bool GameStateIsValid(Gs gameState);

// Determine if the game state is a "special" game state.
bool GameStateIsSpecial(Gs gameState);

// Execute the Load function for the current game state.
void GameStateExecuteLoad(Gs gameState);

// Execute the Init function for the current game state.
void GameStateExecuteInit(Gs gameState);

// Execute the Update function for the current game state.
void GameStateExecuteUpdate(Gs gameState, float dt);

// Execute the Shutdown function for the current game state.
void GameStateExecuteShutdown(Gs gameState);

// Execute the Unload function for the current game state
void GameStateExecuteUnload(Gs gameState);