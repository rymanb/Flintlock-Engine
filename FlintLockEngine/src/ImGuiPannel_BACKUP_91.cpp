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
#include "EntityFactory.h"
#include <filesystem>
#include "ECSArchetype.h"
#include "Owner.h"
#include "Children.h"
#include "Animation.h"
#include "Tilemap.h"
#include "ShieldPool.h"
#include "HealthPool.h"
#include "AmmoPool.h"
#include "Tag.h"
#include <ImGui/imgui_internal.h>


ContentBrowserPannel* contentBrowser; // file hierarchy 

static void resetButtonColor(); // resets button collor
static void setButtonColor(ImVec4 color); // set button color for every button after until reset

static bool click; // for draging objects
static glm::vec2 clickPos = {0, 0}; // ancor point for draging objects

glm::vec2 zoomBase(0.8f, 0.8f);
double zoom = 0;
static bool hovered = false;

static bool showHidden = false;

void scroll_callback(GLFWwindow* window, double xoffset, double yoffset)
{
	if (hovered)
	{
		float floor = -0.7f;
		float roof = 1.0f;
		if (zoom >= floor && zoom <= roof)
			zoom -= yoffset / 7.0f;
		if (zoom <= floor)
			zoom = floor;
		if (zoom >= roof)
			zoom = roof;
	}
}

// set up the pannel
ImGuiPannel::ImGuiPannel(unsigned fb) : mParent(0), cfb(fb), tex(), object(), editorCam(0)
{
	contentBrowser = new ContentBrowserPannel();
}

void ImGuiPannel::Init(IEngine* engine)
{
	glfwSetScrollCallback(glfwGetCurrentContext(), scroll_callback);

	// make sure time is frozen 
	mParent = engine;
	mInternalECS = new ECS();
	Time::Freeze();

}

void ImGuiPannel::Pannel()
{
	// draw the engine console
	drawConsole();

	// draw scene pannel
	SceneHierarchy();

	// draw object List
	ObjectList();

	// render file hierarchy
	contentBrowser->Render();

	// draw Scene view
	SceneView();

	ArchetypeEditor();

}

void ImGuiPannel::drawConsole()
{
	ImGui::Begin("Console");

	// display compile info
	ImGui::TextWrapped(consoleOut.c_str());
	buffer.str(std::string());
	buffer.clear();

	ImGui::End();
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

void ImGuiPannel::SceneHierarchy()
{
	if (ImGui::Begin("Scene Hierarchy"))
	{
		std::vector<Scene*> sceneList = mParent->Get<FLSceneManager>()->sceneList;

		// draw scene tree for each scene
		for (int i = 0; i < sceneList.size(); ++i)
		{
			auto* scene = sceneList[i];
			drawSceneTree(scene);
		}

		ImGui::Separator();

		// show current scene
		if (currentScene != "")
		{

			// enable/disable scene
			ImGui::Checkbox("Active: ", &sceneActive);

			// renam scene box
			ImGui::Text("Rename Scene: "); ImGui::SameLine(); ImGui::InputText("##scenenamebox", &sceneRename);
			Scene* scene = mParent->Get<FLSceneManager>()->GetScene(currentScene);
			scene->active = sceneActive;
			// protect againt no name
			if (sceneRename != "")
			{
				scene->AddName(sceneRename);
				currentScene = sceneRename;
			}

			ImGui::Separator();
			// save scene
			if (ImGui::Button("Save"))
			{
				mParent->Get<FLSys>()->gui->SaveScene(currentScene);
			}
			ImGui::SameLine();

		}

		if (ImGui::Button("New Scene"))
		{
			mParent->Get<FLSys>()->gui->NewScene();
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
				mParent->Get<FLSceneManager>()->AddScene(newScene);
			}
			else
			{
				MessageBoxA(NULL, "The file type you submitted was not a .fls\nPlease try again", "File Type", NULL);
			}


			ImGui::EndDragDropTarget();
		}
	}
	ImGui::End();
}

void ImGuiPannel::ObjectList()
{
	if (ImGui::Begin("Object List"))
	{
		// make sure scene is selected
		if (currentScene == "")
		{
			ImGui::Text("No Scene Selected");
		}
		else
		{
			ECS* ecs = mParent->Get<FLSceneManager>()->GetScene(currentScene)->mInternalECS;

			std::unordered_map< EntityID, EntityComponents> list = ecs->mEntityManager.mInternalEntities;

			if (!list.empty())
			{
				// draw object tree for every object
				for (auto i : list)
				{
					auto id = i.first;

					drawObjectTree(id);
				}
			}

			ImGui::Separator();

			// create new entity
			if (ImGui::Button("Create New Object"))
			{
				Entity newObj = CreateEntity(ecs, "newobject");
				ecs->mEntityManager.Add(newObj.ID(), newObj.Name(), "");
			}

			ImGui::SameLine();
			ImGui::Checkbox("Show Hidden", &showHidden);



			// allow droping scenes in scene view
			if (const ImGuiPayload* payload = BeginDrapDropTargetWindow("Content_Browser_Item"))
			{

				const char* mPath = (const char*)payload->Data;

				std::string tempPath(mPath);
				std::filesystem::path pathF(tempPath);
				if (pathF.extension() == ".json")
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
							ecs->ParentScene()->ReadObject(doc, ecs->mParentScene->mInternalECS, ecs->mParentScene->mArchetypeECS, defName);
						}
					}

					file.Close();
				}
				else
				{
					MessageBoxA(NULL, "The file type you submitted was not a .json object\nPlease try again", "File Type", NULL);
				}



				ImGui::EndDragDropTarget();
			}

			ImGui::End();

			// component tab
			ImGui::Begin("Components");
			// make sure object is selected
			if (!object)
			{
				ImGui::Text("No Object Selected");
			}
			else
			{
				// display name and update if changed
				name = ecs->mEntityManager.Names(object);
				ImGui::Text("Object Name: "); ImGui::SameLine(); ImGui::InputText("##name", &name);
				if (name == "")
				{
					name = "none";
				}
				ecs->mEntityManager.UpdateName(object, name);
				ImGui::Separator();

				// draw all components
				drawComponentTree();

				// add components to selected object
				ImVec2 buttonSize({ 0.75f * ImGui::GetWindowSize().x, 30 });
				ImGui::SetCursorPosX((ImGui::GetWindowSize().x / 2) - (buttonSize.x / 2));
				if (ImGui::Button("Add Component", buttonSize))
				{
					ImGui::OpenPopup("AddComponent");
				}
				// add options
				if (ImGui::BeginPopup("AddComponent"))
				{
					// list of compoents avalible to add
					if (!ecs->HasComponent<Transform>(object))
						DisplayAddComponentEntry<Transform>("Transform", ecs, object);
					if (!ecs->HasComponent<Physics>(object))
						DisplayAddComponentEntry<Physics>("Physics", ecs, object);
					if (!ecs->HasComponent<Sprite>(object))
						DisplayAddComponentEntry<Sprite>("Sprite", ecs, object);
					if (!ecs->HasComponent<Animation>(object))
						DisplayAddComponentEntry<Animation>("Animation", ecs, object);
					if (!ecs->HasComponent<Script>(object))
						DisplayAddComponentEntry<Script>("Script", ecs, object);

					ImGui::EndPopup();
				}
			}


		}
	}
	ImGui::End();
}

