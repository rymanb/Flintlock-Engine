//------------------------------------------------------------------------------
//
// File Name:	ImguiPannel.cpp
// Author(s):	Ryman Barnett 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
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
#include "FLOptions.h"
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
#include "SceneViewPannel.h"
#include "SceneHierarchyPannel.h"

#include "MemorySystem.h"



// set up the pannel
ImGuiPannel::ImGuiPannel(unsigned fb) : mParent(0), cfb(fb), object()
{
	contentBrowser = new ContentBrowserPannel();
	ocp = new ObjectComponentPannel(this);
	sceneView = new SceneViewPannel(this);
	sceneHierarchy = new SceneHierarchyPannel(this);
	particleEditor = new ParticleEditor(this);

}

ImGuiPannel::~ImGuiPannel()
{
	delete contentBrowser;
	delete ocp;
	delete sceneView;
	delete sceneHierarchy;
	delete mInternalECS;
	delete mArchetypeECS;
}

void ImGuiPannel::Init(IEngine* engine)
{


	// make sure time is frozen 
	mParent = engine;
	mInternalECS = new ECS();
	mArchetypeECS = new ECSArchetype();
	Time::Freeze();

}

void ImGuiPannel::Pannel()
{

	if (Input::KeyPressed(GLFW_KEY_CAPS_LOCK))
	{
		//if (showParticleEditor) Time::Freeze();
		//else Time::Unfreeze();
		showParticleEditor = !showParticleEditor;
	}
	if (showParticleEditor)
	{
		particleEditor->Render();
	}
	else
	{

		ActionRecord::Update();


		ImNodes::Render(true);
		// draw the engine console
		drawConsole();

		Options();

		// draw scene pannel
		sceneHierarchy->Render();

		// draw object List
		ocp->Render();

		// render file hierarchy
		contentBrowser->Render();

		// draw Scene view
		sceneView->Render();

		ocp->ArchetypeEditor();
	}
	
	if (Time::IsFrozen())
	{
		autoSave();
	}
	
}



void ImGuiPannel::drawConsole()
{
	ImGui::Begin("Console");

	for (auto& scene : mParent->Get<FLSceneManager>()->layerList)
	{
		// check if any script is compiling to block play
		auto ecs = scene->mInternalECS;
		for (auto ent : ecs->mEntityManager.mInternalEntities)
		{
			if (ecs->HasComponent<Script>(ent.first))
			{
				Script& script = ecs->GetComponentFrommanager<Script>(ent.first);

					// set output when done
					if (!script.compiling && script.output != "")
					{
						consoleOut += script.output;
						script.output = "";
					}

			}
		}
	}

	// display compile info
	ImGui::TextWrapped(consoleOut.c_str());
	buffer.str(std::string());
	buffer.clear();

	ImGui::End();
}

void ImGuiPannel::Options()
{
	if (optionsOpen)
	{
		ImGui::Begin("Options", &optionsOpen);

		ImGui::Checkbox("Recompile Script as startup if Engine Library is out of date: ", &FLEngine::Instance().Get<FLOptions>()->compileLibOnStartup);

		ImGui::Checkbox("Autosave: ", &FLEngine::Instance().Get<FLOptions>()->autoSave);
		ImGui::DragFloat("Autosave Time (seconds)", &FLEngine::Instance().Get<FLOptions>()->saveTime);

		ImGuiLayer::Style& style = mParent->Get<FLSys>()->gui->currStyle;
		std::string ss = "Dark";

		switch (style)
		{
		case ImGuiLayer::Style::Dark:
		{
			ss = "Dark";
			break;
		}
		case ImGuiLayer::Style::Light:
		{
			ss = "Light";
			break;
		}

		}

		if (ImGui::BeginCombo("Theme", ss.c_str()))
		{
			bool is_selected = false;
			if (ImGui::Selectable("Dark", &is_selected))
			{
				style = ImGuiLayer::Style::Dark;
			}
			if (ImGui::Selectable("Light", &is_selected))
			{
				style = ImGuiLayer::Style::Light;
			}

			if (is_selected)
			{
				mParent->Get<FLSys>()->gui->setColors(style, 1);
			}
			ImGui::EndCombo();

		}

		ImGui::Checkbox("Show Grid In Editor: ", &FLEngine::Instance().Get<FLOptions>()->grid);

		ImGui::End();
	}
}

void ImGuiPannel::autoSave()
{
	if (FLEngine::Instance().Get<FLOptions>()->autoSave)
	{
		autoSaveT += Time::EditorDt();


		if (autoSaveT >= FLEngine::Instance().Get<FLOptions>()->saveTime)
		{
			autoSaveT = 0;

			for (auto& scene : FLEngine::Instance().Get<FLSceneManager>()->layerList)
			{
				scene->SceneSerialize();
			}
		}

		FLEngine::Instance().Get<FLSceneManager>()->SerializePaths();
	}
}



void ImGuiPannel::setButtonColor(ImVec4 color)
{
	ImVec4 hoverColor({ color.x + 0.1f, color.y + 0.1f,color.z + 0.05f, color.w + 0 });
	ImVec4 activeColor({ color.x + 0.0f, color.y + 0.0f,color.z + 0.0f, color.w + 0 });

	ImGui::PushStyleColor(ImGuiCol_Button, color);
	ImGui::PushStyleColor(ImGuiCol_ButtonHovered, hoverColor);
	ImGui::PushStyleColor(ImGuiCol_ButtonActive, activeColor);
}

void ImGuiPannel::resetButtonColor()
{
	ImGui::PopStyleColor(3);
}

const ImGuiPayload* BeginDrapDropTargetWindow(const char* payload_type)
{
	using namespace ImGui;
	ImRect inner_rect = GetCurrentWindow()->InnerRect;
	if (BeginDragDropTargetCustom(inner_rect, GetID("##WindowBgArea")))
		if (const ImGuiPayload* payload = AcceptDragDropPayload(payload_type, ImGuiDragDropFlags_AcceptBeforeDelivery | ImGuiDragDropFlags_AcceptNoDrawDefaultRect))
		{
			if (payload->IsPreview())
			{
				ImDrawList* draw_list = GetForegroundDrawList();
				draw_list->AddRectFilled(inner_rect.Min, inner_rect.Max, GetColorU32(ImGuiCol_DragDropTarget, 0.05f));
				draw_list->AddRect(inner_rect.Min, inner_rect.Max, GetColorU32(ImGuiCol_DragDropTarget), 0.0f, 0, 2.0f);
			}
			if (payload->IsDelivery())
				return payload;
			EndDragDropTarget();
		}
	return nullptr;
}
