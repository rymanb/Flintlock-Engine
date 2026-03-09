//------------------------------------------------------------------------------
//
// File Name:	FLSound.cpp
// Author(s):	Riley Durbin 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------------------------
// Reference for Wwise initialization code:
// https://www.audiokinetic.com/fr/library/edge/?source=SDK&id=workingwithsdks_initialization.html
//------------------------------------------------------------------------------------------------

#include "stdafx.h"

#include <string>                                               // Note: Could be temp

#include "FLSound.h"                                            // FL sound engine header

#include <../AK/SoundEngine/Common/AkMemoryMgr.h>                  // Memory Manager interface


#include <../AK/SoundEngine/Common/AkModule.h>                     // Default memory manager


#include <../AK/SoundEngine/Common/IAkStreamMgr.h>                 // Streaming Manager


#include <../AK/Tools/Common/AkPlatformFuncs.h>                    // Thread defines


#include <../AK/samples/Win32/AkFilePackageLowLevelIOBlocking.h>   // Sample low-level I/O implementation


#include <../AK/SoundEngine/Common/AkSoundEngine.h>                // Sound engine


#include <../AK/MusicEngine/Common/AkMusicEngine.h>                   // Music Engine



#include "../../../../Editor/Data/Audio/Wwise_IDs.h"

//#include "../../../../Dependancies/include/Wwise/AK/Plugin/AllPluginsFactories.h" // Plugins: Vorbis, reverb, silence
// Plugins /////////////////////////////////////////////////////////////////////////////////
#include <AK/Plugin/AkVorbisDecoderFactory.h>                   // Vorbis decompression

#include <AK/Plugin/AkRoomVerbFXFactory.h>						// RoomVerb

#include <AK/Plugin/AkSilenceSourceFactory.h>					// Silence generator



// Riley Note: For testing
#include "FLInput.h"
#include "Audio.h"



// Include for communication between Wwise and the game -- Not needed in the release version
#ifndef _RELEASE
    #include <AK/Comm/AkCommunication.h>
#endif // AK_OPTIMIZED

#define TEST 0


// Bank file names
#define BANKNAME_INIT L"Init.bnk"
#define BANKNAME_MASTER L"Master_Bank.bnk"
#define BANKNAME_PROJECT_RUSH L"ProjectRushSoundBank.bnk"


#include <assert.h>


// Riley Note: For testing only
FLSound* testSound = 0;

const std::string FLSound::mUniversalEmitterName = "StdEmitter";
const std::string FLSound::mUniversalListenerName = "StdListener";

enum class AudioID
{
    DefaultListenerGOID = 0,
    UniversalGOID = 1
};

/***************************************************************
* Public function declarations
***************************************************************/

AkGameObjectID FLSound::AddGO(const char* name)
{
    // RILEY NOTE: for when doing spatial audio for bullets, or other things that may have audio components named the same, maybe do a make unique for the name
    /*
    AkGameObjectID newGOID = 0;
    if (GOID_List.capacity() == 0)
    {
        newGOID = 3;
    }
    */
    AkGameObjectID newGOID = GOID_List.size() ? GOID_List.back() + 1 : 0; // Gets the next available GOID number

    // Ensures GO name is unique
    std::string uniqueName = name;
    if (uniqueName != mUniversalEmitterName && uniqueName != mUniversalListenerName)
    {
        uniqueName = name + std::string("_ID:") + std::to_string(newGOID);
    }
    AK::SoundEngine::RegisterGameObj(newGOID, uniqueName.c_str());
    GOID_List.push_back(newGOID);
    //GOID_List.insert(GOID_List.begin(), newGOID);

    return newGOID;
}

void FLSound::RemoveGO(AkGameObjectID removeID)
{
 
    AK::SoundEngine::UnregisterGameObj(removeID); // Unregisters from Wwise
    for (int i = 0; i < GOID_List.size(); ++i) // Removes ID from list
    {
        AkGameObjectID ID = GOID_List[i];
        if (ID == removeID)
        {
            GOID_List.erase(GOID_List.begin() + i);
            break; // Only one instance of ID
        }
    }
    //std::sort() RILEY NOTE: Watch if you need this, or something like it, for goids
}

FLSound::FLSound()
    :   Module()
    ,   mG_lowLevelIO()
    ,   mInit_bankID()
    ,   mMaster_bankID()
{

}
void FLSound::Init()
{
    WwiseAudioInit();
    WwiseAudioRead();

    // Riley Note: Sound test code, will remove later
    testSound = new FLSound;
#ifdef TEST
    //testSound->PlayTestTrack_W_States();
#endif // !1
}

