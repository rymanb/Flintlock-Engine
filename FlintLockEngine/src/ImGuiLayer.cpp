//------------------------------------------------------------------------------
//
// File Name:	ImGuiLayer.cpp
// Author(s):	Ryman Barnett 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "ImGuiLayer.h"
#include "FLSceneManager.h"
#include "FLEngine.h"
#include "Script.h"
#include <filesystem>

#define GLFW_EXPOSE_NATIVE_WIN32
#include <GLFW/glfw3native.h>

// imgui setup adapted from imgui examples and Cherno game engine series https://www.youtube.com/watch?v=st4lgNI6_F4

void ImGuiLayer::Init()
{
    iniPath = GetParent()->Get<FLSys>()->getDocPath() + "ini/imgui.ini";

    if (!std::filesystem::exists(iniPath))
    {
        std::filesystem::copy("./Templates/imgui.ini", iniPath);
    }
    else
    {
		// get date modified
		std::filesystem::file_time_type time = std::filesystem::last_write_time(iniPath);
		
		// if its older than febuary  20 2023, copy the new one over
        if (time.time_since_epoch().count() < 1645308800000000000)
        {
			std::filesystem::copy("./Templates/imgui.ini", iniPath, std::filesystem::copy_options::overwrite_existing);
        }
            
    }


    glGenFramebuffers(1, &fb);
    glBindFramebuffer(GL_FRAMEBUFFER, fb);
    tex.SetDimensions({ 1920, 1080 });
    glBindTexture(GL_TEXTURE_2D, tex.getID());
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, tex.getID(), 0);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glBindTexture(GL_TEXTURE_2D, 0);

    mPannel = new ImGuiPannel(tex.getID());
    mPannel->Init(GetParent());
    // Setup Dear ImGui context
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.IniFilename = iniPath.c_str();
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;

    io.Fonts->AddFontFromFileTTF("Fonts/AlegreyaSans-Black.ttf", 20.0f);
    io.FontDefault = io.Fonts->AddFontFromFileTTF("Fonts/AlegreyaSans-Bold.ttf", 18.0f);

    // Setup Platform/Renderer bindings
    ImGui_ImplGlfw_InitForOpenGL(glfwGetCurrentContext(), true);
    ImGui_ImplOpenGL3_Init("#version 330");
    // Setup Dear ImGui style
    ImGui::StyleColorsDark();
    setColors(currStyle, 1);
    ImGuiStyle& style = ImGui::GetStyle();
    style.FrameRounding = 1.0f;


}

void ImGuiLayer::Render()
{


    ImGuiIO& io = ImGui::GetIO();
    ImGui::End();
    // Render ImGui last...
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    if (io.ConfigFlags & ImGuiConfigFlags_ViewportsEnable)
    {
        GLFWwindow* backup_current_context = glfwGetCurrentContext();
        ImGui::UpdatePlatformWindows();
        ImGui::RenderPlatformWindowsDefault();
        glfwMakeContextCurrent(backup_current_context);
    }
}

void ImGuiLayer::Shutdown()
{

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

	delete mPannel;
    
}

