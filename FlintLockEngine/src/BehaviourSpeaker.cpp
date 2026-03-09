//------------------------------------------------------------------------------
//
// File Name:	BehaviourSpeaker.cpp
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
#include "Behaviour.h"
#include "BehaviourSpeaker.h"
#include <../AK/SoundEngine/Common/AkSoundEngine.h>                // Sound engine, type blocking
#include "../../Editor/Data/Audio/Wwise_IDs.h"    // IDs for events and such
#include "FLSound.h"                            // Universal GOID
#include <../Win32/AkFilePackageLowLevelIOBlocking.h>              // Sample low-level I/O implementation
#include "FLInput.h"
#include "Audio.h"
#include <../AK/SoundEngine/Common/AkTypes.h>

// For testing
#include "FLEvent.h"

#define POSITION_RANGE 100
/***************************************************************
* Private Constants
***************************************************************/
enum class SpeakerStates
{
    pInvalid = -1,
    pIdle = 0
};
/***************************************************************
* Public function declarations
***************************************************************/

// Test code

// Main code


BehaviourSpeaker::BehaviourSpeaker(EntityID id)
    : Behaviour(id, BehaviourType::Speaker),
    mVolume(50.0F) // 50 is default
{
}

BehaviourSpeaker::~BehaviourSpeaker()
{
}


void BehaviourSpeaker::onInit()
{
    AK::SoundEngine::ResetRTPCValue(L"BGM_VOLUME", FLSound::UniversalGOID()); // Left in for now, but this is for background
    //event.TestAdd(TestEvent);
}

void BehaviourSpeaker::onUpdate(float dt)
{
	UNREFERENCED_PARAMETER(dt);

    switch (static_cast<SpeakerStates>(StateCurr()))
    {
    case SpeakerStates::pIdle:
        if (Input::KeyPressed(GLFW_KEY_P))
        {
            if (ComponentExists<Audio>())
            {
                ParentHas<Audio>().PlayEvent("PLAY_AMBIENCE", ParentHas<Audio>().GO_ID());
            }
        }
        if (Input::KeyPressed(GLFW_KEY_O)) // The letter o
        {
            if (ComponentExists<Audio>())
            {
                ParentHas<Audio>().PlayEvent("STOP_ALL", ParentHas<Audio>().GO_ID());
            }
        }
    }
    //UpdateSoundObject();




    //UpdateVolumeRTPC(); RTPC controls the event, so don't need to update in two places, but this code can be reused for other variables
}

void BehaviourSpeaker::onExit()
{
    //event.TestRemove();
}


// Audio functions **************************************************
void BehaviourSpeaker::UpdateVolumeRTPC()
{
    AK::SoundEngine::SetRTPCValue(L"BGM_VOLUME", static_cast<AkRtpcValue>(mVolume));
}




//void BehaviourSpeaker::UpdateSoundObject()
//{
//    if (ComponentExists<Transform>() && ComponentExists<Audio>())
//    {
//        // In-game position
//        vector2D translation = ParentHas<Transform>().Translation();
//
//        AkVector position;
//        // Translating window to ak
//        GLFWwindow* window = glfwGetCurrentContext();
//
//        int winWidth, winHeight;
//        glfwGetWindowSize(window, &winWidth, &winHeight);
//
//        position.X = PixelsToAKPos_X(translation._x, winWidth);
//        position.Z = PixelsToAKPos_Y(translation._y, winHeight);
//
//        AkVector orientationFront;
//        orientationFront.Z = 1;
//        orientationFront.Y = orientationFront.X = 0;
//
//        AkVector orientationTop;
//        orientationTop.X = orientationTop.Z = 0;
//        orientationTop.Y = 1;
//
//        AkSoundPosition soundPos;
//        soundPos.Set(position, orientationFront, orientationTop);
//        AK::SoundEngine::SetPosition(ParentHas<Audio>().GO_ID(), soundPos);
//
//        
//        /*
//        // Sets listener pos to object pos
//        listenerTransform.
//        listenerTransform.Set(translation._x, 0, translation._y, 0, 0, 0, 0, 0, 0);
//        
//
//        AkGameObjectID id = ParentHas<Audio>().GO_ID();
//        AK::SoundEngine::SetPosition(id, listenerTransform);
//        */
//        // Test code
//        /*
//        if (Input::KeyPressed(GLFW_KEY_L))
//        {
//            /*
//            testX += testVel;
//            position.X = testX;
//            soundPos.Set(position, orientationFront, orientationTop);
//            AK::SoundEngine::SetPosition(FLSound::UniversalListener(), soundPos);
//            */
//            /*
//            translation._x += 100;
//            listenerTransform.Set(translation._x, 0, translation._y, 0, 0, 0, 0, 0, 0);
//            AkGameObjectID id = FLSound::UniversalListener();
//            AK::SoundEngine::SetPosition(id, listenerTransform);
//            */
//        }
//        if (Input::KeyPressed(GLFW_KEY_K))
//        {
//            testX -= testVel;
//            position.X = testX;
//            soundPos.Set(position, orientationFront, orientationTop);
//            AK::SoundEngine::SetPosition(FLSound::UniversalListener(), soundPos);
//            /*
//            translation._x += 100;
//            listenerTransform.Set(translation._x, 0, translation._y, 0, 0, 0, 0, 0, 0);
//            AkGameObjectID id = FLSound::UniversalListener();
//            AK::SoundEngine::SetPosition(id, listenerTransform);
//            */
//        }
//        
//    }
//}
//
//float BehaviourSpeaker::PixelsToAKPos_X(float x, int scrnWidth)
//{
//    return (((x / scrnWidth) - .5f) * POSITION_RANGE);
//}
//
//float BehaviourSpeaker::PixelsToAKPos_Y(float y, int scrnHeight)
//{
//    return -(((y / scrnHeight) - .5f) * POSITION_RANGE);
//}