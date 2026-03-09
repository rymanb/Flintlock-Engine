//------------------------------------------------------------------------------
//
// File Name:	BehaviourBackgroundAudio.cpp
// Author(s):	Riley Durbin 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "BehaviourBackgroundAudio.h"
#include <../AK/SoundEngine/Common/AkSoundEngine.h>                // Sound engine, type blocking
#include "../../Editor/Data/Audio/Wwise_IDs.h"    // IDs for events and such
#include "FLSound.h"                            // Universal GOID
#include <../Win32/AkFilePackageLowLevelIOBlocking.h>              // Sample low-level I/O implementation
#include "FLInput.h"
#include "FLEventList.h"
#include "Audio.h"

/***************************************************************
* Private Constants
***************************************************************/
const float volumeShift = 5.0F;

enum class BackgroundAudioStates
{
    invalid = -1,
    pIdle = 0,
};

/***************************************************************
* Public function declarations
***************************************************************/
BehaviourBackgroundAudio::BehaviourBackgroundAudio(EntityID id)
    : Behaviour(id, BehaviourType::BackgroundAudio),
    mVolume(50.0F) // 50 is default
{
}

BehaviourBackgroundAudio::~BehaviourBackgroundAudio()
{
}

BehaviourBackgroundAudio& BehaviourBackgroundAudio::operator=(const BehaviourBackgroundAudio& other)
{
    mAmbientBGM = other.mAmbientBGM;
    mAmbientToBattleEvent = other.mAmbientToBattleEvent;
    mBattleToAmbientEvent = other.mAmbientToBattleEvent;
    mBattleTrackState = other.mBattleTrackState;

    return *this;
}

bool BehaviourBackgroundAudio::operator==(const BehaviourBackgroundAudio& other) const
{
    if (mAmbientBGM == other.mAmbientBGM &&
        mAmbientToBattleEvent == other.mAmbientToBattleEvent &&
        mBattleToAmbientEvent == other.mBattleToAmbientEvent &&
        mBattleTrackState == other.mBattleTrackState)
    {
        return true;
    }
    else
    {
        return false;
    }
}

void BehaviourBackgroundAudio::Read(rapidjson::Value& component)
{
    Behaviour::Read(component);

    if (component.HasMember("AmbientBGM"))
        mAmbientBGM = GetMemberValue(component, "AmbientBGM").GetString();
    if (component.HasMember("AmbientToBattleEvent"))
        mAmbientToBattleEvent = GetMemberValue(component, "AmbientToBattleEvent").GetString();
    if (component.HasMember("BattleToAmbientEvent"))
        mBattleToAmbientEvent = GetMemberValue(component, "BattleToAmbientEvent").GetString();
    if (component.HasMember("BattleTrackState"))
        mBattleTrackState = GetMemberValue(component, "BattleTrackState").GetString();
    //if (component.HasMember("StopBattleBGM"))
    //    mStopBattleBGM = GetMemberValue(component, "StopBattleBGM").GetString();

}

void BehaviourBackgroundAudio::Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer)
{
    BehaviourBackgroundAudio& beh = *this;

    writer.StartObject();
    writer.Key("type");
    writer.String(beh.Name().data());

    writer.Key("Curr");
    writer.Int(-1);

    writer.Key("Next");
    writer.Int(0);

    writer.Key("AmbientBGM");
    writer.String(mAmbientBGM.c_str());

    writer.Key("AmbientToBattleEvent");
    writer.String(mAmbientToBattleEvent.c_str());

    writer.Key("BattleToAmbientEvent");
    writer.String(mBattleToAmbientEvent.c_str());

    writer.Key("BattleTrackState");
    writer.String(mBattleTrackState.c_str());

    //writer.Key("StopBattleBGM");
    //writer.String(mStopBattleBGM.c_str());

    writer.EndObject();
}

void BehaviourBackgroundAudio::Init()
{
    if (ComponentExists<Audio>())
    {
        AK::SoundEngine::PostEvent(mBattleTrackState.c_str(), ParentHas<Audio>().GO_ID());
    }
    EventList::RoomStartEvent().SubscribeMember(BehaviourBackgroundAudio, AmbientToBattleBGM, "AmbientToBattle");
    EventList::RoomFinishEvent().SubscribeMember(BehaviourBackgroundAudio, BattleToAmbientBGM, "BattleToAmbient");
}


void BehaviourBackgroundAudio::onInit()
{
    if (ComponentExists<Audio>())
    {
        AK::SoundEngine::PostEvent(mAmbientBGM.c_str(), ParentHas<Audio>().GO_ID());
    }
	/*AK::SoundEngine::PostEvent(L"BGM_STATE_PLAY", FLSound::UniversalGOID());
    AK::SoundEngine::ResetRTPCValue(L"BGM_VOLUME", FLSound::UniversalGOID());*/

    //AK::SoundEngine::PostEvent(L"MENU_THEME_PLAY", FLSound::UniversalGOID());
    //if (ComponentExists<Audio>())
    //{
    //    EventList::StartMainGameEvent().Subscribe([this](int placeholder) { StopAudioEvent(placeholder); }, ActionType::onStart);
    //}
}