void FLSound::Update()
{
    /*
    if (Input::KeyReleased(GLFW_KEY_1))
    {
        testSound->PlayTestTrack();
    }
    if (Input::KeyReleased(GLFW_KEY_2)) // The letter O
    {
        testSound->StopTestTrack();
    }
    if (Input::KeyReleased(GLFW_KEY_3))
    {
        testSound->TurnUpTestTrack();
    }
    if (Input::KeyReleased(GLFW_KEY_4)) // The letter O
    {
        testSound->TurnDownTestTrack();
    }
    if (Input::KeyReleased(GLFW_KEY_V))
    {
        testSound->PlayTestTrack_W_Switches();
    }
    if (Input::KeyReleased(GLFW_KEY_B))
    {
        testSound->TestSwitch(TestSwitches::Normal);
    }
    if (Input::KeyReleased(GLFW_KEY_N))
    {
        testSound->TestSwitch(TestSwitches::Spooky);
    }
    if (Input::KeyReleased(GLFW_KEY_M))
    {
        testSound->TestSwitch(TestSwitches::Bright);
    }
    /*
    if (Input::KeyReleased(GLFW_KEY_5))
    {
        testSound->PlayTestTrack_W_States();
    }
    if (Input::KeyReleased(GLFW_KEY_6))
    {
        testSound->TestState(TestStates::Normal);
    }
    if (Input::KeyReleased(GLFW_KEY_7))
    {
        testSound->TestState(TestStates::Spooky);
    }
    if (Input::KeyReleased(GLFW_KEY_8))
    {
        testSound->TestState(TestStates::Bright);
    }

    // Must be last
    if (Input::KeyReleased(GLFW_KEY_0))
    {
        testSound->StopAllSound();
    }
    */
    
    WwiseAudioUpdate();
    
	// suspend the sound engine if the game is not active


	
    
}

void FLSound::Shutdown()
{
    WwiseAudioShutdown();
}

void FLSound::PlayTestTrack(void)
{
    AK::SoundEngine::PostEvent(L"PLAY_INTROTRACK", mUniversalGOID);
}

void FLSound::StopTestTrack(void)
{
    AK::SoundEngine::PostEvent(L"STOP_INTROTRACK", mUniversalGOID);
}

void FLSound::TurnUpTestTrack(void)
{
    AK::SoundEngine::PostEvent(L"INCREASE_VOICE_VOLUME_BGM_TEST", mUniversalGOID);
}

void FLSound::TurnDownTestTrack(void)
{
    AK::SoundEngine::PostEvent(L"RESET_VOICE_VOLUME_BGM_TEST", mUniversalGOID);
}

void FLSound::PlayTestTrack_W_Switches(void)
{
    AK::SoundEngine::PostEvent(L"BGM_SWITCH_PLAY", mUniversalGOID);
}

void FLSound::TestSwitch(TestSwitches name)
{
    switch (name)
    {
    case TestSwitches::Normal :
        AK::SoundEngine::PostEvent(L"BGM_SET_SWITCH_NORMAL", mUniversalGOID);
        break;

    case TestSwitches::Spooky :
        AK::SoundEngine::PostEvent(L"BGM_SET_SWITCH_SPOOKY", mUniversalGOID);
        break;
    
    case TestSwitches::Bright :
        AK::SoundEngine::PostEvent(L"BGM_SET_SWITCH_BRIGHT", mUniversalGOID);
        break;
    }
}

void FLSound::SuspendAudio()
{
    AK::SoundEngine::Suspend();
}


void FLSound::PostEvent(std::string eventName, AkGameObjectID GOID)
{
    AK::SoundEngine::PostEvent(eventName.c_str(), GOID);
}

void FLSound::UpdateRTPC(std::string_view variableName, AkRtpcValue value, AkGameObjectID GOID)
{
    AK::SoundEngine::SetRTPCValue(variableName.data(), value, GOID);
}




/***************************************************************
* Private function declarations
***************************************************************/

