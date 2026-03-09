//------------------------------------------------------------------------------
//
// File Name:	Editor.cpp
// Author(s):	Ryman Barnett 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#include <ImGui/imgui.h>
#include <ImGui/imgui_impl_glfw.h>
#include <string>
#include <iostream>
#include <filesystem>
#include <chrono>
#include "ImGuiLayer.h"
#include "FlintLock.h"

// GLFW
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <filesystem>
// Dear ImGui
#include <ImGui/imgui.h>
#include <ImGui/imgui_stdlib.h>
#include <ImGui/imgui_impl_glfw.h>
#include <ImGui/imgui_impl_opengl3.h>
#include <DbgHelp.h>

// Testing windows cursor hide
#include "Windows.h"
#include "MemoryInterface.h"

extern "C" {
    _declspec(dllexport) DWORD NvOptimusEnablement = 0x00000001;
    _declspec(dllexport) int AmdPowerXpressRequestHighPerformance = 1;
}

//void* operator new(size_t size)
//{
//
//    return MemoryDebugger::Alloc(size, MemoryDebugger::CreateHeader(), _ReturnAddress());
//}
//void* operator new(size_t size, const std::nothrow_t&) noexcept
//{
//    return MemoryDebugger::Alloc(size, MemoryDebugger::CreateHeader(), _ReturnAddress(), false);
//}
//void* operator new[](size_t size)
//{
//    return MemoryDebugger::Alloc(size, MemoryDebugger::CreateHeader(true), _ReturnAddress());
//}
//void* operator new[](size_t size, const std::nothrow_t&) noexcept
//{
//    return MemoryDebugger::Alloc(size, MemoryDebugger::CreateHeader(true), _ReturnAddress(), false);
//}
//
//
//void operator delete(void* address) noexcept
//{
//    MemoryDebugger::Dealloc(address, _ReturnAddress(), false, false);
//}
//void operator delete(void* address, size_t size) noexcept
//{
//    size = size;
//    MemoryDebugger::Dealloc(address, _ReturnAddress(), false, false);
//}
//void operator delete(void* address, const std::nothrow_t&) noexcept
//{
//    MemoryDebugger::Dealloc(address, _ReturnAddress(), true, false);
//}
//void operator delete[](void* address) noexcept
//{
//    MemoryDebugger::Dealloc(address, _ReturnAddress(), false, true);
//}
//void operator delete[](void* address, size_t size) noexcept
//{
//    size = size;
//    MemoryDebugger::Dealloc(address, _ReturnAddress(), false, true);
//}
//void operator delete[](void* address, const std::nothrow_t&) noexcept
//{
//    MemoryDebugger::Dealloc(address, _ReturnAddress(), true, true);
//}



void loop()
{
    //MiniDump::Init();
    int frames = 0;
    float fpsTimer = 0;

    // Initialize the system
    FLSysInitInfo sysInitInfo;
    sysInitInfo.mWinWidth = 1720;
    sysInitInfo.mWinHeight = 880;
    sysInitInfo.mCreateConsole = 0;
    sysInitInfo.mMaxFrameRate = 60;

    IEngine& engine = FLEngine::Instance();
    FLEngine::editor = true; // RILEY NOTE: Make false for playtesting so the game closes properly with close button
    engine.Add<FLSys>();
    engine.Add<FLOptions>(); // Must be initted before FLSound
    engine.Add<FLGfx>();
    engine.Add<FLShaderManager>();
    engine.Add<FLSound>();
    engine.Add<FLComponentFactory>();
    engine.Add<FLBranchFactory>();
    engine.Add<FLParticleComponentFactory>();
    engine.Add<FLSceneManager>();
    //engine.Add<FLRoomManager>();
    engine.Add<FLEntityFactory>();
    //engine.Add<FLEnemyManager>();
    engine.Add<FLMeshManager>();
    engine.Add<FLSpriteSourceManager>();
    engine.Add<FLTilesetManager>();
    //engine.Add<FLNavigationMesh>();
    engine.Add<FLRenderer>();
    engine.Add<FLCameraController>();
    engine.Add<FLMenuManager>();
#ifdef _DEBUG
    engine.Add<FLPlayerAnalytics>();
#endif
    //engine.Add<FLTutorialManager>();


    //engine.Add<FLParticleSystem>();



    ////RILEY NOTE: Comment out attachgui for playtesting
    if (FLEngine::editor)
    {
        engine.Get<FLSys>()->AttatchGui();
    }
    else
    {
        //ShowCursor(false);
    }
    // Uncomment this for playtesting
    //ShowCursor(false); 

    engine.Get<FLSys>()->InitWindow(&sysInitInfo);

    engine.Init();


    while (!engine.Get<FLSys>()->WindowClosed())
    {
        frames++;
        fpsTimer += Time::EditorDt();
        if (fpsTimer >= 1.0f)
        {
            std::string title = "CHLOROFELL - FPS: " + std::to_string(frames);
            glfwSetWindowTitle(glfwGetCurrentContext(), title.c_str());
            fpsTimer = 0;
            frames = 0;
        }
        engine.Update(0);
        assert(_CrtCheckMemory());
    }

    engine.Shutdown();

    //MemoryManager::PrintLeaks();
    //MemoryManager::Shutdown();
}

// winmain

int WinMain(HINSTANCE hInst, HINSTANCE hInstPrev, PSTR cmdline, int cmdshow)
{    
    // Send all reports to STDOUT
    //_CrtSetReportMode(_CRT_WARN, _CRTDBG_MODE_FILE);
    //_CrtSetReportFile(_CRT_WARN, _CRTDBG_FILE_STDOUT);
    //_CrtSetReportMode(_CRT_ERROR, _CRTDBG_MODE_FILE);
    //_CrtSetReportFile(_CRT_ERROR, _CRTDBG_FILE_STDOUT);
    //_CrtSetReportMode(_CRT_ASSERT, _CRTDBG_MODE_FILE);
    //_CrtSetReportFile(_CRT_ASSERT, _CRTDBG_FILE_STDOUT);
    
    //__try
    //{
        //*(int*)0 = 0; // Ryman, you left this uncommented in the game when you pushed Ryman. The game crashed as soon as I pulled, Ryman. Think, Ryman, think!
        loop();
        
 //   }
	//__except (MiniDump::WriteDump(GetExceptionInformation()))
	//{

 //      
	//}

 //   bool leak =_CrtDumpMemoryLeaks();
	//if (leak)
	//{
	//	std::cout << "Memory leak detected" << std::endl;
	//}
	//else
	//{
	//	std::cout << "No memory leaks detected" << std::endl;
	//}
 
}