void ImGuiLayer::Update()
{
    ScreenshotGame();

    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
    ImGuizmo::BeginFrame();

    bool p_open = true;
    static bool opt_fullscreen = true;
    static bool opt_padding = false;
    static ImGuiDockNodeFlags dockspace_flags = ImGuiDockNodeFlags_None;

    // We are using the ImGuiWindowFlags_NoDocking flag to make the parent window not dockable into,
    // because it would be confusing to have two docking targets within each others.
    ImGuiWindowFlags window_flags = ImGuiWindowFlags_MenuBar | ImGuiWindowFlags_NoDocking;
    if (opt_fullscreen)
    {
        const ImGuiViewport* viewport = ImGui::GetMainViewport();
        ImGui::SetNextWindowPos(viewport->WorkPos);
        ImGui::SetNextWindowSize(viewport->WorkSize);
        ImGui::SetNextWindowViewport(viewport->ID);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
        window_flags |= ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove;
        window_flags |= ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoNavFocus;
    }
    else
    {
        dockspace_flags &= ~ImGuiDockNodeFlags_PassthruCentralNode;
    }


    // When using ImGuiDockNodeFlags_PassthruCentralNode, DockSpace() will render our background
    // and handle the pass-thru hole, so we ask Begin() to not render a background.
    if (dockspace_flags & ImGuiDockNodeFlags_PassthruCentralNode)
        window_flags |= ImGuiWindowFlags_NoBackground;

    // Important: note that we proceed even if Begin() returns false (aka window is collapsed).
    // This is because we want to keep our DockSpace() active. If a DockSpace() is inactive,
    // all active windows docked into it will lose their parent and become undocked.
    // We cannot preserve the docking relationship between an active window and an inactive docking, otherwise
    // any change of dockspace/settings would lead to windows being stuck in limbo and never being visible.
    if (!opt_padding)
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));
    
	ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(0.0f, 7.0f));
    ImGui::PushStyleColor(ImGuiCol_MenuBarBg, ImVec4(0.05f, 0.05f, 0.05f, 1));
    
    ImGui::Begin("DockSpace Demo", &p_open, window_flags);
	ImGui::PopStyleColor();
	ImGui::PopStyleVar();
    
    if (!opt_padding)
        ImGui::PopStyleVar();

    if (opt_fullscreen)
        ImGui::PopStyleVar(2);

    // Submit the DockSpace
    ImGuiIO& io = ImGui::GetIO();
    ImGuiStyle& style = ImGui::GetStyle();
    style.WindowMinSize.x = 370.0f;
    if (io.ConfigFlags & ImGuiConfigFlags_DockingEnable)
    {
        ImGuiID dockspace_id = ImGui::GetID("MyDockSpace");
        ImGui::DockSpace(dockspace_id, ImVec2(0.0f, 0.0f), dockspace_flags);
    }
    style.WindowMinSize.x = 32.0f;

    ShortCuts();

    
    ImGui::BeginMainMenuBar();

    if (ImGui::BeginMenu("File"))
    {
        // Disabling fullscreen would allow the window to be moved to the front of other windows, 
        // which we can't undo at the moment without finer window depth/z control.
        //ImGui::MenuItem("Fullscreen", NULL, &opt_fullscreen_persistant);1
        if (ImGui::MenuItem("New", "CTRL+N"))
            NewScene();

        if (ImGui::MenuItem("Open...", "Ctrl+O"))
            OpenScene();

        if (ImGui::MenuItem("Save", "Ctrl+S"))
            SaveScene(mPannel->currentLayer);

        //if (ImGui::MenuItem("Save As...", "Ctrl+Shift+S"))
            //SaveSceneAs();

        if (ImGui::MenuItem("Exit")) glfwSetWindowShouldClose(glfwGetCurrentContext(), true);
        ImGui::EndMenu();
    }



    if (ImGui::BeginMenu("Options"))
    {
        ImGui::MenuItem("Preferences", NULL, &mPannel->optionsOpen);
        // Disabling fullscreen would allow the window to be moved to the front of other windows,
        // which we can't undo at the moment without finer window depth/z control.
        ImGui::Separator();
        ImGui::MenuItem("Fullscreen", NULL, &opt_fullscreen);
        ImGui::MenuItem("Padding", NULL, &opt_padding);
        ImGui::Separator();

        if (ImGui::MenuItem("Flag: NoSplit", "", (dockspace_flags & ImGuiDockNodeFlags_NoSplit) != 0)) { dockspace_flags ^= ImGuiDockNodeFlags_NoSplit; }
        if (ImGui::MenuItem("Flag: NoResize", "", (dockspace_flags & ImGuiDockNodeFlags_NoResize) != 0)) { dockspace_flags ^= ImGuiDockNodeFlags_NoResize; }
        if (ImGui::MenuItem("Flag: NoDockingInCentralNode", "", (dockspace_flags & ImGuiDockNodeFlags_NoDockingInCentralNode) != 0)) { dockspace_flags ^= ImGuiDockNodeFlags_NoDockingInCentralNode; }
        if (ImGui::MenuItem("Flag: AutoHideTabBar", "", (dockspace_flags & ImGuiDockNodeFlags_AutoHideTabBar) != 0)) { dockspace_flags ^= ImGuiDockNodeFlags_AutoHideTabBar; }
        if (ImGui::MenuItem("Flag: PassthruCentralNode", "", (dockspace_flags & ImGuiDockNodeFlags_PassthruCentralNode) != 0, opt_fullscreen)) { dockspace_flags ^= ImGuiDockNodeFlags_PassthruCentralNode; }
        ImGui::Separator();

        if (ImGui::MenuItem("Close", NULL, false, &p_open != NULL))
            p_open = false;
        ImGui::EndMenu();
    }


    if (ImGui::BeginMenu("Compile"))
    {
        // Disabling fullscreen would allow the window to be moved to the front of other windows, 
        // which we can't undo at the moment without finer window depth/z control.
        //ImGui::MenuItem("Fullscreen", NULL, &opt_fullscreen_persistant);1
        if (ImGui::MenuItem("Recompile All"))
        {
            mPannel->consoleOut = "";
            Recompile();
        }

        ImGui::EndMenu();
    }


    
    ImGui::EndMainMenuBar();
    
}

