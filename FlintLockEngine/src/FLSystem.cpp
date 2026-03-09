//------------------------------------------------------------------------------
//
// File Name:	FLSystem.cpp
// Author(s):	Ryman Barnett 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

//******************************************************************************//
// Include  																	//
//******************************************************************************//
#include "stdafx.h"
#include "FLSystem.h"
#include "FLGraphics.h"
#include "FLInput.h"
#include "FLControllerInput.h"
#include "FLTime.h"
#include "SharedData.h"
#include "FLSound.h"
#include "FLEngine.h"
#include <filesystem>
#include <shlobj.h>
#include <shlwapi.h>
#include <comdef.h>  // you will need this
#include "SceneViewPannel.h"

#include "FLEventList.h" // For event list singleton
#include "ButtonFunction.h" // For button function singleton
#include "UIFunction.h" //  For UI function singlton
#include "CameraHandler.h"


//******************************************************************************//
// Public variables  															//
//******************************************************************************//

// Initialize system values
std::vector<bool> Input::keyStates;
std::vector<bool> Input::mouseStates;
//std::vector<bool> Input::usedKeyStates; // not used rn
//std::vector<bool> Input::usedMouseButtons;
//std::vector<int> Input::checkKeyStates;
//std::vector<int> Input::checkMouseButtons;
float Time::dt = 0;
float Time::eDT = 0;
float Time::unscaledDt = 0;
float Time::slowdownFactor = 0.0f;
float Time::timeScale = 1.0f;
bool Time::frozen = 0;
bool Time::slowed = 0;
bool Time::done = 1;
bool Time::holdSlowdown = 0;
float Time::lastTime = 0;
float Time::runtime = 0;

EnemyInformation SharedData::mEnemyComs;

float Time::mElapsedTime = 0;
float Time::mLerpFactor = 0;
float Time::mDuration = 0;

// Controller input
int FLControllerInput::mJoystickID = (int)ControllerState::Disconnected;
bool FLControllerInput::mGamepadConnected = false;
GLFWgamepadstate FLControllerInput::mPrevGamepadState;


// Event List
Action<int> EventList::playerWinEvent;
Action<int> EventList::restartMainGame;
Action<int> EventList::stopMainGame;
Action<int> EventList::startMainGame;
Action<int> EventList::playerReloadFinish;
Action<int> EventList::roomStart;
Action<int> EventList::roomFinish;
Action<int> EventList::levelFinish;
Action<int> EventList::pauseGame;
Action<int> EventList::resumeGame;
Action<int> EventList::reloadSuccess;
Action<int> EventList::reloadFail;
Action<int> EventList::reloadPass;
Action<int> EventList::enemyDefeated;

// Button Functions
std::unordered_map<std::string, void(*)(ColliderPtr, Component&)> ButtonFunction::mButtonFuncs;
std::vector<std::string> ButtonFunction::mButtonFuncNames;
// UI Functions
std::unordered_map<std::string, UIFunction::UIPositionFunc> UIFunction::mPositionFuncs;
std::unordered_map<std::string, UIFunction::UIUpdateFunc> UIFunction::mUpdateFuncs;
//******************************************************************************//
// Public functions  															//
//******************************************************************************//

//! Initialize engine systems
/*!
	\param sysInfo information on how to create 
	\return 1 if succeded, 0 if failed
*/

FLSys::FLSys()
{
	PWSTR path;
	if (SHGetKnownFolderPath(FOLDERID_RoamingAppData, KF_FLAG_DEFAULT, NULL, &path) == S_OK)
	{
		std::wstring strpath(path);
			CoTaskMemFree(path);
			_bstr_t b(strpath.c_str());
			const char* c = b;
			documentsPath = c;
			documentsPath += "/DigiPen/";

		if (!std::filesystem::exists(documentsPath))
			std::filesystem::create_directory(documentsPath);
		documentsPath += "Chlorofell/";
		if (!std::filesystem::exists(documentsPath))
			std::filesystem::create_directory(documentsPath);
		std::string iniP = documentsPath + "ini/";
		if (!std::filesystem::exists(iniP))
			std::filesystem::create_directory(iniP);
		std::string temP = documentsPath + "temp/";
		if (std::filesystem::exists(temP))
		{
			std::filesystem::remove_all(temP);
			std::filesystem::create_directory(temP);
		}
	}

	
	threadPool.Start();
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
	glViewport(0, 0, width, height);
}

FILE* fp = NULL;
std::streambuf* oldCout = NULL;

