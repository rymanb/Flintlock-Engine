//------------------------------------------------------------------------------
//
// File Name:	ButtonFunction.cpp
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
#include "ButtonFunction.h"
#include "Sprite.h" // Setting tint
#include "FLEventList.h" // Start game event
#include "FLMenuManager.h"
#include "Button.h"
#include "Animation.h"
#include "FLSound.h"
#include "FLGraphics.h"
#include "FLOptions.h"


//******************************************************************************//
// Public Variables															    //
//******************************************************************************//

//******************************************************************************//
// Function Definitions     											        //
//******************************************************************************//

void ButtonFunction::Init()
{
	AddFunc("TestGrow", GROW);
	AddFunc("TestShrink", SHRINK);
	AddFunc("RestartGame", RestartGame);
	AddFunc("StartGame", StartGame);
	AddFunc("StopGame", StopGame);
	AddFunc("PauseGame", PauseGame);
	AddFunc("ResumeGame", ResumeGame);
	AddFunc("Grow", Grow);
	AddFunc("GrowText", GrowText);
	AddFunc("Shrink", Shrink);
	AddFunc("ShrinkText", ShrinkText);
	AddFunc("TintGrey", TintGrey);
	AddFunc("ExtendRight", ExtendRight);
	AddFunc("SwitchToAudioMenu", SwitchToAudioMenu);
	AddFunc("SwitchToGraphicsMenu", SwitchToGraphicsMenu);
	AddFunc("SwitchToSettingsMenu", SwitchToSettingsMenu);
	AddFunc("SwitchToInputMenu", SwitchToInputMenu);
	AddFunc("SwitchToCODAQuitMenu", SwitchToCODAQuit);
	AddFunc("SwitchToCODAQuitMenu2", SwitchToCODAQuit2);
	AddFunc("SwitchToPauseMenu", SwitchToPauseMenu);
	AddFunc("SwitchToDefaultNext", SwitchToDefaultSettingsMenu);
	AddFunc("Switch_HowToPlaySwapAmmo", SwitchToHowToSwapAmmo);
	AddFunc("Switch_HowToPlayAmmoTypes", SwitchToHowToUseAmmo);
	AddFunc("Switch_HowToPlayCombat", SwitchToHowToShoot);
	AddFunc("Switch_HowToPlayReload", SwitchToHowToReload);
	AddFunc("Switch_HowToPlayMovement", SwitchToHowToMove);
	AddFunc("ToMainMenu", ReturnToMainMenu);
	//AddFunc("GoBackFromAudioMenu", GoBackFromAudioMenu);
	//AddFunc("GoBackFromGraphicsMenu", GoBackFromGraphicsMenu);
	//AddFunc("GoBackFromInputMenu", GoBackFromInputMenu);
	//AddFunc("GoBackFromSettingsMenu", GoBackFromSettingsMenu);
	//AddFunc("GoBackFromCODAQuit", GoBackFromCODAQuit);
	AddFunc("GoBackInMenu", GoBackInMenu);
	AddFunc("ToHoverFrame", ToHoverFrame);
	AddFunc("ToDownFrame", ToDownFrame);
	AddFunc("PlaySFXHover", PlaySFXHover);
	AddFunc("PlaySFXDown", PlaySFXDown);
	AddFunc("PlaySFXConfirm", PlaySFXConfirm);
	AddFunc("PlaySFXBack", PlaySFXBack);
	AddFunc("GoToMainMenu", LoadMainMenuScene);
	AddFunc("GoToCredits", LoadCreditsScene);
	AddFunc("SetFullscreen", SetFullscreen);
	AddFunc("SetResolution720", SetResolution720);
	AddFunc("SetResolution1080", SetResolution1080);
	AddFunc("SetResolution4k", SetResolution4k);
	AddFunc("LightingOn", LightingOn);
	AddFunc("LightingOff", LightingOff);
	AddFunc("ShakeOn", ShakeOn);
	AddFunc("ShakeOff", ShakeOff);
	AddFunc("MusicVolumeUp", MusicVolumeUp);
	AddFunc("SFXVolumeUp", SFXVolumeUp);
	AddFunc("AmbienceVolumeUp", AmbienceVolumeUp);
	AddFunc("MusicVolumeDown", MusicVolumeDown);
	AddFunc("SFXVolumeDown", SFXVolumeDown);
	AddFunc("AmbienceVolumeDown", AmbienceVolumeDown);
}

