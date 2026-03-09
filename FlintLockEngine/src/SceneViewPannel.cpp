//------------------------------------------------------------------------------
//
// File Name:	SceneViewPannel.cpp
// Author(s):	Ryman Barnett 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "SceneViewPannel.h"
#include "ImGuiPannel.h"
#include "FLEngine.h"
#include "FLSceneManager.h"
#include "Transform.h"
#include "Physics.h"
#include "Sprite.h"
#include "Script.h"
#include "SpriteSource.h"
#include "Component.h"
#include "ContentBrowser.h"
#include "FLEntityFactory.h"
#include <filesystem>
#include "ECSArchetype.h"
#include "Owner.h"
#include "Children.h"
#include "Animation.h"
#include "Animator.h"
#include "Tilemap.h"
#include "ShieldPool.h"
#include "FLRenderer.h"
#include "HealthPool.h"
#include "AmmoPool.h"
#include "FLOptions.h"
#include "Tag.h"
#include "FLNavigationMesh.h"
#include "FLMenuManager.h"
#include "rapidjson/prettywriter.h"
#include "CameraHandler.h"

#include "Behaviour.h"


#include "BehaviourBackgroundAudio.h"

#include "BehaviourCamera.h"

#include "BehaviourSpeaker.h"

#include "StubBehaviour.h"

#include "ColliderHurt.h"
#include "ColliderEnvironment.h"
#include "BehaviourTree.h"
#include "GuiNodes.h"
#include "FLComponentFactory.h"
#include "ComponentViews.h"
#include "ActionRecord.h"
#include "ObjectComponentPannel.h"

// Testing hiding cursor
#include "Windows.h"

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/glm/gtx/matrix_decompose.hpp>


bool SceneViewPannel::flyMode = false;

static bool click; // for draging objects
static bool rightClick; // for draging objects
glm::vec2 clickPos = { 0, 0 }; // ancor point for draging objects

glm::vec2 zoomBase = glm::vec2(0.8f, 0.8f);
double zoom = 0;
bool hovered = false;

static ImVec2 toolbarSize = ImVec2(0, 0);

bool DecomposeTransform(const glm::mat4& transform, glm::vec3& translation, glm::vec3& rotation, glm::vec3& scale);

void scroll_callback(GLFWwindow* window, double xoffset, double yoffset)
{
	if (hovered)
	{
		float floor = -0.7f;
		float roof = 3.0f;
		if (zoom >= floor && zoom <= roof)
			zoom -= yoffset / 7.0f;
		if (zoom <= floor)
			zoom = floor;
		if (zoom >= roof)
			zoom = roof;
	}
}

SceneViewPannel::SceneViewPannel(ImGuiPannel* parent)
{
	pannel = parent;
	playButton = new Texture("./Data/Textures/play.png");
	stopButton = new Texture("./Data/Textures/Stop.png");
	fullScreenButton = new Texture("./Data/Textures/FullScreen.png");
	historyButton = new Texture("./Data/Textures/History.png");
	dragButton = new Texture("./Data/Textures/Drag.png");
	transformButton = new Texture("./Data/Textures/Transform.png");
	resizeButton = new Texture("./Data/Textures/Resize.png");
	rotateButton = new Texture("./Data/Textures/Rotate.png");
	workButton = new Texture("./Data/Textures/Work.png");
	flyButton = new Texture("./Data/Textures/Fly.png");

	glfwSetScrollCallback(glfwGetCurrentContext(), scroll_callback);
}

SceneViewPannel::~SceneViewPannel()
{
	delete playButton;
	delete stopButton;
	delete fullScreenButton;
	delete historyButton;
	delete dragButton;
	delete transformButton;
	delete resizeButton;
	delete rotateButton;
	delete workButton;
	delete flyButton;
}

