//------------------------------------------------------------------------------
//
// Filename: System.c
// Authors : Cyrus Bozorgzad
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "AEEngine.h"
#include "System.h"
#include "GameStateManager.h"
#include "Vector2D.h"
#include "Transform.h"

//------------------------------------------------------------------------------
// Libraries
//------------------------------------------------------------------------------

#ifdef _DEBUG
#pragma comment (lib, "Alpha_Engine_D.lib")
#else
#pragma comment (lib, "Alpha_Engine.lib")
#endif

//------------------------------------------------------------------------------
// Private Consts:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Private Structures:
//------------------------------------------------------------------------------

typedef struct SystemInfo
{
	HINSTANCE mAppInstance;
	bool mCreateWindow;

} SystemInfo;

//------------------------------------------------------------------------------
// Public Variables:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Private Variables:
//------------------------------------------------------------------------------

static SystemInfo systemInfo;
int winWidthInit = 1200;
int winHeightInit = 675;

int winHeight;
int winWidth;

float scale;
float changeScale;

bool fullScreen;

static WINDOWPLACEMENT g_wpPrev;

TransformPtr windowScalingTransform;
Vector2D windowScale = { 1.35f,1.35f };
//------------------------------------------------------------------------------
// Private Function Declarations:
//------------------------------------------------------------------------------
static void updateBlanking();

//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------

// Store the Windows settings passed in WinMain.
void SystemStoreWindowSettings(HINSTANCE instanceH, int show)
{
	systemInfo.mAppInstance = instanceH;
	systemInfo.mCreateWindow = show;
}

// Initialize the System (Windows, Event Handlers).
void SystemInit()
{
	// Initialize the system 
	AESysInitInfo sysInitInfo;
	sysInitInfo.mAppInstance = systemInfo.mAppInstance;
	sysInitInfo.mShow = systemInfo.mCreateWindow;
	sysInitInfo.mWinWidth = 1200;
	sysInitInfo.mWinHeight = 675;
	sysInitInfo.mCreateConsole = 1;
	sysInitInfo.mMaxFrameRate = 144;
	sysInitInfo.mpWinCallBack = NULL;//MyWinCallBack;
	sysInitInfo.mClassStyle = CS_HREDRAW | CS_VREDRAW;
	sysInitInfo.mWindowStyle = WS_SYSMENU /*WS_SYSMENU*/;//WS_POPUP | WS_VISIBLE | WS_SYSMENU | WS_CLIPCHILDREN | WS_CLIPSIBLINGS;;		
	sysInitInfo.mCreateWindow = 1;
	sysInitInfo.mWindowHandle = NULL;

	AESysInit(&sysInitInfo);
	HWND hwnd = AESysGetWindowHandle();
	SetWindowPos(hwnd, NULL, -0, 0, -0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOOWNERZORDER);
	// Change the window title.
	AESysSetWindowTitle("Elemental Surge");
	changeScale = 1;
	windowScalingTransform = TransformCreate();

	//SystemToggleFullscreen();

	// reset the system modules
	AESysReset();
}

// Update the System (Windows, Event Handlers).
// Params:
//	 dt = Change in time (in seconds) since the last game loop.
void SystemUpdate(float dt)
{
	/* Tell the compiler that the 'dt' variable is unused. */
	UNREFERENCED_PARAMETER(dt);

	// Informing the system about the loop's start
	AESysFrameStart();
	
	// Update the Windows message queue.
	AESysUpdate();

	// Handling Input
	AEInputUpdate();

	if (AEInputCheckTriggered('O'))
	{
		changeScale += .1f;
	}
	if (AEInputCheckTriggered('P'))
	{
		changeScale -= .1f;
	}

	windowScale.x = (scale + (.3f * scale)) * changeScale;
	windowScale.y = (scale + (.3f * scale)) * changeScale;
	updateBlanking();

	// check if forcing the application to quit
	//AEInputCheckTriggered(VK_ESCAPE)
	if (!AESysDoesWindowExist())
	{
		GameStateManagerSetNextState(GsQuit);
	}
}

// Complete the draw process for the current game loop.
void SystemDraw()
{
	// Informing the system about the loop's end
	AESysFrameEnd();
}

// Shutdown the System (Windows, Event Handlers).
void SystemShutdown()
{
	TransformFree(&windowScalingTransform);
	// Shutdown the Alpha Engine.
	AESysExit();
}

Vector2D getWindowDimensions(void)
{
	Vector2D dimensions; Vector2DSet(&dimensions, (float)winWidth, (float)winHeight);
	return dimensions;
}

void setWindowDimensions(int x, int y)
{
	winHeightInit = y;
	winWidthInit = x;
}