void ButtonFunction::Shutdown()
{

}
// Helper functions /////////////////////////////////////////////////////////////
void ButtonFunction::AddFunc(const char * name, ButtonActionFunc buttonFunc)
{
	mButtonFuncs.emplace(name, buttonFunc);
	mButtonFuncNames.emplace_back(name);
}
// Getters and setters //////////////////////////////////////////////////////////
/*! Gets function by name
* return NULL if not found
*/
void (*ButtonFunction::GetFunc(std::string name)) (ColliderPtr, Component&)
{
	if (mButtonFuncs.contains(name))
	{
		return mButtonFuncs[name];
	}
	else
	{
		return NULL;
	}
}

// Changing button parameters ////////////////////////////////////////////////////////////

// Test functions
void GROW(ColliderPtr obj2, Component& parent)
{
	if (parent.ComponentExists<Transform>())
	{
		// Adds undo
		Transform* formPtr = &parent.ParentHas<Transform>();
		vector2D oldScale = formPtr->Scale();
		Button::ModUndo undo = [formPtr, oldScale]() { formPtr->Scale() = oldScale; };
		Button& bu = parent.ParentHas<Button>();
		bu.AddModUndo(undo, "Undo growing size");
		//struct ChangeButton
		//{
		//	static void ChangeScale(ComponentPtr buttonParent, vector2D scale)
		//	{
		//		if (buttonParent->ComponentExists<Transform>())
		//		{
		//			vector2D& pScale = buttonParent->ParentHas<Transform>().Scale();
		//			pScale = scale;
		//		}
		//	}
		//};
		vector2D& scale = parent.ParentHas<Transform>().Scale();
		scale._x += 5 * Time::DeltaTime();


	}
}

// test function
void SHRINK(ColliderPtr obj2, Component& parent)
{
	if (parent.ComponentExists<Transform>())
	{
		// Adds undo
		Transform* formPtr = &parent.ParentHas<Transform>();
		vector2D oldScale = formPtr->Scale();
		Button::ModUndo undo = [formPtr, oldScale]() { formPtr->Scale() = oldScale; };
		Button& bu = parent.ParentHas<Button>();
		bu.AddModUndo(undo, "Undo shrinking size");

		vector2D& scale = parent.ParentHas<Transform>().Scale();
		scale._x -= 5 * Time::DeltaTime();


	}
}

void Grow(ColliderPtr obj2, Component& parent)
{
	if (parent.ComponentExists<Transform>())
	{
		// Adds undo
		Transform* formPtr = &parent.ParentHas<Transform>();
		vector2D oldScale = formPtr->Scale();
		Button::ModUndo undo = [formPtr, oldScale]() { formPtr->Scale() = oldScale; };
		Button& bu = parent.ParentHas<Button>();
		bu.AddModUndo(undo, "Undo growing size");

		vector2D& scale = parent.ParentHas<Transform>().Scale();
		scale._x += 25;
		scale._y += 25;


	}
}

void Shrink(ColliderPtr obj2, Component& parent)
{
	if (parent.ComponentExists<Transform>())
	{
		// Adds undo
		Transform* formPtr = &parent.ParentHas<Transform>();
		vector2D oldScale = formPtr->Scale();
		Button::ModUndo undo = [formPtr, oldScale]() { formPtr->Scale() = oldScale; };
		Button& bu = parent.ParentHas<Button>();
		bu.AddModUndo(undo, "Undo shrinking size");

		vector2D& scale = parent.ParentHas<Transform>().Scale();
		scale._x -= 25;
		scale._y -= 25;


	}
}

void GrowText(ColliderPtr obj2, Component& parent)
{
	if (parent.ComponentExists<Transform>())
	{
		// Adds undo
		Transform* formPtr = &parent.ParentHas<Transform>();
		vector2D oldScale = formPtr->Scale();
		Button::ModUndo undo = [formPtr, oldScale]() { formPtr->Scale() = oldScale; };
		Button& bu = parent.ParentHas<Button>();
		bu.AddModUndo(undo, "Undo growing text size");

		vector2D& scale = parent.ParentHas<Transform>().Scale();
		scale._x += 10;
		scale._y += 10;


	}
}

void ShrinkText(ColliderPtr obj2, Component& parent)
{
	if (parent.ComponentExists<Transform>())
	{
		// Adds undo
		Transform* formPtr = &parent.ParentHas<Transform>();
		vector2D oldScale = formPtr->Scale();
		Button::ModUndo undo = [formPtr, oldScale]() { formPtr->Scale() = oldScale; };
		Button& bu = parent.ParentHas<Button>();
		bu.AddModUndo(undo, "Undo shrinking text size");

		vector2D& scale = parent.ParentHas<Transform>().Scale();
		scale._x -= 5;
		scale._y -= 5;


	}
}