void SceneViewPannel::stop()
{
	FLSceneManager* manager = pannel->mParent->Get<FLSceneManager>();

	// stop game
	Time::Freeze();
	Time::ResetDeltaTime();
	// Shows cursor
	ShowCursor(true);

	std::vector <std::string> scNames;
	std::vector <bool> scActive;
	// detatch all scripts

	//for (int i = manager->layerList.size()-1; i >= 0; --i)
	//{
	//	manager->layerList[i]->mInternalECS->Shutdown();
	//	for (auto& ent : manager->layerList[i]->mInternalECS->mEntityManager.mInternalEntities)
	//	{
	//		if (manager->layerList[i]->mInternalECS->HasComponent<Script>(ent.first))
	//		{
	//			manager->layerList[i]->mInternalECS->GetComponentFrommanager<Script>(ent.first).Detatch();
	//		}
	//	}


	//	// free the scenes
	//	//scNames.push_back(manager->layerList[i]->name);
	//	//scActive.push_back(manager->layerList[i]->active);
	//	//delete manager->layerList[i];
	//	//manager->layerList[i] = new Scene();
	//	//manager->layerList[i]->name = scNames[manager->layerList.size() - 1 - i];

	//	//manager->layerList[i]->SceneDeserialize(scNames[manager->layerList.size() - 1 - i], true);
	//	


	//	




	//	// init cameras
	//	//FLEngine::Instance().Get<FLCameraController>()->InitCameras();
	//}
	
	manager->SwitchScene(startScene, true);

	for (int i = manager->layerList.size() - 1; i >= 0; --i)
	{
		if (manager->layerList[i]->name == pannel->currentLayer)
		{
			pannel->elayer = manager->layerList[i];
		}
	}

	// Inits each scene
	//for (int i = 0; i < manager->layerList.size(); ++i)
	//{
	//	manager->layerList[i]->mInternalECS->Init();
	//}
	if (FLEngine::Instance().Get<FLNavigationMesh>())
		FLEngine::Instance().Get<FLNavigationMesh>()->ResetInfluenceData();

	// Deserializes each scene
	//for (int i = 0; i < manager->layerList.size(); ++i)
	//{
	//	// deserialize from temp file


	//}

	editorCam = FLEngine::Instance().Get<FLCameraController>()->GetCamera("editor");
	if (!editorCam)
	{
		FLEngine::Instance().Get<FLCameraController>()->InitCameras();
		editorCam = FLEngine::Instance().Get<FLCameraController>()->GetCamera("editor");
	}


	// RILEY NOTE: Menu manager will probably still need to be reinitted when exiting in editor, but this is a temporary fix
	FLMenuManager* menuManager = FLEngine::Instance().Get<FLMenuManager>();
	menuManager->Init();
}