float getWindowScale(void)
{
	return scale;
}

TransformPtr SystemGetWindowScalingTransform()
{
	if (windowScalingTransform)
	{
		return windowScalingTransform;
	}
	return NULL;
}

Vector2D SystemGetWindowScale()
{
	return windowScale;
}

void SystemSetWindowScale(float x, float y)
{
	windowScale.x = x;
	windowScale.y = y;
}



//------------------------------------------------------------------------------
// Private Functions:
//------------------------------------------------------------------------------


static void updateBlanking() {
	HWND hwnd = AESysGetWindowHandle();
	RECT winRect;
	if (GetClientRect(hwnd, &winRect)) {
		winWidth = winRect.right - winRect.left;
		winHeight = winRect.bottom - winRect.top;
		int gameWidth = 1600;
		int gameHeight = 900;
		int viewportWidth, viewportHeight;

		if (winWidth * 1.0f / gameWidth > winHeight * 1.0f / gameHeight) {
			scale = winHeight * 1.0f / gameHeight;
			viewportHeight = winHeight;
			viewportWidth = viewportHeight * gameWidth / gameHeight;
		}
		else {
			scale = winWidth * 1.0f / gameWidth;
			viewportWidth = winWidth;
			viewportHeight = viewportWidth * gameHeight / gameWidth;
		}

		// how you let your game know the scale is up to you
		// SettingsSetFloat("win_scaleX", scale);
		// SettingsSetFloat("win_scaleY", scale);

		int x = (winWidth - viewportWidth) / 2;
		int y = (winHeight - viewportHeight) / 2;

		AEGfxSetViewportPositionAndDimensions(x, y, viewportWidth, viewportHeight);
	}
}

void SystemToggleFullscreen() {
	HWND hwnd = AESysGetWindowHandle();
	DWORD dwStyle = GetWindowLong(hwnd, GWL_STYLE);
	if (SystemIsFullscreen()) {
		// optional: store it using your own implementation
		// SettingsSetBool("fullscreen", true);
		SetWindowLong(hwnd, GWL_STYLE, dwStyle | WS_OVERLAPPEDWINDOW);
		SetWindowPlacement(hwnd, &g_wpPrev);
		SetWindowPos(hwnd, NULL, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOOWNERZORDER | SWP_FRAMECHANGED);
		// recommended: rescale contents
		RECT winRect;
		if (GetWindowRect(hwnd, &winRect)) {
			int cx = winRect.right - winRect.left;
			int cy = winRect.bottom - winRect.top;
			float scX = (float)cx / winWidth;
			float scY = (float)cy / winHeight;
			// the actual scale will be the smaller one if you have gutters
			scX = scY = min(scX, scY);
			// SettingsSetFloat("win_scaleX", scX);
			// SettingsSetFloat("win_scaleY", scY);
		}
	}
	else {
		// optional: store it using your own implementation
		// SettingsSetBool("fullscreen", false);
		MONITORINFO mi = { 0 };
		mi.cbSize = sizeof(MONITORINFO);
		BOOL windowplacement = GetWindowPlacement(hwnd, &g_wpPrev);
		BOOL monitorinfo = GetMonitorInfo(MonitorFromWindow(hwnd, MONITOR_DEFAULTTOPRIMARY), &mi);
		(windowplacement);
		(monitorinfo);
		if (GetWindowPlacement(hwnd, &g_wpPrev) && GetMonitorInfo(MonitorFromWindow(hwnd, MONITOR_DEFAULTTOPRIMARY), &mi)) {
			SetWindowLong(hwnd, GWL_STYLE, dwStyle & ~WS_OVERLAPPEDWINDOW);
			int cx = mi.rcMonitor.right - mi.rcMonitor.left;
			int cy = mi.rcMonitor.bottom - mi.rcMonitor.top;
			SetWindowPos(hwnd, HWND_TOP, mi.rcMonitor.left, mi.rcMonitor.top, cx, cy, SWP_NOOWNERZORDER | SWP_FRAMECHANGED);
			// recommended: rescale contents
			float scX = (float)cx / winWidth;
			float scY = (float)cy / winHeight;
			// the actual scale will be the smaller one if you have gutters
			scX = scY = min(scX, scY);
			// SettingsSetFloat("win_scaleX", scX);
			// SettingsSetFloat("win_scaleY", scY);
		}
	}
}

bool SystemIsFullscreen() {
	HWND hwnd = AESysGetWindowHandle();
	DWORD dwStyle = GetWindowLong(hwnd, GWL_STYLE);
	return !(dwStyle & WS_OVERLAPPEDWINDOW);
}