void FLSound::WwiseAudioInit(void)
{
    AkMemSettings memSettings;
    AK::MemoryMgr::GetDefaultSettings(memSettings);

    if (AK::MemoryMgr::Init(&memSettings) != AK_Success)
    {
        assert(!"Could not create the memory manager.");
    }

    //

// Create and initialize an instance of the default streaming manager. Note

// that you can override the default streaming manager with your own. 

//


    AkStreamMgrSettings stmSettings;
    AK::StreamMgr::GetDefaultSettings(stmSettings);

    // Customize the Stream Manager settings here.


    if (!AK::StreamMgr::Create(stmSettings))
    {
        assert(!"Could not create the Streaming Manager");
    }

    //

    // Create a streaming device with blocking low-level I/O handshaking.

    // Note that you can override the default low-level I/O module with your own. 

    //

    AkDeviceSettings deviceSettings;
    AK::StreamMgr::GetDefaultDeviceSettings(deviceSettings);

    // Customize the streaming device settings here.


    // CAkFilePackageLowLevelIOBlocking::Init() creates a streaming device

    // in the Stream Manager, and registers itself as the File Location Resolver.

    if (mG_lowLevelIO.Init(deviceSettings) != AK_Success)
    {
        assert(!"Could not create the streaming device and Low-Level I/O system");
    }

    //

// Create the Sound Engine

// Using default initialization parameters

//


    AkInitSettings initSettings;
    AkPlatformInitSettings platformInitSettings;
    AK::SoundEngine::GetDefaultInitSettings(initSettings);
    AK::SoundEngine::GetDefaultPlatformInitSettings(platformInitSettings);

    if (AK::SoundEngine::Init(&initSettings, &platformInitSettings) != AK_Success)
    {
        assert(!"Could not initialize the Sound Engine.");
    }

    //

    // Initialize the music engine

    // Using default initialization parameters

    //


    AkMusicSettings musicInit;
    AK::MusicEngine::GetDefaultInitSettings(musicInit);

    if (AK::MusicEngine::Init(&musicInit) != AK_Success)
    {
        assert(!"Could not initialize the Music Engine.");
    }

    //

    // Initialize Spatial Audio

    // Using default initialization parameters

    //


#ifndef _RELEASE
     //

    // Initialize communications (not in release build!)

    //

    AkCommSettings commSettings;
    AK::Comm::GetDefaultInitSettings(commSettings);
    if (AK::Comm::Init(commSettings) != AK_Success)
    {
        assert(!"Could not initialize communication.");
    }
#endif

}

void FLSound::WwiseAudioRead(void)
{
    mG_lowLevelIO.SetBasePath(AKTEXT("Data/Audio/"));
    AK::StreamMgr::SetCurrentLanguage(AKTEXT("English(US)"));

    // Loads init bank
    AKRESULT eResult = AK::SoundEngine::LoadBank(BANKNAME_INIT, mInit_bankID);
    assert(eResult == AK_Success);

    // Loads main bank
    eResult = AK::SoundEngine::LoadBank(BANKNAME_PROJECT_RUSH, mMaster_bankID);
    assert(eResult == AK_Success);

    // Adding universal game objects
    AkGameObjectID MY_DEFAULT_LISTENER = AddGO(mUniversalListenerName.c_str());
    AK::SoundEngine::SetDefaultListeners(&MY_DEFAULT_LISTENER, 1);

    AddGO(mUniversalEmitterName.c_str());
}


void FLSound::WwiseAudioUpdate(void)
{
    AK::SoundEngine::WakeupFromSuspend();
    AK::SoundEngine::RenderAudio();
}

void FLSound::WwiseAudioShutdown(void)
{

    AK::SoundEngine::UnregisterAllGameObj();
    GOID_List.clear();

    AK::SoundEngine::UnloadBank(mMaster_bankID, NULL);
    AK::SoundEngine::UnloadBank(mInit_bankID, NULL);

    AK::SoundEngine::ClearBanks();

#ifndef _RELEASE
    //

    // Terminate Communication Services

    //

    AK::Comm::Term();
#endif // DEBUG

    //

    // Terminate the music engine

    //
    AK::MusicEngine::Term();

    //

    // Terminate the sound engine

    //

    AK::SoundEngine::Term();

    // Terminate the streaming device and streaming manager


    // CAkFilePackageLowLevelIOBlocking::Term() destroys its associated streaming device 

    // that lives in the Stream Manager, and unregisters itself as the File Location Resolver.

    mG_lowLevelIO.Term();

    if (AK::IAkStreamMgr::Get())
        AK::IAkStreamMgr::Get()->Destroy();

    // Terminate the Memory Manager

    AK::MemoryMgr::Term();
}


void WwiseAudioTriggerEvent(std::string chosenEvent)
{
    UNREFERENCED_PARAMETER(chosenEvent);
}