void SceneViewPannel::Render()
{
	compiling = false;
	bool isOpen = true;

	// start scene view
	ImGui::Begin("Sceneview", &isOpen, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoScrollWithMouse | ImGuiWindowFlags_NoScrollbar);
		
	// grid
	ImDrawList* draw_list = ImGui::GetWindowDrawList();

	ImU32 GRID_COLOR = IM_COL32(200, 200, 200, 40);
	float GRID_SZ = 64.0f / ((zoom + .7f));
	if (GRID_SZ > 0 && editorCam && Time::IsFrozen() && FLEngine::Instance().Get<FLOptions>()->grid)

	{
		ImVec2 win_pos = ImGui::GetCursorScreenPos();
		ImVec2 canvas_sz = { ImGui::GetWindowWidth(), ImGui::GetWindowHeight() };
		for (float x = fmodf(-editorCam->GetTranslationVec3().x, GRID_SZ); x < canvas_sz.x; x += GRID_SZ)
			draw_list->AddLine(ImVec2(x, 0.0f) + win_pos, ImVec2(x, canvas_sz.y) + win_pos, GRID_COLOR);
		for (float y = fmodf(editorCam->GetTranslationVec3().y, GRID_SZ); y < canvas_sz.y; y += GRID_SZ)
			draw_list->AddLine(ImVec2(0.0f, y) + win_pos, ImVec2(canvas_sz.x, y) + win_pos, GRID_COLOR);
		//for (float x = fmodf(0, GRID_SZ); x < canvas_sz.x; x += GRID_SZ)
		//	draw_list->AddLine(ImVec2(x, 0.0f) + win_pos, ImVec2(x, canvas_sz.y) + win_pos, GRID_COLOR);
		//for (float y = fmodf(0, GRID_SZ); y < canvas_sz.y; y += GRID_SZ)
		//	draw_list->AddLine(ImVec2(0.0f, y) + win_pos, ImVec2(canvas_sz.x, y) + win_pos, GRID_COLOR);
	}



	// update editor camera
	controlCamera();

	for (auto& scene : pannel->mParent->Get<FLSceneManager>()->layerList)
	{
		// check if any script is compiling to block play
		auto ecs = scene->mInternalECS;
		for (auto ent : ecs->mEntityManager.mInternalEntities)
		{
			if (ecs->HasComponent<Script>(ent.first))
			{
				if (ecs->GetComponentFrommanager<Script>(ent.first).compiling)
				{
					compiling = true;
					break;
				}
			}
		}
	}

	// scene view dimensions
	glm::vec2 winDims = { 1920, 1080 };
	if (!Time::IsFrozen())
	{
		winDims = ((ImGui::GetWindowSize().y / 9) > (ImGui::GetWindowSize().x / 16)) ? glm::vec2{ ImGui::GetWindowSize().x, (ImGui::GetWindowSize().x / 16) * 9 } : glm::vec2{ (ImGui::GetWindowSize().y / 9) * 16, ImGui::GetWindowSize().y };
	}

	// calculate size to display
	FLSys* sys = pannel->mParent->Get<FLSys>();
	sys->gui->x = winDims.x;
	sys->gui->y = winDims.y;
	ImVec2 cursorPos = ImGui::GetCursorScreenPos();
	sys->gui->xPos = cursorPos.x + (sys->gui->x / 2);
	sys->gui->yPos = cursorPos.y + (sys->gui->y / 2);

	ImVec4 tint = { 1, 1, 1, 1 };
	if (compiling)
	{
		tint = { 0.4f, 0.4f, 0.4f, 1 };
	}

	// display scene
	ImGui::Image((void*)(uint64_t)pannel->cfb, ImVec2{ winDims.x, winDims.y }, { 0, 1 }, { 1, 0 }, tint);



	// allow droping scenes in scene view
	if (ImGui::BeginDragDropTarget())
	{
		if (const ImGuiPayload* payload = ImGui::AcceptDragDropPayload("Content_Browser_Item"))
		{

			const char* mPath = (const char*)payload->Data;

			std::string tempPath(mPath);
			std::filesystem::path pathF(tempPath);
			if (pathF.extension() == ".fls")
			{
				pathF.replace_extension();
				std::string dropName = pathF.filename().string();
				const char* itemPath = dropName.c_str();
				std::string path(itemPath);

				Scene* newScene = new Scene();
				newScene->SceneDeserialize(path);
				pannel->mParent->Get<FLSceneManager>()->AddScene(newScene);
			}

			if (pathF.extension() == ".scene")
			{
				pathF.replace_extension();
				std::string dropName = pathF.filename().string();
				const char* itemPath = dropName.c_str();
				std::string path(itemPath);

				pannel->mParent->Get<FLSceneManager>()->sceneNames.push_back(path);
			}
			
			else if (pathF.extension() == ".json" && pannel->currentLayer != "")
			{
				pathF.replace_extension();
				std::string dropName = pathF.filename().string();
				const char* itemPath = dropName.c_str();
				std::string path(itemPath);

				// Create path to file
				std::string fileP = "./Data/Objects/" + path + ".json";

				// Open file
				Stream file;
				file.Open(fileP);

				// Open it as a Json document
				rapidjson::Document doc;
				rapidjson::IStreamWrapper is(*file.File());

				// Parse it into Document
				doc.ParseStream(is);

				// Make sure file is open
				if (file.File()->is_open())
				{
					// And no parse errors
					if (!doc.HasParseError())
					{
						std::string defName = path + " Archetype";
						ECS* ecs = FLEngine::Instance().Get<FLSceneManager>()->GetScene(pannel->currentLayer)->mInternalECS;
						FLEngine::Instance().Get<FLSceneManager>()->GetScene(pannel->currentLayer)->ReadObject(doc, ecs->mParentScene->mInternalECS, ecs->mParentScene->mArchetypeECS, defName);
					}
				}

				file.Close();
			}
			else
			{
				MessageBoxA(NULL, "The file type you submitted was not a .fls or .scene\nPlease try again", "File Type", NULL);
			}

		}

		ImGui::EndDragDropTarget();
	}
	
	// Gizmos
	EntityID selected = pannel->object;
	Scene* scene = pannel->elayer;




	if (ImGui::IsWindowFocused() || ImGui::IsWindowHovered())
	{
		if (Input::KeyPressed(GLFW_KEY_TAB))
		{
			flyMode = !flyMode;
		}

		if (!flyMode)
		{

			if (Input::KeyDown(GLFW_KEY_Q))
			{
				gizmoType = -1;

			}
			if (Input::KeyDown(GLFW_KEY_W))
			{
				gizmoType = ImGuizmo::OPERATION::TRANSLATE;
			}
			if (Input::KeyDown(GLFW_KEY_E))
			{
				gizmoType = ImGuizmo::OPERATION::ROTATE;
			}
			if (Input::KeyDown(GLFW_KEY_R))
			{
				gizmoType = ImGuizmo::OPERATION::SCALE;
			}
		}
	}

	if (Time::IsFrozen() && gizmoType != -1 && selected && scene && scene->mInternalECS->EManager().EntityExists(selected) && scene->mInternalECS->HasComponent<Transform>(selected))
	{
		ImGuizmo::SetOrthographic(true);
		ImGuizmo::SetDrawlist();
		float winWidth = (float)ImGui::GetWindowWidth();
		float winHeight = (float)ImGui::GetWindowHeight();
		ImGuizmo::SetRect(ImGui::GetWindowPos().x, ImGui::GetWindowPos().y, winDims.x, winDims.y);

		// camera/view/projection matrices
		glm::mat4 cameraMatrix = editorCam->GetTranslation();
		const glm::mat4& projectionMatrix = FLEngine::Instance().Get<FLRenderer>()->GetProjection(true);

		Transform& trans = scene->mInternalECS->GetComponentFrommanager<Transform>(selected);
		//glm::vec2 t = trans.Translation().glm();
		//glm::vec2 scale = trans.Scale().glm();
		//float rot = trans.Rotation();
		//
		//// make mat4 from t scale and rot
		//glm::mat4 pos = glm::translate(glm::mat4(1.0f), glm::vec3(t, 0));
		glm::mat4 pos = trans.Matrix2D();

		bool snap = Input::KeyDown(GLFW_KEY_LEFT_CONTROL);
		float snapValue = 0.5f;
		if (gizmoType == ImGuizmo::OPERATION::ROTATE)
			snapValue = 45.0f;

		float snapValues[3] = { snapValue, snapValue, snapValue };
		
		ImGuizmo::Manipulate(glm::value_ptr(cameraMatrix), glm::value_ptr(projectionMatrix), (ImGuizmo::OPERATION)gizmoType, ImGuizmo::LOCAL, glm::value_ptr(pos), nullptr, snap ? snapValues : nullptr);

		if (ImGuizmo::IsUsing())
		{

			glm::vec3 translation, rotation, scale;
			DecomposeTransform(pos, translation, rotation, scale);
			
			// find delta rotation
			glm::vec3 deltaRotation = glm::degrees(rotation) - glm::vec3(0,0,trans.Rotation());

			float newRot = deltaRotation.z + deltaRotation.z;
			
			trans.Translation() = vector2D(translation.x, translation.y);
			trans.Rotation() += deltaRotation.z;
			trans.Scale() = vector2D(scale.x, scale.y);
		}
	}
	

	if (compiling)
	{
		ImGuiIO& io = ImGui::GetIO();
		auto boldFont = io.Fonts->Fonts[0];
		ImGui::PushFont(boldFont);
		ImGui::SetCursorPos({ sys->gui->xPos / 2 ,sys->gui->yPos });
		ImGui::Text("Recompiling Scripts");
		ImGui::PopFont();
	}

	//showCameraBounds();



 // child window
	if (Time::IsFrozen())
	{
		ImGui::SetCursorPos({ 9, 31 });

		// set background color
		ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0.1f, 0.1f, 0.1f, 1.0f));
		ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 1.0f);
		ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(0, 4));
		ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(0, 0));

		// calculate size
		
		ImGui::BeginChild("TOOLS", toolbarSize, true);

		ImGui::BeginGroup();
		GLuint tex = flyButton->getID();
		// mode text
		std::string mode = "Mode: ";
		if (flyMode)
		{
			mode += "Fly";
		}
		else
		{
			mode += "Work";
			tex = workButton->getID();
		}

		ImVec2 buttonSize = { 30,30 };

		if (ImGui::ImageButton((void*)(size_t)tex, buttonSize))
		{
			flyMode = !flyMode;
		}
		if (ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenDisabled))
		{
			std::string tip = mode + " Toggle(Tab) \nFly Mode: Move camera with WASD \nWork Mode: Gizmos";
			ImGui::SetTooltip(tip.c_str());
		}

		ImGui::Separator();

		if (!flyMode)
		{

			// gizmos

			tex = dragButton->getID();
			if (gizmoType == -1)
			{
				pannel->setButtonColor(ImVec4(0.05f, 0.05f, 0.05f, 1.0f));
			}
			else
			{
				pannel->setButtonColor(ImVec4(0.2f, 0.2f, 0.2f, 1.0f));
			}
			if (ImGui::ImageButton((void*)(size_t)tex, buttonSize))
			{
				gizmoType = -1;
			}
			if (ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenDisabled))
			{
				ImGui::SetTooltip("Move Mode (Q)\nMove around with right or left click");
			}
			pannel->resetButtonColor();

			//
			tex = transformButton->getID();
			if (gizmoType == ImGuizmo::OPERATION::TRANSLATE)
			{
				pannel->setButtonColor(ImVec4(0.05f, 0.05f, 0.05f, 1.0f));
			}
			else
			{
				pannel->setButtonColor(ImVec4(0.2f, 0.2f, 0.2f, 1.0f));
			}
			if (ImGui::ImageButton((void*)(size_t)tex, buttonSize))
			{
				gizmoType = ImGuizmo::OPERATION::TRANSLATE;
			}
			if (ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenDisabled))
			{
				ImGui::SetTooltip("Translate Mode (W)");
			}
			pannel->resetButtonColor();
			
			//
			tex = rotateButton->getID();
			if (gizmoType == ImGuizmo::OPERATION::ROTATE)
			{
				pannel->setButtonColor(ImVec4(0.05f, 0.05f, 0.05f, 1.0f));
			}
			else
			{
				pannel->setButtonColor(ImVec4(0.2f, 0.2f, 0.2f, 1.0f));
			}
			if (ImGui::ImageButton((void*)(size_t)tex, buttonSize))
			{
				gizmoType = ImGuizmo::OPERATION::ROTATE;

			}
			if (ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenDisabled))
			{
				ImGui::SetTooltip("Rotate Mode (E)");
			}
			pannel->resetButtonColor();
			
			//
			tex = resizeButton->getID();
			if (gizmoType == ImGuizmo::OPERATION::SCALE)
			{
				pannel->setButtonColor(ImVec4(0.05f, 0.05f, 0.05f, 1.0f));
			}
			else
			{
				pannel->setButtonColor(ImVec4(0.2f, 0.2f, 0.2f, 1.0f));
			}
			if (ImGui::ImageButton((void*)(size_t)tex, buttonSize))
			{
				gizmoType = ImGuizmo::OPERATION::SCALE;
			}
			if (ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenDisabled))
			{
				ImGui::SetTooltip("Scale Mode (R)");
			}
			pannel->resetButtonColor();
		}
		else
		{
			ImGui::Text("W - Up");
			ImGui::Text("S - Down");
			ImGui::Text("A - Left");
			ImGui::Text("D - Right");

			ImGui::Text("Shift - Fast");
		}

		ImGui::EndGroup();
		
		toolbarSize = ImGui::GetItemRectSize() + ImVec2(16, 16);

		ImGui::EndChild();
		ImGui::PopStyleColor();
		ImGui::PopStyleVar(3);
	}
	

	ImGui::End();

	SceneControls();
	
}

