//------------------------------------------------------------------------------
//
// File Name:	ObjectComponentPannel.cpp
// Author(s):	Ryman Barnett 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#include "stdafx.h"
#include "ObjectComponentPannel.h"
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
#include "Audio.h"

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


ObjectComponentPannel::ObjectComponentPannel(ImGuiPannel* parent)
{
	pannel = parent; view = new ComponentViews(parent);
}

void ObjectComponentPannel::BehaviourAdd(EntityID id, ECS* ecs)
{
	if (ImGui::BeginMenu("Behaviours"))
	{
		std::vector<std::string> names = FLEngine::Instance().Get<FLComponentFactory>()->GetNames();
		static ImGuiTextFilter filterBeh;


		filterBeh.Draw("##searchbarBehAdd");

		ImGui::Separator();

		std::sort(names.begin(), names.end(), ComponenentSorter());

		for (auto name : names)
		{
			if (filterBeh.PassFilter(name.c_str()))
			{
				if (name.find("Behaviour") != std::string::npos && name != "BehaviourTree")
				{
					std::string view = name;
					std::string behN = "Behaviour";
					size_t pos = name.find(behN);

					if (pos != std::string::npos)
					{
						// If found then erase it from string
						view.erase(pos, behN.length());
					}

					if (ImGui::MenuItem(view.c_str()))
					{
						struct ActionBehaviour
						{
							static void Add(EntityID id, ECS* ecs, std::string component)
							{
								Entity ent(id, ecs);
								Component& beh = FLEngine::Instance().Get<FLComponentFactory>()->Create(component, ent);
								ecs->mEntityManager.mInternalEntities[id].push_back(component);
							}

						};

						std::function<void(void)> action = std::bind(ActionBehaviour::Add, id, ecs, name);
						std::function<void(void)> undo = std::bind(&ECS::RemoveComponentFrommanager, ecs, id, name);

						ActionRecord::LogAction(action, undo, "Add Component: " + name);

						action();

					}
				}
			}
		}

		ImGui::EndMenu();
	}
}

void ObjectComponentPannel::componentDropDown(ECS* ecs, EntityID obj)
{
	//// list of compoents avalible to add
	//if (!ecs->HasComponent<Transform>(obj))
	//	DisplayAddComponentEntry<Transform>("Transform", ecs, obj);
	//if (!ecs->HasComponent<Physics>(obj))
	//	DisplayAddComponentEntry<Physics>("Physics", ecs, obj);
	//if (!ecs->HasComponent<Sprite>(obj) && ecs->HasComponent<Transform>(obj))
	//	DisplayAddComponentEntry<Sprite>("Sprite", ecs, obj);
	//if (!ecs->HasComponent<Animation>(obj) && ecs->HasComponent<Sprite>(obj))
	//	DisplayAddComponentEntry<Animation>("Animation", ecs, obj);
	//if (!ecs->HasComponent<Animator>(obj) && ecs->HasComponent<Animation>(obj))
	//	DisplayAddComponentEntry<Animator>("Animator", ecs, obj);
	//if (!ecs->HasComponent<Script>(obj))
	//	DisplayAddComponentEntry<Script>("Script", ecs, obj);
	//BehaviourAdd(obj, ecs);
	//if (!ecs->HasComponent<Tag>(obj))
	//	DisplayAddComponentEntry<Tag>("Tag", ecs, obj);
	//if (!ecs->HasComponent<Collider>(obj))
	//	DisplayAddComponentEntry<Collider>("Collider", ecs, obj);
	//if (!ecs->HasComponent<HealthPool>(obj))
	//	DisplayAddComponentEntry<HealthPool>("HealthPool", ecs, obj);
	//if (!ecs->HasComponent<ShieldPool>(obj))
	//	DisplayAddComponentEntry<ShieldPool>("ShieldPool", ecs, obj);
	//if (!ecs->HasComponent<AmmoPool>(obj))
	//	DisplayAddComponentEntry<AmmoPool>("AmmoPool", ecs, obj);
	//if (!ecs->HasComponent<Spawner>(obj))
	//	DisplayAddComponentEntry<Spawner>("Spawner", ecs, obj);
	//if (!ecs->HasComponent<CameraHandler>(obj))
	//	DisplayAddComponentEntry<CameraHandler>("CameraHandler", ecs, obj);
	//if (!ecs->HasComponent<Tilemap>(obj))
	//	DisplayAddComponentEntry<Tilemap>("Tilemap", ecs, obj);
	//if (!ecs->HasComponent<Children>(obj))
	//	DisplayAddComponentEntry<Children>("Children", ecs, obj);
	//if (!ecs->HasComponent<Audio>(obj))
	//DisplayAddComponentEntry("Audio", ecs, obj);




	std::vector<std::string> names = FLEngine::Instance().Get<FLComponentFactory>()->GetNames();

	std::sort(names.begin(), names.end(), ComponenentSorter());

	BehaviourAdd(obj, ecs);

	for (auto name : names )
	{
		if (name.find("Behaviour") == std::string::npos && name != "BehaviourTree")
		{
			IComponentManagerPtr manager = ecs->GetIComponentManager(name);

			if (manager)
			{
				if (!manager->Has(obj))
					DisplayAddComponentEntry(name, ecs, obj);
			}
			else
			{
				DisplayAddComponentEntry(name, ecs, obj);
			}
		}
	}
}