void ExtendRight(ColliderPtr obj2, Component& parent)
{
	if (parent.ComponentExists<Transform>())
	{
		// Adds undo
		Transform* formPtr = &parent.ParentHas<Transform>();
		vector2D oldScale = formPtr->Scale();
		vector2D oldPos = formPtr->Translation();
		Button::ModUndo undo = [formPtr, oldPos, oldScale]() { formPtr->Scale() = oldScale; formPtr->Translation() = oldPos; };
		Button& bu = parent.ParentHas<Button>();
		bu.AddModUndo(undo, "Undo Growing right");

		vector2D& scale = parent.ParentHas<Transform>().Scale();
		scale._x += 100;
		
		vector2D& pos = parent.ParentHas<Transform>().Translation();
		pos._x += 50;

	}
}

void TintGrey(ColliderPtr obj2, Component& parent)
{
	if (parent.ComponentExists<Sprite>())
	{
		// Adds undo
		Sprite* spritePtr = &parent.ParentHas<Sprite>();
		glm::vec4 oldTint = spritePtr->GetTint();
		Button::ModUndo undo = [spritePtr, oldTint]() { spritePtr->SetTint(oldTint); };
		Button& bu = parent.ParentHas<Button>();
		bu.AddModUndo(undo, "Undo shrinking size");


		Sprite& sprite = parent.ParentHas<Sprite>();
		sprite.SetTint(glm::vec4(.5, .5, .5, 1));


	}
}

void ToHoverFrame(ColliderPtr obj2, Component& parent)
{
	if (parent.ComponentExists<Sprite>())
	{
		Sprite* sprite = &parent.ParentHas<Sprite>();

		unsigned int oldIndex = sprite->FrameIndex();
		Button::ModUndo undo = [sprite, oldIndex]() { sprite->FrameIndex() = oldIndex; };
		Button& bu = parent.ParentHas<Button>();
		bu.AddModUndo(undo, "Undo hover frame setting");

		sprite->FrameIndex() = static_cast<unsigned int>(ButtonFunction::MenuButtonFrames::Hover);

	}
}

void ToDownFrame(ColliderPtr obj2, Component& parent)
{
	if (parent.ComponentExists<Sprite>())
	{
		Sprite* sprite = &parent.ParentHas<Sprite>();

		unsigned int oldIndex = sprite->FrameIndex();
		Button::ModUndo undo = [sprite, oldIndex]() { sprite->FrameIndex() = oldIndex; };
		Button& bu = parent.ParentHas<Button>();
		bu.AddModUndo(undo, "Undo Hold frame setting");

		sprite->FrameIndex() = static_cast<unsigned int>(ButtonFunction::MenuButtonFrames::Down);

	}
}

// Changing Menu Layers /////////////////////////////////////////////////////////////////////////////

void SwitchToAudioMenu(ColliderPtr obj2, Component& parent)
{
	FLEngine::Instance().Get<FLMenuManager>()->GoToNode("Audio Menu");
}

void SwitchToGraphicsMenu(ColliderPtr obj2, Component& parent)
{
	FLEngine::Instance().Get<FLMenuManager>()->GoToNode("Graphics Menu");
}

void SwitchToSettingsMenu(ColliderPtr obj2, Component& parent)
{
	FLEngine::Instance().Get<FLMenuManager>()->GoToNode("Settings Menu");

}

void SwitchToInputMenu(ColliderPtr obj2, Component& parent)
{
	FLEngine::Instance().Get<FLMenuManager>()->GoToNode("Input Menu");
}

void SwitchToCODAQuit(ColliderPtr obj2, Component& parent)
{
	FLEngine::Instance().Get<FLMenuManager>()->GoToNode("CODA Quit");

}

void LoadMainMenuScene(ColliderPtr obj2, Component& parent)
{
	FLEngine::Instance().Get<FLSceneManager>()->SwitchScene("Main Menu");
}

void LoadCreditsScene(ColliderPtr obj2, Component& parent)
{
	FLEngine::Instance().Get<FLSceneManager>()->SwitchScene("Credits");
}

void SwitchToCODAQuit2(ColliderPtr obj2, Component& parent)
{
	FLEngine::Instance().Get<FLMenuManager>()->GoToNode("CODA Quit 2");
}

