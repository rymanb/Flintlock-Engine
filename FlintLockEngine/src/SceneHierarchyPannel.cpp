
//------------------------------------------------------------------------------
//
// File Name:	SceneHierarchyPannel.cpp
// Author(s):	Ryman Barnett 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "SceneHierarchyPannel.h"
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
#include "HealthPool.h"
#include "AmmoPool.h"
#include "Tag.h"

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

SceneHierarchyPannel::SceneHierarchyPannel(ImGuiPannel* parent)
{
	pannel = parent;
}

void SceneHierarchyPannel::Render()
{
	


	if (ImGui::Begin("Layers"))
	{

		std::vector<Scene*> layerList = pannel->mParent->Get<FLSceneManager>()->layerList;
		
		// draw scene tree for each scene
		for (int i = 0; i < layerList.size(); ++i)
		{
			auto* scene = layerList[i];
			drawLayerTree(scene);
		}

		ImGui::Separator();



		// show current scene
		pannel->elayer = FLEngine::Instance().Get<FLSceneManager>()->GetScene(pannel->currentLayer);
		if (pannel->currentLayer != "" && pannel->elayer)
		{
			
			pannel->currentLayer = pannel->elayer->GetName();
			sceneRename = pannel->currentLayer;

			// enable/disable scene
			ImGui::Checkbox("Active: ", &sceneActive);

			// renam scene box
			ImGui::Text("Rename Layer: "); ImGui::SameLine(); ImGui::InputText("##scenenamebox", &sceneRename);
			Scene* scene = pannel->mParent->Get<FLSceneManager>()->GetScene(pannel->currentLayer);
			scene->active = sceneActive;
			// protect againt no name
			if (sceneRename != "")
			{
				if (Input::KeyPressed(GLFW_KEY_ENTER) && sceneRename != pannel->currentLayer)    
				{
					scene->AddName(sceneRename);
					 
					std::function<void(void)> action = std::bind(&Scene::AddName, scene, sceneRename);
					std::function<void(void)> undo = std::bind(&Scene::AddName, scene, pannel->currentLayer);

					pannel->currentLayer = sceneRename;



					ActionRecord::LogAction(action, undo, "Rename Layer: " + pannel->currentLayer);
				}
				if (Input::KeyPressed(GLFW_KEY_ESCAPE) || !ImGui::IsWindowFocused())
				{
					sceneRename = pannel->currentLayer;
				}
			}

			ImGui::Separator();
			// save scene
			if (ImGui::Button("Save Layer"))
			{
				pannel->mParent->Get<FLSys>()->gui->SaveScene(pannel->currentLayer);
			}
			ImGui::SameLine();

		}

		if (ImGui::Button("New Layer"))
		{
			pannel->mParent->Get<FLSys>()->gui->NewScene();

			std::function<void(void)> action = std::bind(&ImGuiLayer::NewScene, pannel->mParent->Get<FLSys>()->gui);
			std::function<void(void)> undo = std::bind(&FLSceneManager::RemoveScene, pannel->mParent->Get<FLSceneManager>(), "New Scene");

			ActionRecord::LogAction(action, undo, "New Scene");
		}

		// drag drop target for scenes
		ImGui::SetItemAllowOverlap();
		ImVec2 pos = ImGui::GetCursorScreenPos();
		pos.y -= 80;
		ImGui::SetCursorScreenPos(pos);


		if (const ImGuiPayload* payload = BeginDrapDropTargetWindow("Content_Browser_Item"))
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
				newScene->name += " Layer"; // Adds modifier to the name, to make it work with dragging a scene to where there already is one of the same name
				pannel->mParent->Get<FLSceneManager>()->AddScene(newScene);

				std::function<void(void)> action = std::bind(&FLSceneManager::AddScene, pannel->mParent->Get<FLSceneManager>(), newScene);
				std::function<void(void)> undo = std::bind(&FLSceneManager::RemoveScene, pannel->mParent->Get<FLSceneManager>(), newScene->GetName());

				ActionRecord::LogAction(action, undo, "Add Scene: " + newScene->name);
			}
			else
			{
				MessageBoxA(NULL, "The file type you submitted was not a .fls\nPlease try again", "File Type", NULL);
			}


			ImGui::EndDragDropTarget();
		}
	}

	ImGui::End();

	if (ImGui::Begin("Scene Hierarchy"))
	{
		drawSceneTree();

		ImGui::Separator();

		if (pannel->currentScene != "")
		{
			std::vector<std::string>& scenes = pannel->mParent->Get<FLSceneManager>()->sceneNames;
			auto itr = std::find(scenes.begin(), scenes.end(), pannel->currentScene);

			ImGui::Text("Rename Scene: "); ImGui::SameLine(); ImGui::InputText("##renamebox", &pannel->currentScene);
			pannel->mParent->Get<FLSceneManager>()->currentLayer = pannel->currentScene;
			if (pannel->currentScene != scenes[itr - scenes.begin()])
			{
				// rename file
				std::string oldName = scenes[itr - scenes.begin()];
				std::string newName = pannel->currentScene;
				std::string oldPath = "./Data/Scenes/ScenePkg/" + oldName + ".json";
				std::string newPath = "./Data/Scenes/ScenePkg/" + newName + ".json";

				if (std::filesystem::exists(newPath))
				{
					std::filesystem::remove(newPath);
				}

				std::filesystem::copy_file(oldPath, newPath);

				if (std::filesystem::exists(oldPath))
				{
					std::filesystem::remove(oldPath);
				}

				scenes[itr - scenes.begin()] = pannel->currentScene;


				pannel->mParent->Get<FLSceneManager>()->SerializePaths();

			}

			if (ImGui::Button("New Scene"))
			{
				pannel->mParent->Get<FLSceneManager>()->NewScene("NewScene");
			}

			if (ImGui::Button("Save Scene"))
			{
				for (auto layer : pannel->mParent->Get<FLSceneManager>()->layerList)
				{
					layer->SceneSerialize();
				}


				pannel->mParent->Get<FLSceneManager>()->SerializePaths();

			}

			// drag drop target for scenes
			ImGui::SetItemAllowOverlap();
			ImVec2 pos = ImGui::GetCursorScreenPos();
			pos.y -= 80;
			ImGui::SetCursorScreenPos(pos);


			if (const ImGuiPayload* payload = BeginDrapDropTargetWindow("Content_Browser_Item"))
			{

				const char* mPath = (const char*)payload->Data;

				std::string tempPath(mPath);
				std::filesystem::path pathF(tempPath);
				if (pathF.extension() == ".scene")
				{
					pathF.replace_extension();
					std::string dropName = pathF.filename().string();
					const char* itemPath = dropName.c_str();
					std::string path(itemPath);

					pannel->mParent->Get<FLSceneManager>()->sceneNames.push_back(path);
				}
				else
				{
					MessageBoxA(NULL, "The file type you submitted was not a .scene\nPlease try again", "File Type", NULL);
				}


				ImGui::EndDragDropTarget();
			}


		}
	}
	ImGui::End();
}