void OpenConsole()
{
	if (fp != NULL) return;
	
	// Allocate the Console
	AllocConsole();
	
	// open cout stream
	freopen_s(&fp, "CONOUT$", "w", stdout);

	// Set the title
	SetConsoleTitle(L"Chlorofell Console");
	
	// Set the size
	HWND console = GetConsoleWindow();
	RECT r;
	GetWindowRect(console, &r); //stores the console's current dimensions
	MoveWindow(console, r.left, r.top, 800, 600, TRUE); // 800 width, 100 height
	
	// Set the color
	HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
	SetConsoleTextAttribute(hConsole, 15);
	
	// Set the font
	CONSOLE_FONT_INFOEX cfi;
	cfi.cbSize = sizeof(cfi);
	cfi.nFont = 0;
	cfi.dwFontSize.X = 0;                   // Width of each character in the font
	cfi.dwFontSize.Y = 16;                  // Height
	cfi.FontFamily = FF_DONTCARE;
	cfi.FontWeight = FW_NORMAL;
	wcscpy_s(cfi.FaceName, L"Consolas"); // Choose your font
	SetCurrentConsoleFontEx(GetStdHandle(STD_OUTPUT_HANDLE), FALSE, &cfi);
	
	// Set the cursor
	CONSOLE_CURSOR_INFO info;
	info.dwSize = 100;
	info.bVisible = FALSE;
	SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info);
	
	// Set the position
	COORD pos = { 0, 0 };
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
	
	// Set the input mode
	HANDLE hStdin = GetStdHandle(STD_INPUT_HANDLE);
	DWORD mode = 0;
	GetConsoleMode(hStdin, &mode);
	mode |= ENABLE_EXTENDED_FLAGS;
	mode |= ENABLE_WINDOW_INPUT;
	mode |= ENABLE_MOUSE_INPUT;
	SetConsoleMode(hStdin, mode);
	
	// Set the output mode
	HANDLE hStdout = GetStdHandle(STD_OUTPUT_HANDLE);
	GetConsoleMode(hStdout, &mode);
	mode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
	SetConsoleMode(hStdout, mode);
	
	// redirect cout to console
	// make sure to save the old cout buffer
	 oldCout = std::cout.rdbuf();
	std::cout.rdbuf(std::cout.rdbuf());

	
	
}

int FLSys::InitWindow(FLSysInitInfo* sysInfo)
{


	// close cout stream
	



	
	int display_w, display_h;
	glfwGetFramebufferSize(FLSys::Window(), &display_w, &display_h);

	Input::Instance(); // Initialize input system
	FLControllerInput::Init(); // Initialize controller input

	Time::Instance();

	glfwInit();
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 4);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	GLFWwindow* window = glfwCreateWindow(sysInfo->mWinWidth, sysInfo->mWinHeight, "CHLOROFELL", nullptr/*glfwGetPrimaryMonitor()*/, nullptr);
	mWindowSize[0] = sysInfo->mWinWidth;
	mWindowSize[1] = sysInfo->mWinHeight;

	if (window == nullptr)
	{
		std::cout << "Failed to create GLFW window" << std::endl;
		glfwTerminate();
	}
	glfwMakeContextCurrent(window);
	sysInfo->mWindow = window;

	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
	{
		std::cout << "Failed to initialize GLAD" << std::endl;
		glfwDestroyWindow(window);
		glfwTerminate();
	}

	glViewport(0, 0, sysInfo->mWinWidth, sysInfo->mWinHeight);

	glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

	//WwiseAudioInit();

	if (gui)
	{
		gui->Init();
	}

	if (FLEngine::editor)
	{
		if (std::filesystem::exists("./Data/Scripts/dll/temp"))
		{
			std::filesystem::remove_all("./Data/Scripts/dll/temp");
		}
	}

	glfwMaximizeWindow(window);


	glfwGetWindowSize(glfwGetCurrentContext(), &mWindowSize[0], &mWindowSize[0]);
	return 1;
}

//! Start the next frame of engine
void FLSys::FrameStart()
{
	// Exit game if window was exited
	if (!glfwWindowShouldClose(glfwGetCurrentContext()))
	{
		if (gui)
		{
			if (!gui->fs && !Time::IsFrozen())
			{
				gui->Update();

				gui->DrawPanel();

				gui->Render();
			}
			else if (Time::IsFrozen())
			{
				gui->Update();

				gui->DrawPanel();

				gui->Render();
			}
			else
			{
				if (gui)
				{
					if (Input::KeyDown(GLFW_KEY_ESCAPE))
					{
						gui->mPannel->sceneView->stop();
					}
				}
			}
		}
		Input::Update(); // Saves button states for last frame
		FLControllerInput::Update(); // Currently just finds a controller if one is not saved
		glfwPollEvents();
	}
	Time::UpdateDeltaTime(); // Update time
}

void CloseConsole()
{

}