void ObjectComponentPannel::DisplayAddComponentEntry(const std::string& entryName, ECS* ecs, EntityID obj) {

	if (ImGui::MenuItem(entryName.c_str()))
	{
	
			struct Add
			{
				static void AddComp(const std::string& entryName, ECS* ecs, EntityID obj)
				{
					Entity object(obj, ecs);
					Component& newComponent = FLEngine::Instance().Get<FLComponentFactory>()->Create(entryName, object);
					ecs->mEntityManager.Add(obj, entryName);
				}
			};

			std::function<void()> action = std::bind(Add::AddComp, entryName, ecs, obj);
			std::function<void()> undo = std::bind(&ComponentViews::removeComponent, view, obj, entryName, ecs);

			ActionRecord::LogAction(action, undo, "Add Component: " + entryName);
			action();




		ImGui::CloseCurrentPopup();
	}
}

void ObjectComponentPannel::Render()
{
	if (ImGui::Begin("Object List"))
	{
		// make sure scene is selected
		if (pannel->currentLayer == "")
		{
			ImGui::Text("No Scene Selected");
		}
		else
		{
			ECS* ecs = pannel->mParent->Get<FLSceneManager>()->GetScene(pannel->currentLayer)->mInternalECS;

			if (!ecs->EManager().EntityList().contains(pannel->object))
			{
				pannel->object = 0;
			}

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
				Entity newObj = FLEntityFactory::Create(ecs, "newobject");
				Component& newComponent = FLEngine::Instance().Get<FLComponentFactory>()->Create("Transform", newObj);
				ecs->mEntityManager.Add(newObj.ID(), newObj.Name(), "Transform");

				std::function<void(void)> action = std::bind(&FLEntityFactory::Create, ecs, "newobject");
				std::function<void(void)> undo = std::bind(&ECS::DestroyEntity, ecs, newObj.ID());

				ActionRecord::LogAction(action, undo, "Create Entity");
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

					struct ReadObj
					{
						static EntityID Read(std::string path, ECS* ecs)
						{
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



									EntityID id = ecs->ParentScene()->ReadObject(doc, ecs->mParentScene->mInternalECS, ecs->mParentScene->mArchetypeECS, defName);
									file.Close();

									return id;
								}
							}

							file.Close();

							return 0;
						}
					};

					// read object
					EntityID id = ReadObj::Read(path, ecs);
					if (id != 0)
					{

						std::function<void(void)> action = std::bind(ReadObj::Read, path, ecs);
						std::function<void(void)> undo = std::bind(&ECS::DestroyEntity, ecs, id);

						ActionRecord::LogAction(action, undo, "Create Entity: " + ecs->EManager().Names(id));
					}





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
			if (!pannel->object)
			{
				ImGui::Text("No Object Selected");
			}
			else
			{
				// display name and update if changed
				name = ecs->mEntityManager.Names(pannel->object);
				objRename = name;

				ImGui::Text("Object Name: "); ImGui::SameLine(); ImGui::InputText("##name", &objRename);
				if (objRename == "")
				{
					objRename = "none";
				}

				if (name != objRename)
				{
					struct ChangeName
					{
						static void Change(ECS* ecs, EntityID id, std::string name)
						{
							ecs->mEntityManager.UpdateName(id, name);
						}
					};

					// log


					if (Input::KeyDown(GLFW_KEY_ENTER))
					{
						std::function<void(void)> action = std::bind(&ChangeName::Change, ecs, pannel->object, objRename);
						std::function<void(void)> undo = std::bind(&ChangeName::Change, ecs, pannel->object, name);

						ActionRecord::LogAction(action, undo, "Change Entity Name: " + objRename);
						action();
					}
					if (Input::KeyDown(GLFW_KEY_ESCAPE))
					{
						objRename = name;
					}
				}

				if (!ImGui::IsWindowFocused())
				{
					objRename = name;
				}
				//ecs->mEntityManager.UpdateName(object, name);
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
					componentDropDown(ecs, pannel->object);

					ImGui::EndPopup();
				}
			}


		}
	}
	ImGui::End();
}