void ImGuiLayer::Recompile()
{
    auto& scenes = GetParent()->Get<FLSceneManager>()->layerList;

    for (auto& scene : scenes)
    {
        ECS* ecs = scene->GetECS();
        for (auto ent : ecs->EManager().ID())
        {
            if (ecs->HasComponent<Script>(ent.first))
            {
                Script& script = ecs->GetComponentFrommanager<Script>(ent.first);
                std::string name = script.fileName();
                script.Detatch();
                script.compile(name);
                script.compiling = true;
                script.fail = false;
            }
        }
    }
}


void ImGuiLayer::NewScene()
{
    Scene* scene = new Scene();
    scene->AddName("New Scene");
    GetParent()->Get<FLSceneManager>()->AddScene(scene);
}

void ImGuiLayer::SaveScene(std::string currentLayer)
{
    if (currentLayer != "")
    {
        GetParent()->Get<FLSceneManager>()->GetScene(currentLayer)->SceneSerialize();
        GetParent()->Get<FLSceneManager>()->SerializePaths();
    }
}

void ImGuiLayer::ShortCuts()
{
    if (Input::KeyDown(GLFW_KEY_LEFT_CONTROL))
    {
        if(Input::KeyPressed(GLFW_KEY_N, GLFW_KEY_LEFT_CONTROL))
            NewScene();
        if (Input::KeyPressed(GLFW_KEY_S, GLFW_KEY_LEFT_CONTROL))
            SaveScene(mPannel->currentLayer);
        if (Input::KeyPressed(GLFW_KEY_O, GLFW_KEY_LEFT_CONTROL))
            OpenScene();
    }

}

// function addapted from The Cherno Game Engine series 
std::string OpenFile(const char* filter)
{
    OPENFILENAMEA ofn;
    CHAR szFile[260] = { 0 };
    CHAR currentDir[256] = { 0 };
    ZeroMemory(&ofn, sizeof(OPENFILENAME));
    ofn.lStructSize = sizeof(OPENFILENAME);
    ofn.hwndOwner = glfwGetWin32Window(glfwGetCurrentContext());
    ofn.lpstrFile = szFile;
    ofn.nMaxFile = sizeof(szFile);
    if (GetCurrentDirectoryA(256, currentDir))
        ofn.lpstrInitialDir = currentDir;
    ofn.lpstrFilter = filter;
    ofn.nFilterIndex = 1;
    ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST | OFN_NOCHANGEDIR;

    if (GetOpenFileNameA(&ofn) == TRUE)
        return ofn.lpstrFile;

    return std::string();

}