void ImGuiPannel::SceneView()
{

	bool compiling = false;
	bool isOpen = true;

	// start scene view
	ImGui::Begin("Sceneview", &isOpen, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoScrollWithMouse | ImGuiWindowFlags_NoScrollbar);
	// if scene is selected

	// update editor camera
	controlCamera();

	if (currentScene != "")
	{
		// check if any script is compiling to block play
		auto ecs = mParent->Get<FLSceneManager>()->GetScene(currentScene)->mInternalECS;
		for (auto ent : mParent->Get<FLSceneManager>()->GetScene(currentScene)->mInternalECS->mEntityManager.mInternalEntities)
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

	// play button
	if (Time::IsFrozen() && !compiling)
	{
		setButtonColor({ .1f, .5f, .1f, 1 });
	}
	if (ImGui::Button("Play") && Time::IsFrozen() && !compiling)
	{
		if (Time::IsFrozen())
		{
			resetButtonColor();
		}

		FLSceneManager* manager = mParent->Get<FLSceneManager>();

		// start game
		Time::Unfreeze();
		// serialize scene temporarily so not reloading base scene data
		for (int i = 0; i < manager->sceneList.size(); ++i)
		{
			if (manager->sceneList[i]->active)
			{
				for (auto& ent : manager->sceneList[i]->mInternalECS->mEntityManager.mInternalEntities)
				{
					//manager->sceneList[i]->SceneSerialize(true);
				}
			}
		}
	}
	if (Time::IsFrozen() && !compiling)
	{
		resetButtonColor();

	}

	ImGui::SameLine();

	// stop game
	if (!Time::IsFrozen() && !compiling)
	{
		setButtonColor({ .9f, .1f, .1f, 1 });
	}
	if ((ImGui::Button("Stop") || Input::KeyDown(GLFW_KEY_ESCAPE)) && !Time::IsFrozen() && !compiling )
	{
		if (!Time::IsFrozen())
		{
			resetButtonColor();
		}
		stop();

	}
	if (!Time::IsFrozen() && !compiling)
	{
		resetButtonColor();
	}

	bool& fs = mParent->Get<FLSys>()->gui->fs;
	bool orig = fs;

	if (fs)
	{
		setButtonColor({ 0,0,.5f, 1 });
	}
	ImGui::SameLine();
	if (ImGui::Button("Fullscreen"))
	{
		fs = !fs;
	}
	if (orig)
	{
		resetButtonColor();
	}


	// scene view dimensions
	glm::vec2 winDims = ((ImGui::GetWindowSize().y / 9) > (ImGui::GetWindowSize().x / 16)) ? glm::vec2{ ImGui::GetWindowSize().x, (ImGui::GetWindowSize().x / 16) * 9 } : glm::vec2{ (ImGui::GetWindowSize().y / 9) * 16 - 40, ImGui::GetWindowSize().y - 40 };

	// calculate size to display
	FLSys* sys = mParent->Get<FLSys>();
	sys->gui->x = winDims.x;
	sys->gui->y = winDims.y;
	ImVec2 cursorPos = ImGui::GetCursorScreenPos();
	sys->gui->xPos = cursorPos.x + (sys->gui->x / 2);
	sys->gui->yPos = cursorPos.y + (sys->gui->y / 2);

	// display scene
	ImGui::Image((void*)(uint64_t)cfb, ImVec2{ winDims.x, winDims.y }, { 0, 1 }, { 1, 0 });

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
				mParent->Get<FLSceneManager>()->AddScene(newScene);
			}
			else
			{
				MessageBoxA(NULL, "The file type you submitted was not a .fls\nPlease try again", "File Type", NULL);
			}

		}

		ImGui::EndDragDropTarget();
	}

	ImGui::End();
}

