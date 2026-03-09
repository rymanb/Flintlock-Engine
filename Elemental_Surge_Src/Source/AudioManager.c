//------------------------------------------------------------------------------
//
// Filename: AudioManager.c
// Authors : Anthon Reid
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "AudioManager.h"
#include "AEEngine.h"
#include "Stream.h"
#include "SoundEffects.h"


#pragma warning(push)
#pragma warning(disable: 4201)
#include "fmod.h"
#pragma warning(pop)

#include "fmod_errors.h"

#define VOLUME 1.0

//------------------------------------------------------------------------------
// Private Constants:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Private Structures:
//------------------------------------------------------------------------------

typedef struct SOUNDSYSTEM
{
	FMOD_SYSTEM* SoundSystem;
	FMOD_CHANNELGROUP* MasterChannel;
	FMOD_CHANNELGROUP* BGMChannel;
	FMOD_CHANNELGROUP* SFXChannel;
}SoundSystem;

typedef struct AudioController
{
	char soundPath[64];     // file path
	bool isPlaying;
	bool isDone;
	FMOD_SOUND* fmodSound;     // fmod struct managing fmod stuff
	FMOD_CHANNEL* channel;       // another fmod struct managing fmod stuff
	FMOD_MODE mode;
	SoundType soundType;      // whether a song is effect or a background sound
	FMOD_RESULT result;
	AudioControllerPtr next;
	
}AudioController;



//------------------------------------------------------------------------------
// Public Variables:
//------------------------------------------------------------------------------

SoundSystem MasterSystem;

//------------------------------------------------------------------------------
// Private Variables:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Private Function Declarations:
//------------------------------------------------------------------------------
void ERRCHECK(FMOD_RESULT checkResult);
//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------

AudioControllerPtr AudioManagerCreate(void)
{
	AudioControllerPtr audioController = calloc(1, sizeof(AudioController));

	if (audioController)
	{
		return audioController;
	}
	else
	{
		return NULL;
	}
}

void AudiomanagerSetChannelVolume(AudioControllerPtr audio, float volume)
{
	if (audio)
	{
		audio->result = FMOD_Channel_SetVolume(audio->channel, volume);
		ERRCHECK(audio->result);
	}
}


void AudioManagerSystemInit()
{
		FMOD_RESULT result;

		// Create and Initialize the FMOD System
		result = FMOD_System_Create(&MasterSystem.SoundSystem, FMOD_VERSION);
		ERRCHECK(result);

		result = FMOD_System_Init(MasterSystem.SoundSystem, 32, FMOD_INIT_NORMAL, 0);
		ERRCHECK(result);

		result = FMOD_System_CreateChannelGroup(MasterSystem.SoundSystem, "MASTER", &MasterSystem.MasterChannel);
		ERRCHECK(result);

		result = FMOD_System_CreateChannelGroup(MasterSystem.SoundSystem, "BGM", &MasterSystem.BGMChannel);
		ERRCHECK(result);

		result = FMOD_System_CreateChannelGroup(MasterSystem.SoundSystem, "SFX", &MasterSystem.SFXChannel);
		ERRCHECK(result);

		result = FMOD_ChannelGroup_AddGroup(MasterSystem.MasterChannel, MasterSystem.BGMChannel, true, NULL);
		ERRCHECK(result);
		
		result = FMOD_ChannelGroup_AddGroup(MasterSystem.MasterChannel, MasterSystem.SFXChannel, true, NULL);
		ERRCHECK(result);



		result = FMOD_ChannelGroup_SetVolume(MasterSystem.MasterChannel, VOLUME);
		ERRCHECK(result);

		result = FMOD_ChannelGroup_SetVolume(MasterSystem.SFXChannel, VOLUME);
		ERRCHECK(result);
		
		result = FMOD_ChannelGroup_SetVolume(MasterSystem.BGMChannel, VOLUME);
		ERRCHECK(result);
}

void AudioManagerCreateNextSound(AudioControllerPtr audio)
{
	audio->next = AudioManagerCreate();
}

// 1 to set loop to false, 2 to lopp
void AudioManagerInit(AudioControllerPtr audio, FMOD_MODE mode)
{
	if (audio)
	{
		audio->isPlaying = false;

		audio->mode = mode;

		audio->result = FMOD_System_CreateSound(MasterSystem.SoundSystem, audio->soundPath, mode | FMOD_2D, 0, &audio->fmodSound);
		ERRCHECK(audio->result);

	}
}

void AudioManagerInitAdvanced(AudioControllerPtr audio, FMOD_MODE current, FMOD_MODE next)
{
	if (audio)
	{
		AudioManagerInit(audio, current);

		if (audio->next)
		{
			AudioManagerInit(audio->next, next);
		}
	}

}

void AudioManagerPlay(AudioControllerPtr audio)
{

	if (audio)
	{
		FMOD_CHANNELGROUP* group = NULL;

		if (audio->soundType == BGM)
		{
			group = MasterSystem.BGMChannel;
		}
		if (audio->soundType == SFX)
		{
			if (audio->isDone)
			{
				audio->isDone = false;
			}
			group = MasterSystem.SFXChannel;
		}


		if (!audio->isPlaying) {
			if (audio->isDone)
			{
				if (audio->soundType == BGM)
				{
					if (audio->mode == LOOP)
					{
						audio->result = FMOD_System_PlaySound(MasterSystem.SoundSystem, audio->fmodSound, group, false, &audio->channel);
						ERRCHECK(audio->result);
					}
					else
					{
						if (audio->next)
						{
							if (!audio->next->isPlaying)
							{
								audio->next->result = FMOD_System_PlaySound(MasterSystem.SoundSystem, audio->next->fmodSound, group, false, &audio->next->channel);
								ERRCHECK(audio->next->result);
							}
						}
					}
				}
				else
				{
					audio->result = FMOD_System_PlaySound(MasterSystem.SoundSystem, audio->fmodSound, group, false, &audio->channel);
					ERRCHECK(audio->result);
				}
			}
			else
			{
				audio->result = FMOD_System_PlaySound(MasterSystem.SoundSystem, audio->fmodSound, group , false, &audio->channel);
				ERRCHECK(audio->result);
			}
		}
	}

}


