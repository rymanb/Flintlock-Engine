//------------------------------------------------------------------------------
//
// Filename: SoundEffects.c
// Authors : Cyrus Bozorgzad
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "SoundEffects.h"
#include "AudioManager.h"
#include "GameObject.h"
#define SOUND_EFFECTS_MAX 50
//------------------------------------------------------------------------------
// Private Constants:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Private Structures:
//------------------------------------------------------------------------------
typedef struct SoundEffectManager
{
	unsigned int count;

	AudioControllerPtr soundEffectList[SOUND_EFFECTS_MAX];

	AudioControllerPtr SoundEffects[SOUNDEFFECTS];

}SoundEffectManager;
//------------------------------------------------------------------------------
// Public Variables:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Private Variables:
//------------------------------------------------------------------------------
SoundEffectManager SFXManager;
//------------------------------------------------------------------------------
// Private Function Declarations:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------


// Initialize the ...
void SoundEffectsInit()
{
	char pathName[FILENAME_MAX] = "";

	for (int i = 0; i < SOUNDEFFECTS; i++)
	{
		if (!SFXManager.SoundEffects[i])
		{
			SFXManager.SoundEffects[i] = AudioManagerCreate();
		}
	}

	if (SFXManager.SoundEffects[LIGHTNINGSFX])
	{
		sprintf_s(pathName, _countof(pathName), "Assets/Music/SFX/LightningSFX.mp3");

		AudioManagerSetSound(SFXManager.SoundEffects[LIGHTNINGSFX], pathName, SFX);
	}

	if (SFXManager.SoundEffects[LIGHTNINGRUNESFX])
	{
		sprintf_s(pathName, _countof(pathName), "Assets/Music/SFX/LightningRuneSFX.mp3");

		AudioManagerSetSound(SFXManager.SoundEffects[LIGHTNINGRUNESFX], pathName, SFX);
	}

	if (SFXManager.SoundEffects[FIRESFX])
	{
		sprintf_s(pathName, _countof(pathName), "Assets/Music/SFX/FireSFX.mp3");

		AudioManagerSetSound(SFXManager.SoundEffects[FIRESFX], pathName, SFX);
	}
	
	if (SFXManager.SoundEffects[FIRERUNESFX])
	{
		sprintf_s(pathName, _countof(pathName), "Assets/Music/SFX/FireRuneSFX.mp3");

		AudioManagerSetSound(SFXManager.SoundEffects[FIRERUNESFX], pathName, SFX);
	}

	if (SFXManager.SoundEffects[EARTHSFX])
	{
		sprintf_s(pathName, _countof(pathName), "Assets/Music/SFX/EarthSFX.mp3");

		AudioManagerSetSound(SFXManager.SoundEffects[EARTHSFX], pathName, SFX);
	}
	
	if (SFXManager.SoundEffects[EARTHRUNESFX])
	{
		sprintf_s(pathName, _countof(pathName), "Assets/Music/SFX/EarthRuneSFX.mp3");

		AudioManagerSetSound(SFXManager.SoundEffects[EARTHRUNESFX], pathName, SFX);
	}

	if (SFXManager.SoundEffects[THUNDERSFX])
	{
		sprintf_s(pathName, _countof(pathName), "Assets/Music/SFX/ThunderSFX.mp3");

		AudioManagerSetSound(SFXManager.SoundEffects[THUNDERSFX], pathName, SFX);
	}	

	if (SFXManager.SoundEffects[PLAYERJUMPSFX])
	{
		sprintf_s(pathName, _countof(pathName), "Assets/Music/SFX/PlayerJumpSFX.mp3");
		AudioManagerSetSound(SFXManager.SoundEffects[PLAYERJUMPSFX], pathName, SFX);
	}

	if (SFXManager.SoundEffects[PLAYERJUMP2SFX])
	{
		sprintf_s(pathName, _countof(pathName), "Assets/Music/SFX/PlayerJump2SFX.mp3");
		AudioManagerSetSound(SFXManager.SoundEffects[PLAYERJUMP2SFX], pathName, SFX);
	}

	for (int j = 0; j < SOUNDEFFECTS; j++)
	{
		if (SFXManager.SoundEffects[j])
		{
			AudioManagerInit(SFXManager.SoundEffects[j], NOLOOP);

			SoundEffectAdd(SFXManager.SoundEffects[j]);
		}
	}
}