void ImGuiPannel::stop()
{
	FLSceneManager* manager = mParent->Get<FLSceneManager>();

	// stop game
	Time::Freeze();


	std::vector <std::string> scNames;
	std::vector <bool> scActive;
	// detatch all scripts
	for (int i = 0; i < manager->sceneList.size(); ++i)
	{
		if (manager->sceneList[i]->active == true)
		{
			for (auto& ent : manager->sceneList[i]->mInternalECS->mEntityManager.mInternalEntities)
			{
				if (manager->sceneList[i]->mInternalECS->HasComponent<Script>(ent.first))
				{
					manager->sceneList[i]->mInternalECS->GetComponentFrommanager<Script>(ent.first).Detatch();
				}
			}

			// free the scenes
			scNames.push_back(manager->sceneList[i]->name);
			scActive.push_back(manager->sceneList[i]->active);
			delete manager->sceneList[i];
			manager->sceneList[i] = new Scene();
			manager->sceneList[i]->name = scNames[i];
		}
	}

	// detatch all scripts
	for (int i = 0; i < manager->sceneList.size(); ++i)
	{
		if (scActive[i] == true)
		{

			// deserialize from temp file
			manager->sceneList[i]->SceneDeserialize(scNames[i], false);

			// init cameras
			FLEngine::Instance().Get<FLCameraController>()->InitCameras();
			editorCam = FLEngine::Instance().Get<FLCameraController>()->GetCamera("editor");
		}
	}
}

void ImGuiPannel::drawSceneTree(Scene* scene)
{
	// set font to bold
	FLSceneManager* manager = mParent->Get<FLSceneManager>();
	ImGuiIO& io = ImGui::GetIO();
	auto boldFont = io.Fonts->Fonts[0];


	ImGuiTreeNodeFlags flags = ((currentScene == scene->GetName()) ? ImGuiTreeNodeFlags_Selected : 0) | ImGuiTreeNodeFlags_OpenOnArrow;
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

		currentScene = scene->GetName();
		sceneRename = currentScene;
		sceneActive = scene->active;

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


	if (scene->GetName() == currentScene)
	{
		ImGui::SameLine(contentRegion.x - (lineHeight * 3) * 0.53f);

		// move up list
		if (ImGui::Button("^", ImVec2{ lineHeight, lineHeight }))
		{
			manager->moveUp(scene->GetName());
		}

		ImGui::SameLine(contentRegion.x - lineHeight * 0.53f);

		// move scene down list
		if (ImGui::Button("v", ImVec2{ lineHeight, lineHeight }))
		{
			manager->moveDown(scene->GetName());
		}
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
		std::vector<Scene*>::iterator  itr = manager->sceneList.begin();
		for (auto* scenel : manager->sceneList)
		{
			if (scenel->name == scene->GetName())
			{
				break;
			}

			itr++;
		}

		// detatch scripts
		for (auto ent : scene->mInternalECS->EManager().mInternalEntities)
		{
			if (scene->mInternalECS->HasComponent<Script>(ent.first))
			{
				scene->mInternalECS->GetComponentFrommanager<Script>(ent.first).Detatch();
			}
		}

		// delete it
		delete scene;
		manager->sceneList.erase(itr);
	}
}

void ImGuiPannel::drawComponentTree(ECS* opt, std::string obj)
{
	// flags and setup
	
	ECS* ecs;
	std::vector<ComponentPtr> components;
	if (opt)
	{
		ecs = opt;
		components = ecs->GetAnEntitiesComponents(ecs->EManager().GetIDByName(obj));
	}
	else
	{
		ecs = mParent->Get<FLSceneManager>()->GetScene(currentScene)->mInternalECS;
		components = ecs->GetAnEntitiesComponents(object);
	}

	ImGuiTreeNodeFlags flags = ImGuiTreeNodeFlags_DefaultOpen | ImGuiTreeNodeFlags_Framed | ImGuiTreeNodeFlags_AllowItemOverlap | ImGuiTreeNodeFlags_OpenOnArrow | ImGuiTreeNodeFlags_FramePadding;
	flags |= ImGuiTreeNodeFlags_OpenOnDoubleClick;
	flags |= ImGuiTreeNodeFlags_SpanAvailWidth;
	ImGuiIO& io = ImGui::GetIO();
	auto boldFont = io.Fonts->Fonts[0];
	boldFont->FontSize = 17.0f;

	// go through each component in selected enetity
	for (auto* component : components)
	{
		ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2{ 4,4 });
		ImGui::PushFont(boldFont);
		float lineHeight = ImGui::GetFontSize() + ImGui::GetStyle().FramePadding.y * 2.0f;
		ImVec2 contentRegion = ImGui::GetContentRegionAvail();
		ImGui::Separator();

		// check if component is opened and component name
		bool opened = ImGui::TreeNodeEx(component->Name().c_str(), flags);

		ImGui::PopStyleVar();
		ImGui::SameLine(contentRegion.x - lineHeight * 0.53f);

		setButtonColor(ImVec4{ 0.5f,0,0,1.0f });
		ImGui::PopFont();
		// delete button
		if (ImGui::Button("X", ImVec2{ lineHeight, lineHeight }))
		{
			removeComponent(component->ID(), component->Name(), ecs);
			component = NULL;

		}
		resetButtonColor();

		// open or not arrow
		if (ImGui::IsItemClicked())
		{
			opened = true;
		}

		// delete component
		bool isDeleted = false;
		if (ImGui::BeginPopupContextItem())
		{

			if (ImGui::MenuItem("Delete Component"))
				isDeleted = true;
			ImGui::EndPopup();

		}

		// show component info
		if (opened)
		{
			if (component)
			{
				EntityID objID;
				if (obj != "")
				{
					objID = ecs->EManager().GetIDByName(obj);
				}
				else
				{
					objID = object;
				}
				
				if (component->Name() == "Transform")
					viewTransform(ecs, objID);
				if (component->Name() == "Physics")
					viewPhysics(ecs, objID);
				if (component->Name() == "Sprite")
					viewSprite(ecs, objID);
				if (component->Name() == "Script")
					viewScript(ecs, objID);
				if (component->Name() == "Tilemap")
<<<<<<< HEAD
					viewTilemap();
				if (component->Name() == "Collider")
					viewCollider();
=======
					viewTilemap(ecs, objID);
>>>>>>> 7129a01 (ArchetypeEditor)

				if (component->Name() == "Tag")
					viewTag(ecs, objID);
				if (component->Name() == "HealthPool" ||
					component->Name() == "ShieldPool" ||
					component->Name() == "AmmoPool")
					viewPool(component->Name(), ecs, objID);

			}

			ImGui::TreePop();
		}

		// delete component from ecs
		if (isDeleted && component)
		{
			removeComponent(component->ID(), component->Name());
		}
	}
	boldFont->FontSize = 20.0f;
}