void AudioManagerStop(AudioControllerPtr audio)
{
	if (audio)
	{
		if (audio->isPlaying)
		{
			audio->result = FMOD_Channel_Stop(audio->channel);
			ERRCHECK(audio->result);
			audio->isDone = true;
			audio->isPlaying = false;
		}

	}
}


void AudioManagerFadeToStop(AudioControllerPtr audio)
{
	if (audio)
	{
		if (audio->isPlaying)
		{
			if ( audio->next)
			{
				AudioManagerFree(&audio->next);
			}

			float volume;
			FMOD_Channel_GetVolume(audio->channel, &volume);
			ERRCHECK(audio->result);

			if (volume > 0)
			{
				volume -= 0.01f;
				FMOD_Channel_SetVolume(audio->channel, volume);
				ERRCHECK(audio->result);
			}

			if (volume <= 0)
			{
				audio->result = FMOD_Channel_Stop(audio->channel);
				ERRCHECK(audio->result);
			}
		}

	}
}


void AudioManagerMasterVolume(float volume)
{
	FMOD_RESULT result;

	result = FMOD_ChannelGroup_SetVolume(MasterSystem.MasterChannel, volume);
	ERRCHECK(result);
}


void AudioManagerSetVolume(float volume, SoundType type)
{
	FMOD_RESULT result;

	if (type == BGM)
	{
		result = FMOD_ChannelGroup_SetVolume(MasterSystem.BGMChannel, volume);
		ERRCHECK(result);
	}
	if (type == SFX)
	{
		result = FMOD_ChannelGroup_SetVolume(MasterSystem.SFXChannel, volume);
		ERRCHECK(result);
	}


}


// Update the ...
// Params:
//	 dt = Change in time (in seconds) since the last game loop.
void AudioManagerUpdate(AudioControllerPtr audio, float dt)
{
	/* Tell the compiler that the 'dt' variable is unused. */
	UNREFERENCED_PARAMETER(dt);
	if (audio)
	{
		if (strcmp(audio->soundPath, ""))
		{
			if (audio->isDone)
			{
				if (audio->next)
				{
					audio = audio->next;
				}
				else
				{
					return;
				}
			}

			audio->result = FMOD_System_Update(MasterSystem.SoundSystem);
			ERRCHECK(audio->result);

			FMOD_BOOL* playing = false;
			audio->result = FMOD_Channel_IsPlaying(audio->channel, playing);
			//ERRCHECK(audio->result);

			if (audio->result == FMOD_OK)
			{
				audio->isPlaying = true;
				audio->isDone = false;
			}
			else
			{
				if (audio->isPlaying)
				{
					audio->isPlaying = false;
					audio->isDone = true;
				}
			}
		}
	}
}


// Shutdown the ...
void AudioManagerFree(AudioControllerPtr* audio)
{
	if (audio && *audio)
	{
		// Release all sounds that have been created
		(*audio)->result = FMOD_Sound_Release((*audio)->fmodSound);
		ERRCHECK((*audio)->result);

		if ((*audio)->next)
		{
			(*audio)->next->result = FMOD_Sound_Release((*audio)->next->fmodSound);
			ERRCHECK((*audio)->next->result);

			free((*audio)->next);
			(*audio)->next = NULL;
		}
		
		free(*audio);
		*audio = NULL;

	}
}

void AudioSystemShutdown()
{
	FMOD_RESULT result;
	// Close and Release the FMOD system


	result = FMOD_ChannelGroup_Release(MasterSystem.SFXChannel);
	ERRCHECK(result);

	result = FMOD_ChannelGroup_Release(MasterSystem.BGMChannel);
	ERRCHECK(result);

	result = FMOD_ChannelGroup_Release(MasterSystem.MasterChannel);

	result = FMOD_System_Close(MasterSystem.SoundSystem);
	ERRCHECK(result);

	result = FMOD_System_Release(MasterSystem.SoundSystem);
	ERRCHECK(result);

	ERRCHECK(result);
	
}

bool AudioManagerIsPlaying(AudioControllerPtr audio)
{
	if (audio)
	{
		return audio->isPlaying;
	}

	return false;
}

void AudioManagerSetSound(AudioControllerPtr audio, const char* filepath, SoundType type)
{
	if (audio && filepath != NULL)
	{
		if (!strcmp(audio->soundPath, ""))
		{
			char token[_countof(audio->soundPath)];
			strcpy_s(token, _countof(token), filepath);
			strcpy_s(audio->soundPath, _countof(token), token);
			audio->soundType = type;
		}
		else
		{
			if (audio->next)
			{
				char token[_countof(audio->soundPath)];
				strcpy_s(token, _countof(token), filepath);
				strcpy_s(audio->next->soundPath, _countof(token), token);
				audio->next->soundType = type;
			}
		}
	}
}

//------------------------------------------------------------------------------
// Private Functions:
//------------------------------------------------------------------------------

void ERRCHECK(FMOD_RESULT checkResult)
{
	if (checkResult != FMOD_OK)
	{
		AESysPrintf("There was an error in the audio system: (%d) %s\n", checkResult, FMOD_ErrorString(checkResult));
	}
}