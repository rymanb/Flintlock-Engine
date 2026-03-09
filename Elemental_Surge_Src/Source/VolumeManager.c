//------------------------------------------------------------------------------
//
// Filename: VolumeManager.c
// Authors : Cyrus Bozorgzad
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "AEEngine.h"
#include "VolumeManager.h"
#include "AudioManager.h"

#define MASTERVOLUME 1.0


//------------------------------------------------------------------------------
// Private Constants:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Private Structures:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Variables:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Private Variables:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Private Function Declarations:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------

// Initialize the ...
void VolumeInit()
{
	volume.MASTER = 10.0f;
	volume.BGM = 10.0f;
	volume.SFX = 10.0f;
}

void VolumeUpdate()
{
	if (volume.MASTER <= 0)
	{
		volume.MASTER = 0;
	}

	if (volume.BGM <= 0)
	{
		volume.BGM = 0;
	}

	if (volume.SFX <= 0)
	{
		volume.SFX = 0;
	}


	if (volume.MASTER >= 10.0f)
	{
		volume.MASTER = 10.0f;
	}

	if (volume.BGM >= 10.0f)
	{
		volume.BGM = 10.0f;
	}

	if (volume.SFX >= 10.0f)
	{
		volume.SFX = 10.0f;
	}
}

void MasterVolumeUpdate(float amount)
{
	volume.MASTER += amount;

	AudioManagerMasterVolume(volume.MASTER/10.0f);
}


void SFXVolumeUpdate(float amount)
{

	volume.SFX += amount;

	AudioManagerSetVolume(volume.SFX/10.0f, SFX);

}



void BGMVolumeUpdate(float amount)
{
	volume.BGM += amount;

	AudioManagerSetVolume(volume.BGM / 10.0f, BGM);
}


//------------------------------------------------------------------------------
// Private Functions:
//------------------------------------------------------------------------------