void ImGuiLayer::OpenScene()
{
    std::string filepath = OpenFile("FlintLock Scene (*.fls)\0*.fls\0");
    if (!filepath.empty())
    {
        std::filesystem::path path(filepath);
        std::string name = path.filename().replace_extension().string();
        Scene* scene = new Scene();
        scene->SceneDeserialize(name);
        GetParent()->Get<FLSceneManager>()->AddScene(scene);
    }
}

void ImGuiLayer::ScreenshotGame()
{
    glm::ivec2 windowSize;
    glfwGetWindowSize(glfwGetCurrentContext(), &windowSize.x, &windowSize.y);
    glBindFramebuffer(GL_FRAMEBUFFER, fb);
    glViewport(0, 0, windowSize.x, windowSize.y);
    glBindFramebuffer(GL_READ_FRAMEBUFFER, 0);
    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, fb);
    tex.SetDimensions(windowSize);
    glBlitFramebuffer(0, 0, windowSize.x, windowSize.y, 0, 0, windowSize.x, windowSize.y, GL_COLOR_BUFFER_BIT, GL_NEAREST);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void ImGuiLayer::setColors(Style styleO, float alpha_)
{
    ImGuiStyle& style = ImGui::GetStyle();

    // light style adapted from Pacôme Danhiez (user itamago) https://github.com/ocornut/imgui/pull/511#issuecomment-175719267
    style.Alpha = 1.0f;
    style.FrameRounding = 3.0f;
    style.Colors[ImGuiCol_Text] = ImVec4(0.00f, 0.00f, 0.00f, 1.00f);
    style.Colors[ImGuiCol_TextDisabled] = ImVec4(0.60f, 0.60f, 0.60f, 1.00f);
    style.Colors[ImGuiCol_WindowBg] = ImVec4(0.89f, 0.89f, 0.89f, 0.96f);

    style.Colors[ImGuiCol_PopupBg] = ImVec4(1.00f, 1.00f, 1.00f, 0.94f);
    style.Colors[ImGuiCol_Border] = ImVec4(0.00f, 0.00f, 0.00f, 0.39f);
    style.Colors[ImGuiCol_BorderShadow] = ImVec4(1.00f, 1.00f, 1.00f, 0.10f);
    style.Colors[ImGuiCol_FrameBg] = ImVec4(0.80f, 0.80f, 0.80f, 0.94f);
    style.Colors[ImGuiCol_FrameBgHovered] = ImVec4(0.76f, 0.79f, 0.78f, 0.40f);
    style.Colors[ImGuiCol_FrameBgActive] = ImVec4(0.26f, 0.59f, 0.98f, 0.67f);
    style.Colors[ImGuiCol_TitleBg] = ImVec4(0.83f, 0.83f, 0.83f, 1.00f);
    style.Colors[ImGuiCol_TitleBgCollapsed] = ImVec4(1.00f, 1.00f, 1.00f, 0.51f);
    style.Colors[ImGuiCol_TitleBgActive] = ImVec4(0.84f, 0.84f, 0.84f, 1.00f);
    style.Colors[ImGuiCol_MenuBarBg] = ImVec4(0.73f, 0.73f, 0.73f, 1.00f);
    style.Colors[ImGuiCol_ScrollbarBg] = ImVec4(0.98f, 0.98f, 0.98f, 0.53f);
    style.Colors[ImGuiCol_ScrollbarGrab] = ImVec4(0.69f, 0.69f, 0.69f, 1.00f);
    style.Colors[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.59f, 0.59f, 0.59f, 1.00f);
    style.Colors[ImGuiCol_ScrollbarGrabActive] = ImVec4(0.49f, 0.49f, 0.49f, 1.00f);

    style.Colors[ImGuiCol_Tab] = ImVec4{ 0.75f, 0.7505f, 0.751f, 1.0f };
    style.Colors[ImGuiCol_TabHovered] = ImVec4{ 0.87f, 0.8705f, 0.871f, 1.0f };
    style.Colors[ImGuiCol_TabActive] = ImVec4{ 0.88f, 0.8805f, 0.881f, 1.0f };
    style.Colors[ImGuiCol_TabUnfocused] = ImVec4{ 0.75f, 0.7505f, 0.751f, 1.0f };
    style.Colors[ImGuiCol_TabUnfocusedActive] = ImVec4{ 0.75f, 0.755f, 0.76f, 1.0f };

    style.Colors[ImGuiCol_CheckMark] = ImVec4(0.26f, 0.59f, 0.98f, 1.00f);
    style.Colors[ImGuiCol_SliderGrab] = ImVec4(0.24f, 0.52f, 0.88f, 1.00f);
    style.Colors[ImGuiCol_SliderGrabActive] = ImVec4(0.26f, 0.59f, 0.98f, 1.00f);

    style.Colors[ImGuiCol_Button] = ImVec4(0.46f, 0.49f, 0.48f, 0.40f);
    style.Colors[ImGuiCol_ButtonHovered] = ImVec4(0.26f, 0.59f, 0.98f, 1.00f);
    style.Colors[ImGuiCol_ButtonActive] = ImVec4(0.06f, 0.53f, 0.98f, 1.00f);

    style.Colors[ImGuiCol_Header] = ImVec4(0.43f, 0.43f, 0.43f, 0.31f);
    style.Colors[ImGuiCol_HeaderHovered] = ImVec4(0.66f, 0.66f, 0.66f, 0.80f);
    style.Colors[ImGuiCol_HeaderActive] = ImVec4(0.43f, 0.43f, 0.43f, 1.00f);

    style.Colors[ImGuiCol_ResizeGrip] = ImVec4(1.00f, 1.00f, 1.00f, 0.50f);
    style.Colors[ImGuiCol_ResizeGripHovered] = ImVec4(0.26f, 0.59f, 0.98f, 0.67f);
    style.Colors[ImGuiCol_ResizeGripActive] = ImVec4(0.26f, 0.59f, 0.98f, 0.95f);

    style.Colors[ImGuiCol_PlotLines] = ImVec4(0.39f, 0.39f, 0.39f, 1.00f);
    style.Colors[ImGuiCol_PlotLinesHovered] = ImVec4(1.00f, 0.43f, 0.35f, 1.00f);
    style.Colors[ImGuiCol_PlotHistogram] = ImVec4(0.90f, 0.70f, 0.00f, 1.00f);
    style.Colors[ImGuiCol_PlotHistogramHovered] = ImVec4(1.00f, 0.60f, 0.00f, 1.00f);
    style.Colors[ImGuiCol_TextSelectedBg] = ImVec4(0.6f, 0.59f, 0.98f, 0.35f);


    if (styleO == Style::Dark)
    {
        for (int i = 0; i <= ImGuiCol_COUNT; i++)
        {
            ImVec4& col = style.Colors[i];
            float H, S, V;
            ImGui::ColorConvertRGBtoHSV(col.x, col.y, col.z, H, S, V);

            if (S < 0.1f)
            {
                V = 1.0f - V;
            }
            ImGui::ColorConvertHSVtoRGB(H, S, V, col.x, col.y, col.z);
            if (col.w < 1.00f)
            {
                col.w *= alpha_;
            }
        }
    }
    else
    {
        for (int i = 0; i <= ImGuiCol_COUNT; i++)
        {
            ImVec4& col = style.Colors[i];
            if (col.w < 1.00f)
            {
                col.x *= alpha_;
                col.y *= alpha_;
                col.z *= alpha_;
                col.w *= alpha_;
            }
        }
    }

}