void BehaviourBackgroundAudio::onUpdate(float dt)
{
    //if (ComponentExists<Audio>())
    //{
    //    if (ParentECS()->ParentScene()->active)
    //    {
    //        AK::SoundEngine::PostEvent("RESUME_ALL", ParentHas<Audio>().GO_ID());
    //    }
    //    else
    //    {
    //        AK::SoundEngine::PostEvent("PAUSE_ALL", ParentHas<Audio>().GO_ID());
    //    }
    //}
    //switch (static_cast<BackgroundAudioStates>(StateCurr()))
    //{
    //case BackgroundAudioStates::pIdle:
    //    if (Input::KeyReleased(GLFW_KEY_5)) // Play BGM
    //    {
    //        PlayTestTrack_W_States();
    //    }
    //    if (Input::KeyReleased(GLFW_KEY_6)) // Normal mode
    //    {
    //        TestState(TestStates::Normal);
    //    }
    //    if (Input::KeyReleased(GLFW_KEY_7)) // Spooky mode
    //    {
    //        TestState(TestStates::Spooky);
    //    }
    //    if (Input::KeyReleased(GLFW_KEY_8)) // Bright mode
    //    {
    //        TestState(TestStates::Bright);
    //    }
    //    if (Input::KeyDown(GLFW_KEY_MINUS)) // Lower volume
    //    {
    //        mVolume = mVolume - volumeShift;
    //    }
    //    if (Input::KeyDown(GLFW_KEY_EQUAL)) // Increase volume
    //    {
    //        mVolume = mVolume + volumeShift;
    //    }

    //    // Must be last
    //    if (Input::KeyReleased(GLFW_KEY_0)) // Stop all Sound
    //    {
    //        StopAllSound();
    //    }
    //}

    //UpdateVolumeRTPC();

}

void BehaviourBackgroundAudio::onExit()
{
    //if (ComponentExists<Audio>())
    //{
    //    EventList::StartMainGameEvent().Unsubscribe([this](int placeholder) { StopAudioEvent(placeholder); });
    //}
    //AK::SoundEngine::PostEvent(L"STOP_INTROTRACK", FLSound::UniversalGOID());
}

void BehaviourBackgroundAudio::Shutdown()
{
    EventList::RoomStartEvent().Unsubscribe("AmbientToBattle");
    EventList::RoomFinishEvent().Unsubscribe("BattleToAmbient");


}
// Audio playing functions **************************************************

void BehaviourBackgroundAudio::PlayTestTrack_W_States()
{

    AK::SoundEngine::PostEvent(L"BGM_STATE_PLAY", FLSound::UniversalGOID());
}

void BehaviourBackgroundAudio::TestState(TestStates name)
{
    //switch (name)
    //{
    //case TestStates::Normal:
    //    AK::SoundEngine::SetState(AK::sta::BGM_TEST_STATES::GROUP, AK::STATES::BGM_TEST_STATES::STATE::NORMAL);
    //    break;

    //case TestStates::Spooky:
    //    AK::SoundEngine::SetState(AK::STATES::BGM_TEST_STATES::GROUP, AK::STATES::BGM_TEST_STATES::STATE::SPOOKY);
    //    break;

    //case TestStates::Bright:
    //    AK::SoundEngine::SetState(AK::STATES::BGM_TEST_STATES::GROUP, AK::STATES::BGM_TEST_STATES::STATE::BRIGHT);
    //    break;
    //}
}

void BehaviourBackgroundAudio::StopAllSound()
{
    AK::SoundEngine::PostEvent(L"STOP_ALL", FLSound::UniversalGOID());
}

void BehaviourBackgroundAudio::UpdateVolumeRTPC()
{
    AK::SoundEngine::SetRTPCValue(L"BGM_VOLUME", static_cast<AkRtpcValue>(mVolume));
}

void BehaviourBackgroundAudio::StopAudioEvent(int placeholder)
{
    if (ComponentExists<Audio>())
    {
        Audio& audio = ParentHas<Audio>();
        AK::SoundEngine::PostEvent("STOP_ALL", audio.GO_ID());
    }
}

void BehaviourBackgroundAudio::AmbientToBattleBGM(int placeholder)
{
    if (ComponentExists<Audio>())
    {
        Audio& audio = ParentHas<Audio>();
        AK::SoundEngine::PostEvent(mAmbientToBattleEvent.c_str(), audio.GO_ID());
    }
}

void BehaviourBackgroundAudio::BattleToAmbientBGM(int placeholder)
{
    if (ComponentExists<Audio>())
    {
        Audio& audio = ParentHas<Audio>();
        AK::SoundEngine::PostEvent(mBattleToAmbientEvent.c_str(), audio.GO_ID());

    }
}