AudioControllerPtr SoundEffectCreate(SOUNDFX sfx)
{
	char pathName[FILENAME_MAX] = "";
	AudioControllerPtr SoundEffects = AudioManagerCreate();

	switch (sfx)
	{
	case LIGHTNINGSFX:
		sprintf_s(pathName, _countof(pathName), "Assets/Music/SFX/LightningSFX.mp3");
		AudioManagerSetSound(SoundEffects, pathName, SFX);
		break;
	case LIGHTNINGRUNESFX:
		sprintf_s(pathName, _countof(pathName), "Assets/Music/SFX/LightningRuneSFX.mp3");
		AudioManagerSetSound(SoundEffects, pathName, SFX);
		break;
	case FIRESFX:
		sprintf_s(pathName, _countof(pathName), "Assets/Music/SFX/FireSFX.mp3");
		AudioManagerSetSound(SoundEffects, pathName, SFX);
		break;
	case FIRERUNESFX:
		sprintf_s(pathName, _countof(pathName), "Assets/Music/SFX/FireRuneSFX.mp3");
		AudioManagerSetSound(SoundEffects, pathName, SFX);
		break;
	case EARTHSFX:
		sprintf_s(pathName, _countof(pathName), "Assets/Music/SFX/EarthSFX.mp3");
		AudioManagerSetSound(SoundEffects, pathName, SFX);
		break;
	case EARTHRUNESFX:
		sprintf_s(pathName, _countof(pathName), "Assets/Music/SFX/EarthRuneSFX.mp3");
		AudioManagerSetSound(SoundEffects, pathName, SFX);
		break;
	case PLAYERATTACKGRUNTSFX:
		sprintf_s(pathName, _countof(pathName), "Assets/Music/SFX/PlayerAttackSFX.mp3");
		AudioManagerSetSound(SoundEffects, pathName, SFX);
		break;
	case BRUTEATTACKGRUNTSFX:
		sprintf_s(pathName, _countof(pathName), "Assets/Music/SFX/BruteAttackSFX.mp3");
		AudioManagerSetSound(SoundEffects, pathName, SFX);
	case GOOMBAATTACKGRUNTSFX	:
		sprintf_s(pathName, _countof(pathName), "Assets/Music/SFX/GoombaAttackSFX.mp3");
		AudioManagerSetSound(SoundEffects, pathName, SFX);
	case GRUNTATTACKGRUNTSFX:
		sprintf_s(pathName, _countof(pathName), "Assets/Music/SFX/GruntAttackSFX.mp3");
		AudioManagerSetSound(SoundEffects, pathName, SFX);
		break;
	case CHECKPOINTSFX:
		sprintf_s(pathName, _countof(pathName), "Assets/Music/SFX/CheckpointSFX.mp3");
		AudioManagerSetSound(SoundEffects, pathName, SFX);
		break;
	case DEATHSFX:
		break;
	case THUNDERSFX:
		break;
	case SOUNDEFFECTS:
		break;
	default:
		break;
	}

	SoundEffectAdd(SoundEffects);
	AudioManagerInit(SoundEffects, NOLOOP);

	return SoundEffects;	
}

void SoundEffectsPlayAdvanced(GameObjectPtr source)
{
	if (source)
	{
		AudioControllerPtr src = GameObjectGetAudio(source);

		//src = AudioManagerClone(SoundEffects[type]);
		if (src)
		{
			if (AudioManagerIsPlaying(src))
			{
				AudioManagerStop(src);
			}
			AudioManagerPlay(src);
			AudiomanagerSetChannelVolume(src, 0.06f);
		}

	}
}


void SoundEffectsPlayGloablSFX(SOUNDFX type)
{
	if (SFXManager.SoundEffects[type])
	{
		if (AudioManagerIsPlaying(SFXManager.SoundEffects[type]))
		{
			AudioManagerStop(SFXManager.SoundEffects[type]);
		}
		AudioManagerPlay(SFXManager.SoundEffects[type]);
		AudiomanagerSetChannelVolume(SFXManager.SoundEffects[type], 0.06f);
	}
}



void SoundEffectsPlay(SOUNDFX type)
{
	AudioManagerPlay(SFXManager.SoundEffects[type]);
}

void SoundEffectsStop(SOUNDFX type)
{
	AudioManagerStop(SFXManager.SoundEffects[type]);
}


void SoundEffectsStopAdvanced(GameObjectPtr source)
{
	AudioControllerPtr src = GameObjectGetAudio(source);

	AudioManagerFadeToStop(src);
}


// Update the ...
// Params:
//	 dt = Change in time (in seconds) since the last game loop.
void SoundEffectsUpdate(float dt)
{
	for (unsigned int i = 0; i < SOUND_EFFECTS_MAX; i++)
	{
		if (SFXManager.soundEffectList[i])
		{
			AudioManagerUpdate(SFXManager.soundEffectList[i], dt);
		}
	}
}

// Shutdown the ...
void SoundEffectsShutdown()
{
	for (int i = 0; i < SOUND_EFFECTS_MAX; i++)
	{
		if (SFXManager.soundEffectList[i])
		{
			AudioManagerFree(&SFXManager.soundEffectList[i]);
		}
	}
}

void SoundEffectsUnload()
{

}

//------------------------------------------------------------------------------
// Private Functions:
//------------------------------------------------------------------------------

void SoundEffectAdd(AudioControllerPtr audio) 
{

	if (SFXManager.count < SOUND_EFFECTS_MAX)
	{
		for (unsigned int i = 0; i < SOUND_EFFECTS_MAX; i++)
		{
			if (!SFXManager.soundEffectList[i])
			{
				SFXManager.soundEffectList[i] = audio;
				break;
			}
		}
		++SFXManager.count;
	}
}