void SceneViewPannel::SceneControls()
{



	if (ImGui::BeginMenuBar())
	{

		
		// remove button rounding
		ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 0.0f);

		ImVec2 buttonSize = { 30, 22 };
		float middle = ImGui::GetContentRegionAvail().x / 2;

		ImGui::SetCursorPos({ 5, 5 });

		GLuint tex = historyButton->getID();

		if (ImGui::ImageButton((void*)(size_t)tex, buttonSize))
		{
			ActionRecord::showChanges = !ActionRecord::showChanges;
		}
		
		ImGui::SetCursorPos({ middle - buttonSize.x *2 - 10, 5 });

		// play button
		if (Time::IsFrozen() && !compiling)
		{
			pannel->setButtonColor({ .1f, .5f, .1f, 1 });
		}
		
		tex = playButton->getID();

		
		ImVec2 uv0 = ImVec2(0, 0);
		ImVec2 uv1 = ImVec2(1, 1);
		if (ImGui::ImageButton((void*)(size_t)tex, buttonSize, uv0, uv1) && Time::IsFrozen() && !compiling)
		{
			if (Time::IsFrozen())
			{
				pannel->resetButtonColor();
			}

			FLSceneManager* manager = pannel->mParent->Get<FLSceneManager>();

			// serialize scene temporarily so not reloading base scene data
			for (int i = 0; i < manager->layerList.size(); ++i)
			{
				//if (manager->sceneList[i]->active)
				//{
					//for (auto& ent : manager->sceneList[i]->mInternalECS->mEntityManager.mInternalEntities)
				{
					manager->layerList[i]->SceneSerialize(true);

				}
				//}
			}

			// start game
			Time::Unfreeze();
			// Hide Cursor
			ShowCursor(false); //NOTE: uncomment to hide cursor in game


			startScene = manager->currentLayer;
			
			FLCameraController* cam = pannel->mParent->Get<FLCameraController>();
			cam->Shutdown();
			cam->InitCameras();
		}
		if (Time::IsFrozen() && !compiling)
		{
			pannel->resetButtonColor();

		}

		ImGui::SetCursorPos({ middle - buttonSize.x, 5 });

		// stop game
		if (!Time::IsFrozen() && !compiling)
		{
			pannel->setButtonColor({ .5f, 0, 0, 1 });
		}

		tex = stopButton->getID();

		if ((ImGui::ImageButton((void*)(size_t)tex, buttonSize) || Input::KeyDown(GLFW_KEY_ESCAPE)) && !Time::IsFrozen() && !compiling)
		{
			if (!Time::IsFrozen())
			{
				pannel->resetButtonColor();
			}
			stop();

		}
		if (!Time::IsFrozen() && !compiling)
		{
			pannel->resetButtonColor();
		}

		bool& fs = pannel->mParent->Get<FLSys>()->gui->fs;
		bool orig = fs;

		if (fs)
		{
			pannel->setButtonColor({ 0,0,.5f, 1 });
		}

		ImGui::SetCursorPos({ middle + 10, 5 });
		
		tex = fullScreenButton->getID();

		if (ImGui::ImageButton((void*)(size_t)tex, buttonSize))
		{
			fs = !fs;
		}
		if (orig)
		{
			pannel->resetButtonColor();
		}
		
		ImGui::PopStyleVar();

		ImGui::EndMenuBar();
	}
	else 
	{
		ImGui::PopStyleColor();
	}

	
}