void ObjectComponentPannel::drawComponentTree(ECS* opt, std::string obj)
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
		ecs = pannel->mParent->Get<FLSceneManager>()->GetScene(pannel->currentLayer)->mInternalECS;
		components = ecs->GetAnEntitiesComponents(pannel->object);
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
		bool opened = ImGui::TreeNodeEx(component->Name().data(), flags);

		ImGui::PopStyleVar();
		ImGui::SameLine(contentRegion.x - lineHeight * 0.53f);
		
		pannel->setButtonColor(ImVec4{ 0.5f,0,0,1.0f });
		ImGui::PopFont();
		// delete button
		if (ImGui::Button("X", ImVec2{ lineHeight, lineHeight }))
		{
			view->removeComponent(component->ID(), component->Name(), ecs);
			component = NULL;

		}
		pannel->resetButtonColor();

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
					objID = pannel->object;
				}

				if (component && component->Name() == "Transform")
					view->viewTransform(ecs, objID);
				if (component && component->Name() == "Physics")
					view->viewPhysics(ecs, objID);
				if (component && component->Name() == "Sprite")
					view->viewSprite(ecs, objID);
				if (component && component->Name() == "Script")
					view->viewScript(ecs, objID);
				if (component && component->Name() == "Tilemap")
					view->viewTilemap(ecs, objID);
				if (component && component->Name().find("Collider") != std::string::npos)
					view->viewCollider(component->Name(), ecs, objID);
				if (component && component->Name() == "Children")
					view->viewChildren(ecs, objID);
				if (component && component->Name() == "Owner")
					view->viewOwner(ecs, objID);
				if (component && component->Name() == "Tag")
					view->viewTag(ecs, objID);
				if (component && component->Name().find("Pool") != std::string::npos)
					view->viewPool(component->Name(), ecs, objID);
				if (component && component->Name().find("Behaviour") != std::string::npos && component->Name() != "BehaviourTree")
					view->viewBehaviour(ecs, objID);
				if (component && component->Name() == "BehaviourTree")
					view->viewBehaviourTree(ecs, objID);
				if (component && component->Name() == "Animator")
					view->viewAnimator(ecs, objID);
				if (component && component->Name() == "Animation")
					view->viewAnimation(ecs, objID);
				if (component && component->Name() == "Button")
					view->viewButton(ecs, objID);
				if (component && component->Name() == "LightSource")
					view->viewLightSource(ecs, objID);
				if (component && component->Name() == "Audio")
					view->viewAudio(ecs, objID);
				//	view->viewAnimation(ecs, objID);


			}

			ImGui::TreePop();
		}

		// delete component from ecs
		if (isDeleted && component)
		{
			view->removeComponent(component->ID(), component->Name());

		}
	}
	boldFont->FontSize = 20.0f;
}

