//------------------------------------------------------------------------------
//
// Filename: SoundEffects.h
// Authors : Cyrus Bozorgzad
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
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
	typedef struct AudioController* AudioControllerPtr;
	typedef struct GameObject* GameObjectPtr;
//------------------------------------------------------------------------------
// Public Constants:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Structures:
//------------------------------------------------------------------------------
	typedef enum SOUNDFX
	{
		LIGHTNINGSFX,
		LIGHTNINGRUNESFX,
		FIRESFX,
		FIRERUNESFX,
		EARTHSFX,
		EARTHRUNESFX,
		FOOTSTEPSFX,
		PLAYERATTACKGRUNTSFX,
		GOOMBAATTACKGRUNTSFX,
		BRUTEATTACKGRUNTSFX,
		GRUNTATTACKGRUNTSFX,
		PLAYERJUMPSFX,
		PLAYERJUMP2SFX,
		CHECKPOINTSFX,
		DEATHSFX,
		THUNDERSFX,
		SOUNDEFFECTS
	}SOUNDFX;
//------------------------------------------------------------------------------
// Public Variables:
//------------------------------------------------------------------------------
	
//-	-----------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------

// Initialize the ...
void SoundEffectsInit();

AudioControllerPtr SoundEffectCreate(SOUNDFX sfx);

void SoundEffectsPlay(SOUNDFX type);

void SoundEffectsPlayAdvanced(GameObjectPtr source);


void SoundEffectsStopAdvanced(GameObjectPtr source);

void SoundEffectsPlayGloablSFX(SOUNDFX type);

void SoundEffectsStop(SOUNDFX type);

void SoundEffectAdd(AudioControllerPtr audio);

// Update the ...
// Params:
//	 dt = Change in time (in seconds) since the last game loop.
void SoundEffectsUpdate(float dt);

// Shutdown the ...
void SoundEffectsShutdown();

void SoundEffectsUnload();


//------------------------------------------------------------------------------

#ifdef __cplusplus
}                       /* End of extern "C" { */
#endif