//! Update System
void FLSys::Update()
{
	FLSys::FrameStart(); // Start new frame

	if (Input::KeyPressed(GLFW_KEY_MINUS))
	{
		if (!fp)
		{
			OpenConsole();
		}
		else
		{
			// destroy the console from AllocConsole
			//CloseConsole();
			
			

			
		}
	}



	glfwSwapBuffers(glfwGetCurrentContext());
	//WwiseAudioUpdate();


	if (FLEngine::editor == false && !gui)
	{
		if (Input::KeyPressed(GLFW_KEY_GRAVE_ACCENT))
		{
			AttatchGui();
			gui->Init();

			FLEngine::Instance().Get<FLCameraController>()->InitCameras();
			Time::Freeze();

			ShowCursor(true);
			//  RILEY NOTE: Set the editor flag here for it to work as a playtest build. Can remove for old functionality'
			FLEngine::editor = true;

			// message box
			static bool shown = false;
			if (!shown)
			{
				shown = true;
				MessageBoxA(NULL, "If you are running in a directory that requires admin permissions, editor functionality will be reduced.", "WARNING", MB_OK);
			}
		}
	}
	else if (!FLEngine::editor)
	{
		if (Input::KeyPressed(GLFW_KEY_GRAVE_ACCENT))
		{
			gui->Shutdown();
			delete gui;
			gui = nullptr;
			Time::Unfreeze();
		}
	}

	if (Input::KeyPressed(GLFW_KEY_INSERT))
	{
		setFullscreen(!mFullscreen);
	}
	if (Input::KeyPressed(GLFW_KEY_RIGHT_BRACKET))
	{
		setResolution({ 1920, 1080 });
	}
	if (Input::KeyPressed(GLFW_KEY_LEFT_BRACKET))
	{
		setResolution({ 1280, 720 });
	}

	int winWidth = 0;
	int winHeight = 0;
	glfwGetWindowSize(glfwGetCurrentContext(), &winWidth, &winHeight);

	if (winWidth != mWindowSize[0] || winHeight != mWindowSize[1])
	{
		SetCameraZoom({ winWidth, winHeight });
		mWindowSize[0] = winWidth;
		mWindowSize[1] = winHeight;
	}

}

void FLSys::SetCameraZoom(glm::vec2 zoom)
{
	Camera* camera = FLEngine::Instance().Get<FLCameraController>()->GetMainCamera();
	if (camera && Time::DeltaTime())
	{
		camera->SetZoomXY(1920.0f / zoom.x, 1080.0f / zoom.y);
	}
}

//! Shutdown System
void FLSys::Shutdown()
{
	if (gui)
	{
		gui->Shutdown();
	}

	threadPool.Stop();
	glfwTerminate(); // Shutdown opengl
	//WwiseAudioShutdown();

	// Shutdown console
	if (oldCout)
		std::cout.rdbuf(oldCout);
}

//! Get window
/*!
	\return Engine window pointer
*/
GLFWwindow* FLSys::Window()
{
	return glfwGetCurrentContext(); // Return game window
}

bool FLSys::WindowClosed()
{
	return glfwWindowShouldClose(glfwGetCurrentContext());
}

void FLSys::ToggleFullscreen()
{
	setFullscreen(!mFullscreen);
}


void FLSys::setFullscreen(bool fullscreen)
{
	if (fullscreen == mFullscreen)
		return;

	mFullscreen = fullscreen;
	if (fullscreen)
	{
		glfwGetWindowPos(glfwGetCurrentContext(), &mWindowPos[0], &mWindowPos[1]);
		glfwGetWindowSize(glfwGetCurrentContext(), &mWindowSize[0], &mWindowSize[1]);
		const GLFWvidmode* mode = glfwGetVideoMode(glfwGetPrimaryMonitor());
		glfwSetWindowMonitor(glfwGetCurrentContext(), glfwGetPrimaryMonitor(), 0, 0, mode->width, mode->height, 0);
	}
	else
	{
		glfwSetWindowMonitor(glfwGetCurrentContext(), nullptr, mWindowPos[0], mWindowPos[1], mWindowSize[0], mWindowSize[1], 0);
	}
}

void FLSys::setResolution(glm::vec2 dimensions)
{
	mWindowSize[0] = dimensions.x;
	mWindowSize[1] = dimensions.y;
	if (mFullscreen)
	{
		glfwSetWindowMonitor(glfwGetCurrentContext(), glfwGetPrimaryMonitor(), 0, 0, dimensions.x, dimensions.y, 0);
	}
	else
	{
		glfwSetWindowMonitor(glfwGetCurrentContext(), nullptr, mWindowPos[0], mWindowPos[1], dimensions.x, dimensions.y, 0);
	}
	SetCameraZoom({ dimensions.x, dimensions.y });

}