void ObjectComponentPannel::drawObjectTree(EntityID obj)
{
	// flags
	ImGuiTreeNodeFlags flags = ((pannel->object == obj) ? ImGuiTreeNodeFlags_Selected : 0) | ImGuiTreeNodeFlags_OpenOnArrow;
	flags |= ImGuiTreeNodeFlags_SpanAvailWidth;
	ECS* ecs = pannel->mParent->Get<FLSceneManager>()->GetScene(pannel->currentLayer)->mInternalECS;

	// display objects if not a child
	if (!ecs->EManager().IsDestroyed(obj) && !ecs->HasComponent<Owner>(obj) && (!ecs->HasComponent<Tag>(obj) || (showHidden || !ecs->GetComponentFrommanager<Tag>(obj).HasTag("Hide"))))
	{
		// select object
		ImGui::SetCursorPosX(ImGui::GetWindowWidth() - 50);
		std::string id = "ID:" + std::to_string(obj);
		ImGui::Text(id.c_str());
		ImGui::SameLine();
		ImGui::SetCursorPosX(0);
		std::string name = ecs->mEntityManager.Names(obj).c_str();
		if (name == "") { name = "none"; }
		bool opened = ImGui::TreeNodeEx(name.c_str(), flags);
		if (ImGui::IsItemClicked())
		{
			struct SelectObject
			{
				static void Select(EntityID& object, EntityID id)
				{
					object = id;
				}
			};

			std::function<void(void)> action = std::bind(SelectObject::Select, std::ref(pannel->object), obj);
			std::function<void(void)> undo = std::bind(SelectObject::Select, std::ref(pannel->object), pannel->object);

			ActionRecord::LogAction(action, undo, "Select Object: " + ecs->EManager().Names(obj));

			action();
		}

		// delete object
		bool isDeleted = false;
		if (ImGui::BeginPopupContextItem())
		{

			if (ImGui::MenuItem("Delete Object"))
				isDeleted = true;

			if (ImGui::MenuItem("Copy"))
			{
				copy = { obj, ecs };
			}

			if (ImGui::MenuItem("Paste"))
			{
				Entity newEntity = FLEntityFactory::Create(ecs, copy.second->mEntityManager.Names(copy.first) + "_Copy");
				ecs->CloneEntity(newEntity.ID(), newEntity.Name(), *copy.second, copy.first);
				/*		for (auto comp : ecs->mEntityManager.Components(copy.first))
						{
							ecs->mEntityManager.Add(newEntity.ID(), newEntity.Name(), comp);
						}*/
			}

			// create child on objectd
			if (ecs->HasComponent<Children>(obj))
			{
				Children& childComponent = ecs->GetComponentFrommanager<Children>(obj);
				if (ImGui::MenuItem("Add Child"))
				{
					Entity newObj = FLEntityFactory::Create(ecs, "newobject");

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

			if (ImGui::MenuItem("Save As Archetype"))
			{
				std::string fileP = "./Data/Objects/" + ecs->EManager().Names(obj) + ".json";
				Stream file;
				file.OpenTruc(fileP);

				rapidjson::StringBuffer sb;
				rapidjson::PrettyWriter<rapidjson::StringBuffer> writer(sb);
				writer.StartObject();

				writer.Key("components");
				writer.StartArray();

				Writer proxy(ecs, nullptr);
				for (auto& idT : ecs->mEntityManager.mInternalEntities)
				{
					if (obj == idT.first)
					{
						proxy.WriteComponents(writer, obj, idT.second);
					}
				}
				writer.EndArray();
				writer.EndObject();
				file.WriteToken(sb.GetString());
				file.Close();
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
						struct selectBoy
						{
							static void Select(EntityID& id, EntityID rhs)
							{
								id = rhs;
							}
						};

						//object = child;

						std::function<void(void)> action = std::bind(selectBoy::Select, std::ref(pannel->object), child);
						std::function<void(void)> undo = std::bind(selectBoy::Select, std::ref(pannel->object), pannel->object);

						ActionRecord::LogAction(action, undo, "Select Entity");
						action();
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
						struct destroyChild
						{
							static void Revive(EntityID id, std::shared_ptr<ECS> tEcs, ECS* destination, EntityID parent, EntityID* child) //bring the child back from the dead/destroy
							{
								Entity oldEntity = FLEntityFactory::Create(destination, tEcs->EManager().Names(id));
								destination->CloneEntity(oldEntity.ID(), oldEntity.Name(), *tEcs, id);
								destination->mEntityManager.Add(oldEntity.ID(), oldEntity.Name(), "");
								destination->GetComponentFrommanager<Children>(parent).ChildrenID().push_back(oldEntity.ID());
								*child = oldEntity.ID();
							}

							static void DestroyEntity(ECS* ecs, EntityID* child, EntityID parent)
							{
								ecs->SetToDestroyEntity(*child, true);
								std::vector<EntityID>& children = ecs->GetComponentFrommanager<Children>(parent).ChildrenID();
								std::vector<EntityID>::iterator itr = std::find(children.begin(), children.end(), *child);
								children.erase(itr);
							}
						};

						std::shared_ptr<ECS> nECS = std::make_unique<ECS>();


						Entity newEntity = FLEntityFactory::Create(nECS.get(), ecs->EManager().Names(child));
						nECS->CloneEntity(newEntity.ID(), newEntity.Name(), *ecs, child);
						nECS.get()->mEntityManager.Add(newEntity.ID(), newEntity.Name(), "");

						EntityID owner = ecs->GetComponentFrommanager<Owner>(child).GetOwnerID();

						std::shared_ptr<EntityID> nID = std::make_unique<EntityID>(child);

						std::function<void(void)> action = std::bind(destroyChild::DestroyEntity, ecs, nID.get(), owner);
						std::function<void(void)> undo = std::bind(destroyChild::Revive, newEntity.ID(), nECS, ecs, owner, nID.get());

						ActionRecord::LogAction(action, undo, "Delete Child");
						action();

						pannel->object = 0;
					}

				}
			}
			ImGui::TreePop();
		}

		// delete entity
		if (isDeleted)
		{
			struct destroyEntity
			{
				static void Revive(EntityID id, std::shared_ptr<ECS> tEcs, ECS* destination, std::shared_ptr<EntityID> ePtr) //bring the child back from the dead/destroy
				{
					Entity oldEntity = FLEntityFactory::Create(destination, tEcs->EManager().Names(id));
					destination->CloneEntity(oldEntity.ID(), oldEntity.Name(), *tEcs, id);
					destination->mEntityManager.Add(oldEntity.ID(), oldEntity.Name(), "");
					*(ePtr.get()) = oldEntity.ID();
				}

				static void DestroyEntity(ECS* ecs, std::shared_ptr<EntityID> id)
				{
					ecs->SetToDestroyEntity(*(id.get()), true);
				}
			};

			std::shared_ptr<ECS> nECS = std::make_unique<ECS>();


			Entity newEntity = FLEntityFactory::Create(nECS.get(), ecs->EManager().Names(obj));
			nECS->CloneEntity(newEntity.ID(), newEntity.Name(), *ecs, obj);
			nECS.get()->mEntityManager.Add(newEntity.ID(), newEntity.Name(), "");

			std::shared_ptr<EntityID> nID = std::make_unique<EntityID>(obj);

			std::function<void(void)> action = std::bind(destroyEntity::DestroyEntity, ecs, nID);
			std::function<void(void)> undo = std::bind(destroyEntity::Revive, newEntity.ID(), nECS, ecs, nID);

			ActionRecord::LogAction(action, undo, "Delete Entity: " + ecs->EManager().Names(obj));
			action();

			//ecs->DestroyEntity(obj);
			pannel->object = 0;
		}
	}
}