void ImGuiPannel::drawObjectTree(EntityID obj)
{
	// flags
	ImGuiTreeNodeFlags flags = ((object == obj) ? ImGuiTreeNodeFlags_Selected : 0) | ImGuiTreeNodeFlags_OpenOnArrow;
	flags |= ImGuiTreeNodeFlags_SpanAvailWidth;
	ECS* ecs = mParent->Get<FLSceneManager>()->GetScene(currentScene)->mInternalECS;

	// display objects if not a child
	if (!ecs->HasComponent<Owner>(obj) && (!ecs->HasComponent<Tag>(obj) || ( showHidden || !ecs->GetComponentFrommanager<Tag>(obj).HasTag("Hide"))))
	{
		// select object
		bool opened = ImGui::TreeNodeEx(ecs->mEntityManager.Names(obj).c_str(), flags);
		if (ImGui::IsItemClicked())
		{
			object = obj;
		}

		// delete object
		bool isDeleted = false;
		if (ImGui::BeginPopupContextItem())
		{

			if (ImGui::MenuItem("Delete Object"))
				isDeleted = true;

			// create child on object
			if (ecs->HasComponent<Children>(obj))
			{
				Children& childComponent = ecs->GetComponentFrommanager<Children>(obj);
				if (ImGui::MenuItem("Add Child"))
				{
					Entity newObj = CreateEntity(ecs, "newobject");

					// make this obj owner
					ecs->mEntityManager.Add(newObj.ID(), newObj.Name(), "Owner");
					Owner& owner = ecs->AddComponentTomanager<Owner>(newObj.ID());
					owner.OwnerID(obj);

					childComponent.mChildrenID.push_back(newObj.ID());
				}
			}
			
			if (ImGui::MenuItem("Hide"))
			{
				Tag* tagS;
				if (ecs->HasComponent<Tag>(obj))
				{
					tagS = &ecs->GetComponentFrommanager<Tag>(obj);
				}
				else
				{
					ecs->AddComponentTomanager<Tag>(obj);
					ecs->mEntityManager.Add(obj, Tag::TypeName());
					tagS = &ecs->GetComponentFrommanager<Tag>(obj);
				}

				if (!tagS->HasTag("Hide"))
				{
					tagS->AddSecondaryTag("Hide");
				}
				else
				{
					tagS->RemoveTag("Hide");
				}
			}

			ImGui::EndPopup();

		}

		// show children
		if (opened)
		{
			ImGuiTreeNodeFlags flags = ImGuiTreeNodeFlags_OpenOnArrow;
			if (ecs->HasComponent<Children>(obj))
			{
				Children childComponent = ecs->GetComponentFrommanager<Children>(obj);

				// display each child
				for (auto child : childComponent.mChildrenID)
				{
					bool opened = ImGui::TreeNodeEx(ecs->mEntityManager.Names(child).c_str(), flags);
					if (opened)
					{
						ImGui::TreePop();
						
					}

					// select child
					if (ImGui::IsItemClicked())
					{
						object = child;
					}

					// delete child
					bool isDeleted = false;
					if (ImGui::BeginPopupContextItem())
					{

						if (ImGui::MenuItem("Delete Object"))
							isDeleted = true;
						ImGui::EndPopup();

					}
					if (isDeleted)
					{
						ecs->DestroyEntity(child);
						object = 0;
					}
					
				}
			}
			ImGui::TreePop();
		}

		// delete entity
		if (isDeleted)
		{
			ecs->DestroyEntity(obj);
			object = 0;
		}
	}
}

void ImGuiPannel::removeComponent(EntityID typeId, const std::string& components, ECS* opt)
{
	ECS* ecs;
	if (opt)
	{
		ecs = opt;
	}
	else
	{
		ecs = mParent->Get<FLSceneManager>()->GetScene(currentScene)->mInternalECS;
	}
	std::vector<ComponentPtr> list = ecs->GetAnEntitiesComponents(object);

	// go through components
	for (auto* component : list)
	{
		if (component->Name() == components)
		{
			// remove component
			auto pos = find(list.begin(), list.end(), component);
			if (pos != list.end())
			{
				INT64 index = pos - list.begin();
				list.erase(list.begin() + index);
				break;
			}
		}
	}

	// remove from ecs
	ecs->RemoveComponentFrommanager(typeId, components);
}

void ImGuiPannel::viewTransform(ECS* ecs, EntityID obj)
{

	// make sure transform exists
	if (obj && ecs->HasComponent<Transform>(obj))
	{
		Transform* trans = &ecs->GetComponentFrommanager<Transform>(obj);
		ImGui::PushItemWidth(100);

		// translation info
		const vector2D* pos = &trans->Translation();
		x = pos->_x; y = pos->_y;
		ImGui::Text("Position\t"); ImGui::SameLine(); ImGui::Text("X"); ImGui::SameLine(); ImGui::DragFloat("##posx", &x);
		ImGui::SameLine(); ImGui::Text("Y"); ImGui::SameLine(); ImGui::DragFloat("##posy", &y);
		vector2D newPos(x, y);
		trans->Translation() = newPos;

		// scale info
		const vector2D* scale = &trans->Scale();
		scaleX = scale->_x; scaleY = scale->_y;
		ImGui::Text("Scale\t\t\t"); ImGui::SameLine(); ImGui::Text("X"); ImGui::SameLine(); ImGui::DragFloat("##scalex", &scaleX);
		ImGui::SameLine(); ImGui::Text("Y"); ImGui::SameLine(); ImGui::DragFloat("##scaley", &scaleY);
		vector2D newScale(scaleX, scaleY);
		trans->Scale() = newScale;

		// rotation info
		rotation = trans->Rotation();
		ImGui::Text("Rotation\t\t  "); ImGui::SameLine(); ImGui::DragFloat("degrees", &rotation);
		trans->Rotation() = rotation;
		ImGui::Separator();
	}
}