void SceneViewPannel::controlCamera()
{
	// get editor cam
	

	if (editorCam == nullptr)
	{
		editorCam = pannel->mParent->Get<FLCameraController>()->GetCamera("editor");
		if (editorCam == nullptr)
		{
			return;
		}
		editorCam->SetZoomXY(zoomBase.x, zoomBase.y);
	}
	else
	{
		editorCam = pannel->mParent->Get<FLCameraController>()->GetCamera("editor");
		glm::vec2 mouse = Input::MouseTranslation();
		FLSys* sys = pannel->mParent->Get<FLSys>();

		if (ImGui::IsWindowHovered())
		{
			hovered = true;
			// RILEY NOTE: Check with cyrus, but this is the function the sometimes breaks on shutdown. cam is null, so calling this breaks when you try to set mzoom. Maybe just check if cam is null?
			editorCam->SetZoomXY(zoomBase.x + (float)zoom, zoomBase.y + (float)zoom);

		}
		else
		{
			hovered = false;
		}

		if (ImGui::IsWindowFocused() && flyMode)
		{

			float speed;
			if (Input::KeyDown(GLFW_KEY_LEFT_SHIFT))
				speed = 500;
			else
				speed = 200;

			speed *= 1 + editorCam->GetZoomMat2()[0][0];

			// move right
			if (Input::KeyDown(GLFW_KEY_D))
			{
				glm::vec3 trans = editorCam->GetTranslationVec3();
				trans.x += speed * Time::EditorDt();
				editorCam->SetTranslationXY(trans.x, trans.y);
			}
			// move left
			if (Input::KeyDown(GLFW_KEY_A))
			{
				glm::vec3 trans = editorCam->GetTranslationVec3();
				trans.x -= speed * Time::EditorDt();
				editorCam->SetTranslationXY(trans.x, trans.y);
			}
			// move up
			if (Input::KeyDown(GLFW_KEY_W))
			{
				glm::vec3 trans = editorCam->GetTranslationVec3();
				trans.y += speed * Time::EditorDt();
				editorCam->SetTranslationXY(trans.x, trans.y);
			}
			// move down
			if (Input::KeyDown(GLFW_KEY_S))
			{
				glm::vec3 trans = editorCam->GetTranslationVec3();
				trans.y -= speed * Time::EditorDt();
				editorCam->SetTranslationXY(trans.x, trans.y);
			}
		}

		if (ImGui::IsWindowFocused() && Input::MousePressed(0))
		{
			bool found = false;
			//for (auto& scene : FLEngine::Instance().Get<FLSceneManager>()->sceneList)
			//{
			if (pannel->currentLayer != "")
			{
				auto* scene = FLEngine::Instance().Get<FLSceneManager>()->GetScene(pannel->currentLayer);
				if (scene->active)
				{
					ECS* ecs = scene->mInternalECS;
					for (auto& obj : ecs->mEntityManager.mInternalEntities)
					{
						EntityID id = obj.first;
						if (ecs->HasComponent<Transform>(id) && !ecs->HasComponent<Owner>(id))
						{
							if (ecs->HasComponent<Tag>(id) && ecs->GetComponentFrommanager<Tag>(id).HasTag("Hide"))
							{
								continue;
							}

							// select object if mouse is over it using mouse and transform and camera zoom
							Transform& trans = ecs->GetComponentFrommanager<Transform>(id);
							glm::vec2 pos = trans.Translation().glm();
							glm::vec2 scale = trans.Scale().glm();
							glm::vec2 mouse = Input::MouseTranslationInWorld();

							//mouse = editorCam->GetZoomMat2() * mouse;

							// scale scale
							scale.x *= editorCam->GetZoomMat2()[0][0];


							if (mouse.x >= pos.x - scale.x && mouse.x <= pos.x + scale.x)
							{
								//if (mouse.y >= trans.Translation()._y - trans.Scale()._y && mouse.y <= trans.Translation()._y + trans.Scale()._y)
								{
									//object = id;
									//currentScene = scene->GetName();
									found = true;
									break;
								}
							}

						}

					}
				}

				//if (found)
					//break;
			}
		}

		if (ImGui::IsWindowHovered() || ImGui::IsWindowFocused())
		{

			// on left mouse click set ancor
			if (!click && !rightClick && Input::MousePressed(1))
			{
				click = true;
				clickPos = Input::Instance().MouseTranslation();
			}
			// on up reset
			else if (!Input::MousePressed(1))
			{
				click = false;
			}

			// on left mouse click set ancor
			if (!rightClick && !click && Input::MousePressed(0))
			{
				rightClick = true;
				clickPos = Input::Instance().MouseTranslation();
			}
			// on up reset
			else if (!Input::MousePressed(0))
			{
				rightClick = false;
			}

			if (((click || rightClick) && !flyMode && gizmoType == -1) || (click && !flyMode))
			{
				glm::vec2 mouse = Input::MouseTranslation();
				glm::vec2 delta = mouse - clickPos;
				// account for zoom
				delta *= editorCam->GetZoomMat2()[0][0];

				clickPos = mouse;

				glm::vec translation = editorCam->GetTranslationVec3();
				translation.x -= delta.x;
				translation.y -= delta.y;
				editorCam->SetTranslationXY(translation.x, translation.y);
			}
		}

	}
}

