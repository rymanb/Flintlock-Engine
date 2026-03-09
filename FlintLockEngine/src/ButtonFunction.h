#pragma once
//------------------------------------------------------------------------------
//
// File Name:	ButtonFunction.h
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
#include "Core.h"
#include "Module.h"
#include "Collider.h"
#include "Component.h"
#include "FLEvent.h"

//******************************************************************************//
// Definitions  														        //
//******************************************************************************//

// Each function should take:
// A collider *, for recieving the mouse collider
// A component &, for using the button component that calls it

class FL_API ButtonFunction
{
public:
	static enum class MenuButtonFrames {
		Idle = 0,
		Hover = 1,
		Down = 2
	};
	using ButtonActionFunc = void(*)(ColliderPtr, Component&);

	static ButtonFunction& Instance()
	{
		static ButtonFunction instance;
		return instance;
	}

	static void Init();

	static void Shutdown();

	static ButtonActionFunc GetFunc(std::string name);

	static const std::vector<std::string>& GetFuncNames() { return mButtonFuncNames; }

private:
	static std::unordered_map<std::string, ButtonActionFunc> mButtonFuncs;

	static std::vector<std::string> mButtonFuncNames;

	ButtonFunction() = default;
	~ButtonFunction() {};

	// Helper functions
	static void AddFunc(const char* name, ButtonActionFunc buttonFunc);
};

void GROW(ColliderPtr obj2, Component& parent);

void SHRINK(ColliderPtr obj2, Component& parent);

void Grow(ColliderPtr obj2, Component& parent);

void Shrink(ColliderPtr obj2, Component& parent);

void GrowText(ColliderPtr obj2, Component& parent);

void ShrinkText(ColliderPtr obj2, Component& parent);

void ExtendRight(ColliderPtr obj2, Component& parent);


void TintGrey(ColliderPtr obj2, Component& parent);

// Change button frames

void ToHoverFrame(ColliderPtr obj2, Component& parent);
void ToDownFrame(ColliderPtr obj2, Component& parent);

// Switch to scene

void SwitchToAudioMenu(ColliderPtr obj2, Component& parent);

void SwitchToGraphicsMenu(ColliderPtr obj2, Component& parent);

void SwitchToSettingsMenu(ColliderPtr obj2, Component& parent);

void SwitchToInputMenu(ColliderPtr obj2, Component& parent);

void SwitchToCODAQuit(ColliderPtr obj2, Component& parent);

void SwitchToPauseMenu(ColliderPtr obj2, Component& parent);

// Switch scene - How to play

void SwitchToHowToReload(ColliderPtr obj2, Component& parent);

void SwitchToHowToMove(ColliderPtr obj2, Component& parent);

void SwitchToHowToShoot(ColliderPtr obj2, Component& parent);

void SwitchToHowToUseAmmo(ColliderPtr obj2, Component& parent);

void SwitchToHowToSwapAmmo(ColliderPtr obj2, Component& parent);

void SwitchToCODAQuit(ColliderPtr obj2, Component& parent);

void LoadMainMenuScene(ColliderPtr obj2, Component& parent);
void LoadCreditsScene(ColliderPtr obj2, Component& parent);
void SwitchToCODAQuit2(ColliderPtr obj2, Component& parent);


void SwitchToDefaultSettingsMenu(ColliderPtr obj2, Component& parent);

// Go back

//void GoBackFromAudioMenu(ColliderPtr obj2, Component& parent);
//
//void GoBackFromGraphicsMenu(ColliderPtr obj2, Component& parent);
//
//void GoBackFromInputMenu(ColliderPtr obj2, Component& parent);
//
//void GoBackFromSettingsMenu(ColliderPtr obj2, Component& parent);
//
//void GoBackFromCODAQuit(ColliderPtr obj2, Component& parent);

void GoBackInMenu(ColliderPtr obj2, Component& parent);

void ReturnToMainMenu(ColliderPtr obj2, Component& parent);


// Game Control

void RestartGame(ColliderPtr obj2, Component& parent);

void StartGame(ColliderPtr obj2, Component& parent);

void StopGame(ColliderPtr obj2, Component& parent);

void PauseGame(ColliderPtr obj2, Component& parent);

void ResumeGame(ColliderPtr obj2, Component& parent);

// SFX

void PlaySFXHover(ColliderPtr obj2, Component& parent);

void PlaySFXDown(ColliderPtr obj2, Component& parent);

void PlaySFXConfirm(ColliderPtr obj2, Component& parent);

void PlaySFXBack(ColliderPtr obj2, Component& parent);

// SETTINGS

void SetFullscreen(ColliderPtr obj2, Component& parent);
void SetResolution720(ColliderPtr obj2, Component& parent);
void SetResolution1080(ColliderPtr obj2, Component& parent);
void SetResolution4k(ColliderPtr obj2, Component& parent);

void LightingOn(ColliderPtr obj2, Component& parent);
void LightingOff(ColliderPtr obj2, Component& parent);

void ShakeOn(ColliderPtr obj2, Component& parent);
void ShakeOff(ColliderPtr obj2, Component& parent);

void AmbienceVolumeUp(ColliderPtr obj2, Component& parent);
void SFXVolumeUp(ColliderPtr obj2, Component& parent);
void MusicVolumeUp(ColliderPtr obj2, Component& parent);
void AmbienceVolumeDown(ColliderPtr obj2, Component& parent);
void SFXVolumeDown(ColliderPtr obj2, Component& parent);
void MusicVolumeDown(ColliderPtr obj2, Component& parent);



//******************************************************************************//
// Public constants														        //
//******************************************************************************//

//******************************************************************************//
// Public structures													        //
//******************************************************************************//