void ImGuiPannel::viewPhysics(ECS* ecs, EntityID obj)
{

	// make sure exists
	if (obj && ecs->HasComponent<Physics>(obj))
	{
		Physics* physics = &ecs->GetComponentFrommanager<Physics>(obj);
		ImGui::PushItemWidth(100);

		// accel info
		const vector2D* accel = &physics->Acceleration();
		x = accel->_x; y = accel->_y;
		ImGui::Text("Acceleration\t"); ImGui::SameLine(); ImGui::Text("X"); ImGui::SameLine(); ImGui::DragFloat("##accelx", &x);
		ImGui::SameLine(); ImGui::Text("Y"); ImGui::SameLine(); ImGui::DragFloat("##accely", &y);
		vector2D newAccel(x, y);
		physics->Acceleration() = newAccel;

		// vel info
		const vector2D* vel = &physics->Velocity();
		velX = vel->_x; velY = vel->_y;
		ImGui::Text("Velocity\t\t\t"); ImGui::SameLine(); ImGui::Text("X"); ImGui::SameLine(); ImGui::DragFloat("##velx", &velX);
		ImGui::SameLine(); ImGui::Text("Y"); ImGui::SameLine(); ImGui::DragFloat("##vely", &velY);
		vector2D newVel(velX, velY);
		physics->Velocity() = newVel;

		// angVel info
		angularVel = physics->RotationalVelocity();
		ImGui::Text("Angular Velocity\t\t  "); ImGui::SameLine(); ImGui::DragFloat("degrees", &angularVel);
		physics->RotationalVelocity() = angularVel;
		ImGui::Separator();
	}
}

void ImGuiPannel::viewScript(ECS* ecs, EntityID obj)
{

	// make sure exists
	if (obj && ecs->HasComponent<Script>(obj))
	{
		Script* script = &ecs->GetComponentFrommanager<Script>(obj);
		ImGui::PushItemWidth(100);

		// filename of script
		std::string namel = script->fileName();

		// show in box
		ImGui::Text("File: "); ImGui::SameLine();
		if (namel != "")
		{
			if (ImGui::Button(namel.c_str(), ImVec2(250, 25)))
			{
				std::string fullN = "./Data/Scripts/" +  namel + ".cpp";
				std::string fileP = std::filesystem::absolute(fullN.c_str()).string();
				ShellExecuteA(0, 0, fileP.c_str(), 0, 0, SW_SHOW);
			}
			ImGui::SameLine();
			
		}
		else
		{
			// drag and drop script
			ImGui::Button("Drop File", ImVec2(250, 25));
			ImGui::SameLine();

		}
		if (ImGui::BeginDragDropTarget())
		{
			if (const ImGuiPayload* payload = ImGui::AcceptDragDropPayload("Content_Browser_Item"))
			{
				const char* mPath = (const char*)payload->Data;

				std::string tempPath(mPath);
				std::filesystem::path pathF(tempPath);
				if (pathF.extension() == ".cpp")
				{
					std::string newScript = pathF.filename().replace_extension().string();
					if (newScript != namel)
					{
						script->Detatch();
						script->ints.clear();
						script->CompileAndLink(newScript);
					}
				}
				else
				{
					MessageBoxA(NULL, "The file type you submitted was not a .cpp\nPlease try again", "File Type", NULL);
				}

			}

			ImGui::EndDragDropTarget();
		}
		ImGui::Text(".cpp");
		ImGui::Text("\t\t\t\t\t"); ImGui::SameLine();
	
		// remove button
		setButtonColor({ 0.8f,.1f,.1f,1 });
		if (ImGui::Button("Remove", ImVec2(100, 30)))
		{
			script->Detatch();
			script->ints.clear();

		}
		resetButtonColor();
		ImGui::SameLine();

		// recompile button
		setButtonColor({ 0.1f,.1f,.8f,1 });
		if (!script->compiling && ImGui::Button("Recompile", ImVec2(100, 30)))
		{
			consoleOut = ""; // reset output
			std::string namel = script->fileName();
			// detatch all scripts with same name and recompile
			for (auto* scene : mParent->Get<FLSceneManager>()->sceneList)
			{

				for (auto ent : scene->mInternalECS->EManager().mInternalEntities)
				{

					if (scene->mInternalECS->HasComponent<Script>(ent.first))
					{
						Script& scr = scene->mInternalECS->GetComponentFrommanager<Script>(ent.first);
						if (scr.fileName() == namel)
						{
							scr.fail = false;
							scr.Detatch();
							scr.compile(namel);
							scr.compiling = true;
						}
					}
				}


			}
		}
		resetButtonColor();
		ImGui::Text("");

		// set output when done
		if (!script->compiling && script->output != "")
		{
			consoleOut += script->output;
			script->output = "";
		}

		// if failed let user know
		if (script->fail)
		{
			ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 0.0f, 0.2f, 1));
			ImGui::Text("Failed to compile/link, manual recompilation required");
			ImGui::Text("Check Console tab for more information");
			ImGui::PopStyleColor();
		}

		// if out of date let user know
		if (script->getLibTime() > script->getCompileTime())
		{
			ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 0.8f, 0.0f, 1));
			ImGui::Text("Scripts Library is out of date, recompilation optional");
			ImGui::PopStyleColor();
		}

		// display static var contents
		for (auto& var : script->ints)
		{
			ImGui::Text(var.first.c_str());
			ImGui::SameLine();
			std::string tag = "##var" + var.first;
			ImGui::InputFloat(tag.c_str(), &var.second);
		}

		ImGui::Separator();
	}
}