bool DecomposeTransform(const glm::mat4& transform, glm::vec3& translation, glm::vec3& rotation, glm::vec3& scale)
{
	// From glm::decompose in matrix_decompose.inl

	using namespace glm;
	using T = float;

	mat4 LocalMatrix(transform);

	// Normalize the matrix.
	if (epsilonEqual(LocalMatrix[3][3], static_cast<float>(0), epsilon<T>()))
		return false;

	// First, isolate perspective.  This is the messiest.
	if (
		epsilonNotEqual(LocalMatrix[0][3], static_cast<T>(0), epsilon<T>()) ||
		epsilonNotEqual(LocalMatrix[1][3], static_cast<T>(0), epsilon<T>()) ||
		epsilonNotEqual(LocalMatrix[2][3], static_cast<T>(0), epsilon<T>()))
	{
		// Clear the perspective partition
		LocalMatrix[0][3] = LocalMatrix[1][3] = LocalMatrix[2][3] = static_cast<T>(0);
		LocalMatrix[3][3] = static_cast<T>(1);
	}

	// Next take care of translation (easy).
	translation = vec3(LocalMatrix[3]);
	LocalMatrix[3] = vec4(0, 0, 0, LocalMatrix[3].w);

	vec3 Row[3], Pdum3;

	// Now get scale and shear.
	for (length_t i = 0; i < 3; ++i)
		for (length_t j = 0; j < 3; ++j)
			Row[i][j] = LocalMatrix[i][j];

	// Compute X scale factor and normalize first row.
	scale.x = length(Row[0]);
	Row[0] = detail::scale(Row[0], static_cast<T>(1));
	scale.y = length(Row[1]);
	Row[1] = detail::scale(Row[1], static_cast<T>(1));
	scale.z = length(Row[2]);
	Row[2] = detail::scale(Row[2], static_cast<T>(1));

	// At this point, the matrix (in rows[]) is orthonormal.
	// Check for a coordinate system flip.  If the determinant
	// is -1, then negate the matrix and the scaling factors.
#if 0
	Pdum3 = cross(Row[1], Row[2]); // v3Cross(row[1], row[2], Pdum3);
	if (dot(Row[0], Pdum3) < 0)
	{
		for (length_t i = 0; i < 3; i++)
		{
			scale[i] *= static_cast<T>(-1);
			Row[i] *= static_cast<T>(-1);
		}
	}
#endif
	
	rotation.y = asin(-Row[0][2]);
	if (cos(rotation.y) != 0) {
		rotation.x = atan2(Row[1][2], Row[2][2]);
		rotation.z = atan2(Row[0][1], Row[0][0]);
	}
	else {
		rotation.x = atan2(-Row[2][0], Row[1][1]);
		rotation.z = 0;
	}


	return true;


	return true;
}