void SceneHierarchyPannel::drawSceneTree()
{
	std::vector<std::string>& scene = pannel->mParent->Get<FLSceneManager>()->sceneNames;
	for (std::string name : scene)
	{
		// set font to bold
		ImGuiIO& io = ImGui::GetIO();
		auto boldFont = io.Fonts->Fonts[0];


		ImGuiTreeNodeFlags flags = ((pannel->currentScene == name) ? ImGuiTreeNodeFlags_Selected : 0) | ImGuiTreeNodeFlags_OpenOnArrow;
		flags |= ImGuiTreeNodeFlags_SpanAvailWidth | ImGuiTreeNodeFlags_AllowItemOverlap;


		float lineHeight = ImGui::GetFontSize() + ImGui::GetStyle().FramePadding.y * 2.0f;
		ImVec2 contentRegion = ImGui::GetContentRegionAvail();

		ImGui::PushFont(boldFont);

		// start tree
		bool opened = ImGui::TreeNodeEx(name.c_str(), flags);
		ImGui::PopFont();



		// if scene is clicked set it to selected
		if (ImGui::IsItemClicked())
		{
			if (pannel->currentScene != name)
			{
				pannel->currentScene = name;
				pannel->currentLayer = "";
				pannel->elayer = nullptr;

				if (!Time::IsFrozen())
				{
					pannel->sceneView->stop();
				}
				pannel->mParent->Get<FLSceneManager>()->SwitchScene(name);
				this->Reset();
			}

		}

		// right click ottion to delete
		bool isDeleted = false;
		if (ImGui::BeginPopupContextItem())
		{

			if (ImGui::MenuItem("Delete Scene"))
			{
				isDeleted = true;
			}
			ImGui::EndPopup();

		}



		// if opened
		if (opened)
		{
			ImGuiTreeNodeFlags flags = ImGuiTreeNodeFlags_OpenOnArrow;
			bool opened = ImGui::TreeNodeEx(name.c_str(), flags);
			if (opened)
				ImGui::TreePop();
			ImGui::TreePop();
		}

		if (isDeleted)
		{
			pannel->mParent->Get<FLSceneManager>()->SwitchScene("");
			// find pos of scene in names
			// vec itr
			auto itr = std::find(scene.begin(), scene.end(), name);
			pannel->mParent->Get<FLSceneManager>()->sceneNames.erase(itr);

			Reset();
			pannel->currentScene = "";

		}

		if (name == pannel->currentScene)
		{
			FLSceneManager* manager = pannel->mParent->Get<FLSceneManager>();

			ImGui::SameLine(contentRegion.x - (lineHeight * 3) * 0.53f);

			// move up list
			if (ImGui::Button("^", ImVec2{ lineHeight, lineHeight }))
			{
				manager->moveUp(name);

				std::function<void(void)> action = std::bind(&FLSceneManager::moveUp, manager, name);
				std::function<void(void)> undo = std::bind(&FLSceneManager::moveDown, manager, name);

				ActionRecord::LogAction(action, undo, "scene Move Up: " + name);
			}

			ImGui::SameLine(contentRegion.x - lineHeight * 0.53f);

			// move scene down list
			if (ImGui::Button("v", ImVec2{ lineHeight, lineHeight }))
			{
				manager->moveDown(name);

				std::function<void(void)> action = std::bind(&FLSceneManager::moveDown, manager, name);
				std::function<void(void)> undo = std::bind(&FLSceneManager::moveUp, manager, name);

				ActionRecord::LogAction(action, undo, "Scene Move Down: " + name);
			}
		}

	}
}