void ImGuiPannel::viewSprite(ECS* ecs, EntityID obj)
{

	// make sure exists
	if (obj && ecs->HasComponent<Sprite>(obj))
	{
		Sprite* sprite = &ecs->GetComponentFrommanager<Sprite>(obj);
		ImGui::PushItemWidth(100);

		// alpha info
		alpha = sprite->Alpha();
		ImGui::Text("Alpha\t"); ImGui::SameLine(); ImGui::DragFloat("##alpha", &alpha);
		sprite->Alpha() = alpha;
		
		// frame index
		frameIndex = sprite->FrameIndex();
		ImGui::Text("Frame Index\t"); ImGui::SameLine(); ImGui::InputInt("##frameIndex", &frameIndex);
		sprite->FrameIndex() = frameIndex;

		// make sure source exists, crashes otherwise needs better fix
		SpriteSource* source = sprite->GetSpriteSource();
		if (source == NULL)
		{
			source = new SpriteSource();
			sprite->GetSpriteSource() = source;
		}

		// show texture or button for drag and drop
		tex = source->GetTexture();
		if (tex != NULL)
		{	

			ImGui::Text("Texture\t"); ImGui::SameLine(); ImGui::Image((void*)(__int64)tex->getID(), ImVec2(100, 100), { 0, 1 }, { 1, 0 });

		}
		else
		{
			ImGui::Button("Drop texture", ImVec2(100, 100));
		}
		if (ImGui::BeginDragDropTarget())
		{
			if (const ImGuiPayload* payload = ImGui::AcceptDragDropPayload("Content_Browser_Item"))
			{

				const char* mPath = (const char*)payload->Data;

				std::string tempPath(mPath);
				std::filesystem::path pathF(tempPath);
				if (pathF.extension() == ".png")
				{
					std::string dropName = pathF.filename().string();
					const char* itemPath = dropName.c_str();
					std::string path(itemPath);

					tex = new Texture(std::string("./Data/Textures/") + std::string(path));
				}
				else
				{
					MessageBoxA(NULL, "The file type you submitted was not a .png\nPlease try again", "File Type", NULL);
				}

			}

			ImGui::EndDragDropTarget();
		}

		// row/col info
		if (source)
		{
			row = sprite->GetSpriteSource()->GetRows();
			col = sprite->GetSpriteSource()->GetCols();
		}
		ImGui::Text("Rows\t"); ImGui::SameLine(); ImGui::InputInt("##rows", &row);
		ImGui::Text("Cols\t"); ImGui::SameLine(); ImGui::InputInt("##cols", &col);

		// reload source when new texrture added
		if ( source && (tex != source->GetTexture() || row != source->GetRows() || col != source->GetCols()))
		{
			delete sprite->GetSpriteSource();

			SpriteSource* newSource = new SpriteSource(col, row, tex);
			sprite->GetSpriteSource() = newSource;
		}

		ImGui::Separator();
	}
}

void ImGuiPannel::viewTilemap(ECS* ecs, EntityID obj)
{

	// make sure exists
	if (obj && ecs->HasComponent<Tilemap>(obj))
	{
		Tilemap* tm = &ecs->GetComponentFrommanager<Tilemap>(obj);
		ImGui::PushItemWidth(100);

		ImGui::Text("Tileset:"); ImGui::SameLine();
		if (tm->getFilePath() != "")
		{
			ImGui::Button(tm->getFilePath().c_str(), ImVec2(250, 25));
		}
		else
		{
			// drag and drop script
			ImGui::Button("Drop tmx", ImVec2(250, 25));

		}
		if (ImGui::BeginDragDropTarget())
		{
			if (const ImGuiPayload* payload = ImGui::AcceptDragDropPayload("Content_Browser_Item"))
			{
				const char* mPath = (const char*)payload->Data;

				std::string tempPath(mPath);
				std::filesystem::path pathF(tempPath);
				if (pathF.extension() == ".tmj")
				{
					Stream file("./Data/Tilemaps/" + pathF.string());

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
							tm->Read(doc);
							tm->mFilepath = "./Data/Tilemaps/" + pathF.string();

							file.Close();
						}
					}


				}
				else
				{
					MessageBoxA(NULL, "The file type you submitted was not a .tmj\nPlease try again", "File Type", NULL);
				}

			}
			ImGui::EndDragDropTarget();
		}

		if (ImGui::Button("Open Editor", ImVec2(100, 30)))
		{
			if (tm->mFilepath.c_str())
			{
				std::string fileP = std::filesystem::absolute(std::filesystem::path(tm->mFilepath).replace_extension(".tmx")).string();
				HINSTANCE res = ShellExecuteA(0, 0, fileP.c_str(), 0, 0, SW_SHOW);
				if ((INT_PTR)res <= 32)
				{
					MessageBox(NULL, L"Failed to launch Tiled. Try make sure you have it downloaded.", L"Failed to Launch", MB_ICONERROR | MB_OK);
				}
			}
		}

		// temporary idk if it works or caused mem leaks
		if (ImGui::Button("Reload map", ImVec2(100, 30)))
		{
			Stream file(tm->mFilepath);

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
					tm->Read(doc);
					file.Close();
				}
			}
		}
		ImGui::Separator();
	}
	

}