void SwitchToPauseMenu(ColliderPtr obj2, Component& parent)
{
	FLEngine::Instance().Get<FLMenuManager>()->CloseCurrentMenu();
	FLEngine::Instance().Get<FLMenuManager>()->GoToNode("Pause Menu");
}

void SwitchToHowToReload(ColliderPtr obj2, Component& parent)
{
	FLEngine::Instance().Get<FLMenuManager>()->GoToNode("How To Play (Reload)");
}

void SwitchToHowToMove(ColliderPtr obj2, Component& parent)
{
	FLEngine::Instance().Get<FLMenuManager>()->GoToNode("How To Play (Movement)");
}

void SwitchToHowToShoot(ColliderPtr obj2, Component& parent)
{
	FLEngine::Instance().Get<FLMenuManager>()->GoToNode("How To Play (Combat)");
}

void SwitchToHowToUseAmmo(ColliderPtr obj2, Component& parent)
{
	FLEngine::Instance().Get<FLMenuManager>()->GoToNode("How To Play (Ammo Types)");
}

void SwitchToHowToSwapAmmo(ColliderPtr obj2, Component& parent)
{
	FLEngine::Instance().Get<FLMenuManager>()->GoToNode("How To Play (Ammo Swapping)");
}

void SwitchToDefaultSettingsMenu(ColliderPtr obj2, Component& parent)
{
	FLEngine::Instance().Get<FLMenuManager>()->GoToDefaultNextNode();
}

//void GoBackFromAudioMenu(ColliderPtr obj2, Component& parent)
//{
//	FLEngine::Instance().Get<FLMenuManager>()->GoBackFromNode("Settings Menu", "Audio Menu");
//}
//
//void GoBackFromGraphicsMenu(ColliderPtr obj2, Component& parent)
//{
//	FLEngine::Instance().Get<FLMenuManager>()->GoBackFromNode("Settings Menu", "Graphics Menu");
//}
//
//void GoBackFromInputMenu(ColliderPtr obj2, Component& parent)
//{
//	FLEngine::Instance().Get<FLMenuManager>()->GoBackFromNode("Settings Menu", "Input Menu");
//}
//
//void GoBackFromSettingsMenu(ColliderPtr obj2, Component& parent)
//{
//	FLEngine::Instance().Get<FLMenuManager>()->GoBackFromNode("Settings Menu", "Settings Menu");
//}
//
//void GoBackFromCODAQuit(ColliderPtr obj2, Component& parent)
//{
//	FLEngine::Instance().Get<FLMenuManager>()->GoBackFromNode("Settings Menu", "CODA Quit");
//
//}

void GoBackInMenu(ColliderPtr obj2, Component& parent)
{
	FLEngine::Instance().Get<FLMenuManager>()->GoBackFromCurrentNode();
}

void ReturnToMainMenu(ColliderPtr obj2, Component& parent)
{
	FLMenuManager* menuManager = FLEngine::Instance().Get<FLMenuManager>();
	menuManager->OpenMenu("Settings Menu");

	FLSceneManager* manager = FLEngine::Instance().Get<FLSceneManager>();
	manager->SwitchScene("Main Menu");
}



// Game control ///////////////////////////////////////////////////////////////////////////////

// Hardcoded to restart at level 1, at least for now
void RestartGame(ColliderPtr obj2, Component& parent)
{
	FLSceneManager* manager = FLEngine::Instance().Get<FLSceneManager>();
	manager->SwitchScene("Level 1");
}

void StartGame(ColliderPtr obj2, Component& parent)
{
	//EventList::StartMainGameEvent().Invoke(1);
	FLSceneManager* manager = FLEngine::Instance().Get<FLSceneManager>();
	manager->NextScene();
}

void StopGame(ColliderPtr obj2, Component& parent)
{
	FLSceneManager* manager = FLEngine::Instance().Get<FLSceneManager>();
	manager->Restart() = true;
	manager->Stop() = true;
}

void PauseGame(ColliderPtr obj2, Component& parent)
{
	EventList::PauseGameEvent().Invoke(1); // Gets the game into a paused state


	FLMenuManager* menuManager = FLEngine::Instance().Get<FLMenuManager>();
	menuManager->OpenMenu("Pause Menu", false);
	menuManager->GoToDefaultNextNode(); // RILEY NOTE: Currently, we only have the settings part of the menu, so we just want to transition directly. However, when we have more than just the settings, remove this line
}

