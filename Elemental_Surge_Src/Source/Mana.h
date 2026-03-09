//------------------------------------------------------------------------------
//
// Filename: Mana.h
// Authors : Ruby Knickerbocker
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

#pragma once

//------------------------------------------------------------------------------
// Include Files:
//------------------------------------------------------------------------------
// 
//------------------------------------------------------------------------------

#ifdef __cplusplus
extern "C" {
	/* Assume C declarations for C++ */
#endif

//------------------------------------------------------------------------------
// Forward References:
//------------------------------------------------------------------------------

	typedef int Mana;
	typedef struct Player Player;
	typedef struct Camera* CameraPtr;
	typedef struct GameObject* GameObjectPtr;
//------------------------------------------------------------------------------
// Public Constants:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Structures:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Variables:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------

// Initialize the ...
void ManaInit();
void ManaLoad();

// Update the ...
// Params:
//	 dt = Change in time (in seconds) since the last game loop.
void ManaUpdate(Player*);

// Shutdown the ...
void ManaShutdown();
void ManaUnload();

void setMana(Mana* ManaP);
void setManaAdvanced(Mana* ManaP, int amount);

void drawMana(Mana manaP, CameraPtr cam);

void increaseManaGeneral(GameObjectPtr obj);

void decreaseManaByAmountGeneral(Mana mana, int amount);
//------------------------------------------------------------------------------

void decreaseMana(Player*);
void increaseMana(Player*);
void decreaseManaByAmount(Player* player, int amount);
#ifdef __cplusplus
}                       /* End of extern "C" { */
#endif

