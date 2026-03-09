//------------------------------------------------------------------------------
//
// Filename: AudioManager.h
// Authors : Anthon Reid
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
	typedef unsigned int FMOD_MODE;
	typedef FILE* Stream;


//------------------------------------------------------------------------------
// Public Constants:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Structures:
//------------------------------------------------------------------------------
	typedef enum Soundtype
	{
		SFX,
		BGM,
	}SoundType;

	enum AUDIOLOOP
	{
		NOLOOP = 1,
		LOOP = 2,
	};

//------------------------------------------------------------------------------
// Public Variables:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------

AudioControllerPtr AudioManagerCreate(void);

void AudioManagerSystemInit();

// 1 to set loop to false, 2 to loop to true
void AudioManagerInit(AudioControllerPtr audio, FMOD_MODE mode);
void AudioManagerInitAdvanced(AudioControllerPtr audio, FMOD_MODE current, FMOD_MODE next);

void AudiomanagerSetChannelVolume(AudioControllerPtr audio, float volume);

void AudioManagerFadeToStop(AudioControllerPtr audio);


// Update the ...
// Params:
//	 dt = Change in time (in seconds) since the last game loop.
void AudioManagerUpdate(AudioControllerPtr, float dt);

void AudioManagerMasterVolume(float volume);

void AudioManagerSetVolume(float volume, SoundType type);

void AudioManagerCreateNextSound(AudioControllerPtr audio);

void AudioManagerPlay(AudioControllerPtr audio);

void AudioManagerStop(AudioControllerPtr audio);

// Shutdown the ...
void AudioManagerFree(AudioControllerPtr*);

void AudioSystemShutdown();

void AudioManagerSetSound(AudioControllerPtr audio, const char* filepath, SoundType type);


bool AudioManagerIsPlaying(AudioControllerPtr audio);



//------------------------------------------------------------------------------

#ifdef __cplusplus
}                       /* End of extern "C" { */
#endif

