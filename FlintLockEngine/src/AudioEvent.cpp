//------------------------------------------------------------------------------
//
// File Name:	AudioEvent.cpp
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
#include "AudioEvent.h"
#include "Component.h"
#include "Animation.h"
#include "ECS.h"
#include <../Wwise/AK/SoundEngine/Common/AkSoundEngine.h>                // Sound engine
#include "FLSound.h"

/* For calling footstep audio
std::vector<unsigned int>playFrames = { 3, 8 };
AudioEvent::PlayAnimationAudio(&animation, "PLAYER_FOOT", playFrames);
*/

//******************************************************************************//
// Private Functions															//
//******************************************************************************//
bool IndexIsPlayFrame(const unsigned int frameIndex, std::vector<unsigned int>playFrames)
{
	if (std::find(playFrames.begin(), playFrames.end(), frameIndex) != playFrames.end())
		return true;
	else
		return false;
}

//******************************************************************************//
// Public Variables															    //
//******************************************************************************//

//******************************************************************************//
// Function Declarations												        //
//******************************************************************************//
void AudioEvent::PlayAnimationAudio(Animation* anim, const char* eventName, std::vector<unsigned int> playFrames)
{
	if (anim->IsRunning())
	{
		const float frameDelay = anim->FrameDelay();
		const unsigned int frameIndex = anim->FrameIndex();
		if (frameDelay - Time::DeltaTime() <= 0 && IndexIsPlayFrame(frameIndex, playFrames))
		{
			AK::SoundEngine::PostEvent(eventName, FLSound::UniversalGOID());
		}
	}
}