void ResumeGame(ColliderPtr obj2, Component& parent)
{
	FLEngine::Instance().Get<FLMenuManager>()->CloseCurrentMenu();

	EventList::ResumeGameEvent().Invoke(1); // Returns game to its state before pausing
}

void PlaySFXHover(ColliderPtr obj2, Component& parent)
{
	if (parent.ComponentExists<Button>())
	{
		parent.ParentHas<Button>().PlaySFXOnButton("PLAY_MENU_BUTTON_HOVER", "Hover");
	}
}

void PlaySFXDown(ColliderPtr obj2, Component& parent)
{
	if (parent.ComponentExists<Button>())
	{
		parent.ParentHas<Button>().PlaySFXOnButton("PLAY_MENU_BUTTON_DOWN", "Hold");
	}
}

void PlaySFXConfirm(ColliderPtr obj2, Component& parent)
{
	if (parent.ComponentExists<Button>())
	{
		parent.ParentHas<Button>().PlaySFXOnButton("PLAY_MENU_BUTTON_CONFIRM", "Release");
	}
}

void PlaySFXBack(ColliderPtr obj2, Component& parent)
{
	if (parent.ComponentExists<Button>())
	{
		parent.ParentHas<Button>().PlaySFXOnButton("PLAY_MENU_BUTTON_BACK", "Release");
	}
}

void SetFullscreen(ColliderPtr obj2, Component& parent)
{
	FLEngine::Instance().Get<FLSys>()->ToggleFullscreen();
}

void SetResolution720(ColliderPtr obj2, Component& parent)
{
	FLEngine::Instance().Get<FLSys>()->setResolution({1280,720});
}

void SetResolution1080(ColliderPtr obj2, Component& parent)
{
	FLEngine::Instance().Get<FLSys>()->setResolution({ 1920,1080});
}

void SetResolution4k(ColliderPtr obj2, Component& parent)
{
	FLEngine::Instance().Get<FLSys>()->setResolution({ 3840,2160 });
}

void LightingOn(ColliderPtr obj2, Component& parent)
{
	FLGfx* gfx = FLEngine::Instance().Get<FLGfx>();
	gfx->LightingDisabled = false;
}

void LightingOff(ColliderPtr obj2, Component& parent)
{
	FLGfx* gfx = FLEngine::Instance().Get<FLGfx>();
	gfx->LightingDisabled = true;
}

void ShakeOn(ColliderPtr obj2, Component& parent)
{
	FLOptions* options = FLEngine::Instance().Get<FLOptions>();
	options->screenShake = true;
}

void ShakeOff(ColliderPtr obj2, Component& parent)
{
	FLOptions* options = FLEngine::Instance().Get<FLOptions>();
	options->screenShake = false;
}

void AmbienceVolumeUp(ColliderPtr obj2, Component& parent)
{
	FLOptions* options = FLEngine::Instance().Get<FLOptions>();
	options->volumeAmbience = std::clamp(options->volumeAmbience + 10, 0.0f, 100.0f);
}

void SFXVolumeUp(ColliderPtr obj2, Component& parent)
{
	FLOptions* options = FLEngine::Instance().Get<FLOptions>();
	options->volumeSFX = std::clamp(options->volumeSFX + 10, 0.0f, 100.0f);
}

void MusicVolumeUp(ColliderPtr obj2, Component& parent)
{
	FLOptions* options = FLEngine::Instance().Get<FLOptions>();
	options->volumeMusic = std::clamp(options->volumeMusic + 10, 0.0f, 100.0f);
}

void AmbienceVolumeDown(ColliderPtr obj2, Component& parent)
{
	FLOptions* options = FLEngine::Instance().Get<FLOptions>();
	options->volumeAmbience = std::clamp(options->volumeAmbience - 10, 0.0f, 100.0f);
}

void SFXVolumeDown(ColliderPtr obj2, Component& parent)
{
	FLOptions* options = FLEngine::Instance().Get<FLOptions>();
	options->volumeSFX = std::clamp(options->volumeSFX - 10, 0.0f, 100.0f);
}

void MusicVolumeDown(ColliderPtr obj2, Component& parent)
{
	FLOptions* options = FLEngine::Instance().Get<FLOptions>();
	options->volumeMusic = std::clamp(options->volumeMusic - 10, 0.0f, 100.0f);
}



// Settings ////////////////////////////////////////////////////////////////////////////////

void EditVolume(ColliderPtr obj2, Component& parent)
{
	//AK::SoundEngine::SetRTPCValue()
}