void ObjectComponentPannel::ArchetypeEditor()
{
	std::string winName = "Archetype Editor###Arch";
	if (pathE != "")
	{
		winName = { "Archetype Editor - " + pathE + "###Arch" };
	}
	ImGui::Begin(winName.c_str());
	if (const ImGuiPayload* payload = BeginDrapDropTargetWindow("Content_Browser_Item"))
	{

		EntityID orig = pannel->mInternalECS->EManager().GetIDByName(std::filesystem::path(pathE).replace_extension().string());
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
						pannel->mInternalECS->EManager().Destroy(orig);
					}
					Entity newObj = FLEntityFactory::Create(pannel->mInternalECS, std::filesystem::path(pathE).replace_extension().string());
					rapidjson::Value& list = doc["components"];
					// Read it into object
					pannel->mInternalECS->Read(&newObj, list);
					pannel->mInternalECS->mEntityManager.Add(newObj.ID(), newObj.Name(), "");

				}

				file.Close();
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

		drawComponentTree(pannel->mInternalECS, std::filesystem::path(pathE).replace_extension().string());

		ImGui::Separator();

		ImVec2 buttonSize({ 0.75f * ImGui::GetWindowSize().x, 30 });
		ImGui::SetCursorPosX((ImGui::GetWindowSize().x / 2) - (buttonSize.x / 2));
		if (ImGui::Button("Add Component", buttonSize))
		{
			ImGui::OpenPopup("AddComponent");
		}
		// add options
		if (ImGui::BeginPopup("AddComponent"))
		{
			componentDropDown(pannel->mInternalECS, pannel->mInternalECS->EManager().GetIDByName(std::filesystem::path(pathE).replace_extension().string()));

			ImGui::EndPopup();
		}
		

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

			Writer proxy(pannel->mInternalECS, nullptr);
			EntityID id = pannel->mInternalECS->EManager().GetIDByName(std::filesystem::path(pathE).replace_extension().string());
			for (auto& idT : pannel->mInternalECS->mEntityManager.mInternalEntities)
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