void ImGuiPannel::viewTag(ECS* ecs, EntityID obj)
{

	if (obj && ecs->HasComponent<Tag>(obj))
	{
		Tag* eTag = &ecs->GetComponentFrommanager<Tag>(obj);
		ImGui::PushItemWidth(100);

		std::string& str = eTag->ETag();
		ImGui::Text("Primary: "); ImGui::SameLine();
		ImGui::InputText("##tagP", &str);

		ImGui::Text("Secondary: ");
		std::vector<std::string>& otherTags = eTag->GetSecondaryTags();
		for (int i = 0; i < otherTags.size(); ++i)
		{
			std::string& tagS = otherTags[i];
			std::string id = "##tag" + std::to_string(i);
			ImGui::InputText(id.c_str(), &tagS);
		}

		if (ImGui::Button("New Tag", { 100,30 }))
		{
			otherTags.push_back("None");
		}

		ImGui::Separator();
	}
}

void ImGuiPannel::ArchetypeEditor()
{
	std::string winName = "Archetype Editor###Arch";
	if (pathE != "")
	{
		winName = {"Archetype Editor - " + pathE + "###Arch"};
	}
	ImGui::Begin(winName.c_str());
	if (const ImGuiPayload* payload = BeginDrapDropTargetWindow("Content_Browser_Item"))
	{

		EntityID orig = mInternalECS->EManager().GetIDByName(std::filesystem::path(pathE).replace_extension().string());
		const char* mPath = (const char*)payload->Data;

		std::string tempPath(mPath);

		std::filesystem::path pathF(tempPath);
		if (pathF.extension() == ".json")
		{
			pathE = pathF.filename().string();
			// Create path to file
			std::string path = std::string("./Data/Objects/") + pathE;


			// Open file
			Stream file;
			file.Open(path);

			// Open it as a Json document
			rapidjson::Document doc;
			rapidjson::IStreamWrapper is(*file.File());

			// Parse it into Document
			doc.ParseStream(is);

			// Make sure file is open
			if (file.File()->is_open())
			{
				// And no parse errors && it is a gameobject file
				if (!doc.HasParseError() && doc.HasMember("components"))
				{
					if (orig != 0)
					{
						mInternalECS->EManager().Destroy(orig);
					}
					Entity newObj = CreateEntity(mInternalECS, std::filesystem::path(pathE).replace_extension().string());
					rapidjson::Value& list = doc["components"];
					// Read it into object
					mInternalECS->Read(&newObj, list);
					mInternalECS->mEntityManager.Add(newObj.ID(), newObj.Name(), "");

				}
			}

		}
		else
		{
			MessageBoxA(NULL, "The file type you submitted was not a .json\nPlease try again", "File Type", NULL);
		}


		ImGui::EndDragDropTarget();
	}

	if (pathE == "")
	{
		ImGui::Text("Drop object file here");

	}
	else
	{

		drawComponentTree(mInternalECS, std::filesystem::path(pathE).replace_extension().string());

		ImGui::Separator();

		if (ImGui::Button("Save", { 100, 25 }))
		{
			std::string fileP = "./Data/Objects/" + pathE;
			Stream file;
			file.OpenTruc(fileP);

			rapidjson::StringBuffer sb;
			rapidjson::PrettyWriter<rapidjson::StringBuffer> writer(sb);
			writer.StartObject();

			writer.Key("components");
			writer.StartArray();

			Writer proxy(mInternalECS, nullptr);
			EntityID id = mInternalECS->EManager().GetIDByName(std::filesystem::path(pathE).replace_extension().string());
			for (auto& idT : mInternalECS->mEntityManager.mInternalEntities)
			{
				if (id == idT.first)
				{
					proxy.WriteComponents(writer, id, idT.second);
				}
			}
			writer.EndArray();
			writer.EndObject();
			file.WriteToken(sb.GetString());
			file.Close();

		}
	}
	ImGui::End();
}

void ImGuiPannel::viewPool(std::string component, ECS* ecs, EntityID obj)
{

	if (obj)
	{
		Pool* pool = NULL;
		std::string type;
		char* t;
		if (component == "HealthPool")
		{
			pool = ((Pool*)(&ecs->GetComponentFrommanager<HealthPool>(obj)));
			type = "Health:";
		}
		if (component == "AmmoPool")
		{
			pool = ((Pool*)(&ecs->GetComponentFrommanager<AmmoPool>(obj)));
			type = "Ammo:";
		}
		if (component == "ShieldPool")
		{
			pool = ((Pool*)(&ecs->GetComponentFrommanager<ShieldPool>(obj)));
			type = "Shield:";
		}

		t = const_cast<char*>(type.c_str());
		ImGui::PushItemWidth(100);

		max = pool->PoolMax();
		ImGui::Text("Max"); ImGui::SameLine(); ImGui::Text(t);
		ImGui::SameLine(); ImGui::Text(const_cast<char*>(std::to_string(max).c_str()));
		pool->PoolMax() = max;
		ImGui::Separator();

		curr = pool->PoolCurr();
		ImGui::Text("Current"); ImGui::SameLine(); ImGui::Text(t);
		ImGui::SameLine(); ImGui::Text(const_cast<char*>(std::to_string(curr).c_str()));
		ImGui::Separator();
	}
}