void SceneHierarchyPannel::drawLayerTree(Scene* scene)
{
	// set font to bold
	FLSceneManager* manager = pannel->mParent->Get<FLSceneManager>();
	ImGuiIO& io = ImGui::GetIO();
	auto boldFont = io.Fonts->Fonts[0];


	ImGuiTreeNodeFlags flags = ((pannel->currentLayer == scene->GetName()) ? ImGuiTreeNodeFlags_Selected : 0) | ImGuiTreeNodeFlags_OpenOnArrow;
	flags |= ImGuiTreeNodeFlags_SpanAvailWidth | ImGuiTreeNodeFlags_AllowItemOverlap;


	float lineHeight = ImGui::GetFontSize() + ImGui::GetStyle().FramePadding.y * 2.0f;
	ImVec2 contentRegion = ImGui::GetContentRegionAvail();

	ImGui::PushFont(boldFont);

	// start tree
	bool opened = ImGui::TreeNodeEx(scene->GetName().c_str(), flags);
	ImGui::PopFont();



	// if scene is clicked set it to selected
	if (ImGui::IsItemClicked())
	{
		struct SceneChange
		{
			static void Select(std::string& currentLayer, const std::string& sceneName, Scene** elayer, Scene* scene)
			{
				currentLayer = sceneName;
				*elayer = scene;
			}
		};

		std::function<void(void)> action = std::bind(&SceneChange::Select, std::ref(pannel->currentLayer), scene->GetName(), &pannel->elayer, scene);
		std::function<void(void)> undo = std::bind(&SceneChange::Select, std::ref(pannel->currentLayer), pannel->currentLayer, &pannel->elayer, pannel->elayer);

		ActionRecord::LogAction(action, undo, "Layer Change: " + scene->name);

		SceneChange::Select(pannel->currentLayer, scene->GetName(), &pannel->elayer, scene);
		pannel->object = 0;
		//escene = scene;
		sceneRename = pannel->currentLayer;
		sceneActive = scene->active;

	}

	// right click ottion to delete
	bool isDeleted = false;
	if (ImGui::BeginPopupContextItem())
	{

		if (ImGui::MenuItem("Delete Layer"))
		{
			isDeleted = true;
		}
		ImGui::EndPopup();

	}


	// if opened
	if (opened)
	{
		ImGuiTreeNodeFlags flags = ImGuiTreeNodeFlags_OpenOnArrow;
		bool opened = ImGui::TreeNodeEx(scene->GetName().c_str(), flags);
		if (opened)
			ImGui::TreePop();
		ImGui::TreePop();
	}

	if (isDeleted)
	{
		// find scene position
		FLEngine::Instance().Get<FLSceneManager>()->RemoveScene(scene->GetName());

		std::function<void(void)> action = std::bind(&FLSceneManager::RemoveScene, manager, scene->GetName());
		std::function<void(void)> undo = std::bind(&FLSceneManager::AddScene, manager, scene);

		ActionRecord::LogAction(action, undo, "Scene Delete: " + scene->name);

		action();

		pannel->elayer = nullptr;
		pannel->currentLayer = "";
	}


}
