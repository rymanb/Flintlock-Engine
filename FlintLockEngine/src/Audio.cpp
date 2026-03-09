//------------------------------------------------------------------------------
//
// File Name:	Audio.cpp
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
#include "Audio.h"
#include "FLSound.h"
#include <../AK/SoundEngine/Common/AkSoundEngine.h>                // Sound engine
#include <../AK/MusicEngine/Common/AkMusicEngine.h>                   // Music Engine, specifically for getting info
#include <../AK/SoundEngine/Common/AkCallback.h>                   // Music Engine, specifically for getting info
#include <../Win32/AkFilePackageLowLevelIOBlocking.h>                   // Sample low-level I/O implementation
#include "Component.h"
#include "FLEngine.h"
#include "Transform.h"
#include "Animation.h"
#include <string>


// For testing
#include "FLInput.h"

#define POSITION_RANGE 100 // NOTE: This is hardcoded for now, and this valuse will probably be standard, but watch for how the range is used, and if it differs


//******************************************************************************//
// Public Variables															    //
//******************************************************************************//

//******************************************************************************//
// Function Declarations												        //
//******************************************************************************//

Audio::Audio(EntityID parent)
	: Component(parent)
    , GOID(FLSound::UniversalGOID()) // Defaults to universall GOID
    , mPausedEvent()
    , isPaused(false)
{

}

Audio::Audio(const Audio& other) : Component(other)
{
	*this = other;
}


Audio::~Audio()
{

}

bool Audio::operator==(Audio const& other) const
{
    if (GOID == other.GOID &&
        GOName == other.GOName &&
        mAnimEventName == other.mAnimEventName &&
        mPlayFrames == other.mPlayFrames)
    {
        return true;
    }
    else
    {
        return false;
    }
}


Audio Audio::Clone() const
{
	return Audio(*this);
}

Audio& Audio::operator=(const Audio& other)
{
    GOName = other.GOName;
    mAnimEventName = other.mAnimEventName;
    mPlayFrames = other.mPlayFrames;
    isPaused = false;
    
    return *this;
}

void Audio::Read(rapidjson::Value& component)
{	
	if (component.HasMember("Name"))
	{
        std::string name = GetMemberValue(component, "Name").GetString();
        GOName = name;
	}

    if (component.HasMember("AnimationAudioName"))
    {
        mAnimEventName = GetMemberValue(component, "AnimationAudioName").GetString();
    }
    
    if (component.HasMember("PlayOnFrames"))
    {
        std::string playOnFrames = GetMemberValue(component, "PlayOnFrames").GetString();

        mPlayFrames.clear(); // makes sure frames don't carry over from the archetype
        JsonHelper::StringToUIList(mPlayFrames, playOnFrames);
    }
}



void Audio::Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer)
{
    Audio& auh = *this;

    // Writes type (just audio)
    writer.StartObject();
    writer.Key("type");
    writer.String(auh.Name().data());

    // Writes wwise game object name
    writer.Key("Name");
    writer.String(GOName.c_str());

    // If any, writes name of animation wwise audio event
    if (!mAnimEventName.empty())
    {
        writer.Key("AnimationAudioName");
        writer.String(mAnimEventName.c_str());
    }

    // If any, writes string of animation frame numbers to play audio
    if (!mPlayFrames.empty())
    {
        writer.Key("PlayOnFrames");
        std::string frameList;
        JsonHelper::UIListToString(frameList, mPlayFrames);
        writer.String(frameList.c_str());
    }
    

    writer.EndObject();

}

void Audio::Init()
{
    if (GOName == FLSound::UniversalEmitterName()) // Just sets to default emitter GOID
    {
        GOID = FLSound::UniversalGOID();
    }
    else if (GOName == FLSound::UniversalListenerName()) // Just sets to standard listener GOID
    {
        GOID = FLSound::UniversalListener();
    }
    else // Makes a new GO with given name
    {
        GOID = FLEngine::Instance().Get<FLSound>()->AddGO(GOName.c_str());
    }
}