void ImGuiPannel::viewCollider()
{
	ECS* ecs = mParent->Get<FLSceneManager>()->GetScene(currentScene)->mInternalECS;

	if (object && ecs->HasComponent<Transform>(object))
	{
		Collider* col = &ecs->GetComponentFrommanager<Collider>(object);
		ImGui::PushItemWidth(100);



		colType = (int)col->Type();
		std::string type;
		switch (colType)
		{
		case (int)ColliderType::Circle:
			type = "Circle";
			break;
		case (int)ColliderType::Head:
			type = "Head";
			break;
		case (int)ColliderType::Hurt:
			type = "Hurt";
			break;
		case (int)ColliderType::None:
			type = "None";
			break;
		case (int)ColliderType::Point:
			type = "Point";
			break;
		case (int)ColliderType::Square:
			type = "Square";
			break;
		default:
			break;
		}
		char* c = const_cast<char*>(type.c_str());
		ImGui::Text("Type"); ImGui::SameLine(); ImGui::DragInt(c, &colType);
		col->Type() = (ColliderType)colType;
		ImGui::Separator();

		const vector2D* pos = &col->Translation();
		cPosX = pos->_x; cPosY = pos->_y;
		ImGui::Text("Position\t"); ImGui::SameLine(); ImGui::Text("X"); ImGui::SameLine(); ImGui::DragFloat("##posx", &cPosX);
		ImGui::SameLine(); ImGui::Text("Y"); ImGui::SameLine(); ImGui::DragFloat("##posy", &cPosY);
		vector2D newPos(cPosX, cPosY);
		col->Translation() = newPos;

		const vector2D* offset = &col->Offset();
		offsetX = offset->_x; y = offset->_y;
		ImGui::Text("Offset\t"); ImGui::SameLine(); ImGui::Text("X"); ImGui::SameLine(); ImGui::DragFloat("##offsetx", &offsetX);
		ImGui::SameLine(); ImGui::Text("Y"); ImGui::SameLine(); ImGui::DragFloat("##offsety", &offsetY);
		vector2D newOfst(offsetX, offsetY);
		col->Offset() = newOfst;

		const vector2D* scale = &col->Scale();
		cScaleX = scale->_x; cScaleY = scale->_y;
		ImGui::Text("Scale\t\t\t"); ImGui::SameLine(); ImGui::Text("X"); ImGui::SameLine(); ImGui::DragFloat("##scalex", &cScaleX);
		ImGui::SameLine(); ImGui::Text("Y"); ImGui::SameLine(); ImGui::DragFloat("##scaley", &cScaleY);
		vector2D newScale(cScaleX, cScaleY);
		col->Scale() = newScale;
	}
}

void ImGuiPannel::controlCamera()
{
	// get editor cam
	if (editorCam == nullptr)
	{
		editorCam = mParent->Get<FLCameraController>()->GetCamera("editor");
		editorCam->SetZoomXY(zoomBase.x, zoomBase.y);
	}
	else
	{
		glm::vec2 mouse = Input::MouseTranslation();
		FLSys* sys = mParent->Get<FLSys>();

		if (ImGui::IsWindowHovered())
		{
			hovered = true;
			editorCam->SetZoomXY(zoomBase.x + (float)zoom, zoomBase.y + (float)zoom);
			
		}
		else
		{
			hovered = false;
		}

		// move right
		if (Input::KeyDown(GLFW_KEY_D))
		{
			glm::vec3 trans = editorCam->GetTranslationVec3();
			trans.x += 200 * Time::EditorDt();
			editorCam->SetTranslationXY(trans.x, trans.y);
		}
		// move left
		if (Input::KeyDown(GLFW_KEY_A))
		{
			glm::vec3 trans = editorCam->GetTranslationVec3();
			trans.x -= 200 * Time::EditorDt();
			editorCam->SetTranslationXY(trans.x, trans.y);
		}
		// move up
		if (Input::KeyDown(GLFW_KEY_W))
		{
			glm::vec3 trans = editorCam->GetTranslationVec3();
			trans.y += 200 * Time::EditorDt();
			editorCam->SetTranslationXY(trans.x, trans.y);
		}
		// move down
		if (Input::KeyDown(GLFW_KEY_S))
		{
			glm::vec3 trans = editorCam->GetTranslationVec3();
			trans.y -= 200 * Time::EditorDt();
			editorCam->SetTranslationXY(trans.x, trans.y);
		}

		// on left mouse click set ancor
		if (!click && Input::MousePressed(1) && object)
		{
			click = true;
			clickPos = Input::Instance().MouseTranslation();
		}
		// on up reset
		else if (!Input::MousePressed(1))
		{
			click = false;
		}

		// move selected object around
		if (click)
		{
			ECS* ecs = mParent->Get<FLSceneManager>()->GetScene(currentScene)->mInternalECS;

			// make sure transform exists
			if (ecs->HasComponent<Transform>(object))
			{
				Transform& trans = ecs->GetComponentFrommanager<Transform>(object);
				vector2D& pos = trans.Translation();
				// pull towards mouse accelerated by dist from anchor
				pos._x += (Input::Instance().MouseTranslation().x - clickPos.x) * Time::EditorDt();
				pos._y += (Input::Instance().MouseTranslation().y - clickPos.y) * Time::EditorDt();

				// if children exist move them also
				if (ecs->HasComponent<Children>(object))
				{
					Children& child = ecs->GetComponentFrommanager<Children>(object);
					for (auto id: child.mChildrenID)
					{
						if (ecs->HasComponent<Transform>(id))
						{
							Transform& chilTrans = ecs->GetComponentFrommanager<Transform>(id);
							chilTrans.Translation()._x += (Input::Instance().MouseTranslation().x - clickPos.x) * Time::EditorDt();
							chilTrans.Translation()._y += (Input::Instance().MouseTranslation().y - clickPos.y) * Time::EditorDt();
						}
					}
				}
			}
		}
	}
}


void setButtonColor(ImVec4 color)
{
	ImVec4 hoverColor({ color.x + 0.1f, color.y + 0.1f,color.z + 0.05f, color.w + 0 });
	ImVec4 activeColor({ color.x + 0.0f, color.y + 0.0f,color.z + 0.0f, color.w + 0 });

	ImGui::PushStyleColor(ImGuiCol_Button, color);
	ImGui::PushStyleColor(ImGuiCol_ButtonHovered, hoverColor);
	ImGui::PushStyleColor(ImGuiCol_ButtonActive, activeColor);
}

static void resetButtonColor()
{
	ImGui::PopStyleColor(3);
}