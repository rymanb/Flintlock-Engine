//------------------------------------------------------------------------------
//
// File Name:	Stub.h
// Author(s):	Cyrus Bozorgzad (cyrus.bozorgzad)
// Project:		Project 0
// Course:		CS230S22
//
// Copyright © 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#pragma once

//------------------------------------------------------------------------------
// Include Files:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------

#ifdef __cplusplus
extern "C" {
	/* Assume C declarations for C++ */
#endif

//------------------------------------------------------------------------------
// Forward References:
//------------------------------------------------------------------------------
	typedef struct Player Player;
	typedef struct Physics* PhysicsPtr;
	typedef struct Vector2D Vector2D;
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

	void PlayerRunning(Player* player);
	void PlayerDashing(Player* player, float dt);
	void PlayerJumping(Player* player, float dt);
	void PlayerIdle(Player* player, float dt);
	void PlayerClimbing(Player* player, float dt);
	void setJumpPress(int j);

	void setDashTimer(float time);
	void ApplyDrag(PhysicsPtr physics, Vector2D* velocity);
//------------------------------------------------------------------------------

#ifdef __cplusplus
}                       /* End of extern "C" { */
#endif