void Audio::Update(float dt)
{
    if (/*Input::KeyPressed(GLFW_KEY_BACKSLASH)*/Time::IsFrozen() )
    {
        if (!isPaused)
        {
            mPausedEvent = AK::SoundEngine::PostEvent("PAUSE_ALL", GOID, AkCallbackType::AK_EnableGetMusicPlayPosition);
            isPaused = true;
        }

        
        //AkSegmentInfo segInfo;
        //AkSegmentInfo& thisWork = segInfo;

        //AK::MusicEngine::GetPlayingSegmentInfo(mPausedEvent, thisWork);

        //AkTimeMs playTime;
        //AK::SoundEngine::GetSourcePlayPosition(mPausedEvent, &playTime);
        //
        //AK::SoundEngine::PostEvent("DEEZ_NUTS", GOID);
        //AK::SoundEngine::GetSourcePlayPosition();
    /*    AK::MusicEngine::GetPlayingSegmentInfo;*/
    }
    else
    //if (Input::KeyPressed(GLFW_KEY_SLASH))
    {
        if (isPaused)
        {
            AK::SoundEngine::PostEvent("RESUME_ALL", GOID);
            isPaused = false;
        }


        //AkSegmentInfo segInfo;
        //AK::MusicEngine::GetPlayingSegmentInfo(mPausedEvent, segInfo);

        //AkTimeMs playTime;
        //AK::SoundEngine::GetSourcePlayPosition(mPausedEvent, &playTime);
    }
	if (ComponentExists<Transform>())
	{
        // In-game position
        vector2D translation = ParentHas<Transform>().Translation();

        // Translates window coords to ak coords
        AkVector position;
        GLFWwindow* window = glfwGetCurrentContext();

        int winWidth, winHeight;
        glfwGetWindowSize(window, &winWidth, &winHeight);

        position.X = PixelsToAKPos_X(translation._x, winWidth);
        position.Z = PixelsToAKPos_Y(translation._y, winHeight); // In wwise, z is y axis
        position.Y = 0;

        // Sets axis with z as front (same as our y)
        AkVector orientationFront;
        orientationFront.Z = 1;
        orientationFront.Y = orientationFront.X = 0;

        // Sets axis with y pointing up (same as our z, if we had one)
        AkVector orientationTop;
        orientationTop.X = orientationTop.Z = 0;
        orientationTop.Y = 1;

        AkSoundPosition soundPos;
        soundPos.Set(position, orientationFront, orientationTop);
        AK::SoundEngine::SetPosition(GOID, soundPos);

	}

    if (ComponentExists<Animation>() || ComponentExists<Animator>())
    {
        PlayAnimationAudio();
    }
}

void Audio::Shutdown()
{
    // Universal GOs are freed on audio shutdown only
    if (GOID != FLSound::UniversalGOID() && GOID != FLSound::UniversalListener())
    {
        PlayEvent("STOP_ALL", GOID);
        FLEngine::Instance().Get<FLSound>()->RemoveGO(GOID);
    }
    else // Doesn't remove GOID, but stops audio. RILEY NOTE: If you find the need to keep audio on the universal channel playing past reset, look at this
    {
        PlayEvent("STOP_ALL", GOID);
    }
}



// Event Functions

void Audio::SetGOName(std::string_view name)
{
    // Removes GO from sound manager
    if (GOID != FLSound::UniversalGOID() && GOID != FLSound::UniversalListener()) // if not universal
    {
        PlayEvent("STOP_ALL", GOID);                         // Stops audio
        FLEngine::Instance().Get<FLSound>()->RemoveGO(GOID); // Removes from manager
    }
    else // Doesn't remove GOID, but stops audio (universal GOs are removed on manager shutdown only)
    {
        PlayEvent("STOP_ALL", GOID);
    }

    GOName = name; // Sets name

    Init(); // Re-inits with new object name
}

const std::string Audio::GetPlayFrames()
{
    std::string frames = "";
    JsonHelper::UIListToString(frames, mPlayFrames); // Converts play frames into string
    return frames;
}

void Audio::SetPlayFrames(std::string_view framesList)
{
    mPlayFrames.clear();
    JsonHelper::StringToUIList(mPlayFrames, framesList.data()); // Converts string to play frames list
}

void Audio::PlayEvent(const char* eventName, AkGameObjectID GOID)
{
	AK::SoundEngine::PostEvent(eventName, GOID);
}

// Helper functions
float Audio::PixelsToAKPos_X(float x, int scrnWidth)
{
    return (((x / scrnWidth)) * POSITION_RANGE * 2);
}

float Audio::PixelsToAKPos_Y(float y, int scrnHeight)
{
    return (((y / scrnHeight)) * POSITION_RANGE * 2);
}

bool Audio::IndexIsPlayFrame(const unsigned int frameIndex, std::vector<unsigned int>playFrames)
{
    if (std::find(playFrames.begin(), playFrames.end(), frameIndex) != playFrames.end())
        return true;
    else
        return false;
}


void Audio::PlayAnimationAudio()
{

    if (ComponentExists<Animation>())
    {
        Animation& anim = ParentHas<Animation>();

        if (anim.IsRunning())
        {

            const float frameDelay = anim.FrameDelay();
            const unsigned int frameIndex = anim.FrameIndex();
            if (frameDelay - Time::DeltaTime() <= 0 && IndexIsPlayFrame(frameIndex, mPlayFrames))
            {
                AK::SoundEngine::PostEvent(mAnimEventName.c_str(), GOID);
            }
        }
    }
}