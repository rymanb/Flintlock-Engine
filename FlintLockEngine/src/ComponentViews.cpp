//------------------------------------------------------------------------------
//
// File Name:	ComponentViews.cpp
// Author(s):	Ryman Barnett 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "ComponentViews.h"
#include "ImGuiPannel.h"
#include "FLEngine.h"
#include "FLSceneManager.h"
#include "FLNavigationMesh.h"
#include "Transform.h"
#include "FLMeshManager.h"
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

#include "BehaviourAudioTrigger.h"
#include "StubBehaviour.h"

#include "ColliderHurt.h"
#include "ColliderEnvironment.h"
#include "BehaviourTree.h"
#include "GuiNodes.h"
#include "FLComponentFactory.h"
#include "ActionRecord.h"
#include "UIDisplay.h"
#include "Button.h"
#include "ButtonFunction.h"
#include "JsonHelper.h"
#include "LightSource.h"
#include "Audio.h"


ComponentViews::ComponentViews(ImGuiPannel* parent) { pannel = parent; }

void ComponentViews::removeComponent(EntityID typeId, const std::string_view components, ECS* opt)
{
	ECS* ecs;
	if (opt)
	{
		ecs = opt;
	}
	else
	{
		ecs = pannel->mParent->Get<FLSceneManager>()->GetScene(pannel->currentLayer)->mInternalECS;
	}
	std::vector<ComponentPtr> list = ecs->GetAnEntitiesComponents(pannel->object);

	ComponentPtr comp = nullptr;

	for (auto* compp : list)
	{
		if (compp->Name() == components)
		{
			comp = compp;
		}
	}

	// TODO: ADD TO ACTION LOG
	if (comp != nullptr)
	{
		std::function<void(void)> action = std::bind(&ECS::RemoveComponentFrommanager, ecs, typeId, components);

		std::shared_ptr<ECS> nECS = std::make_unique<ECS>();


		//Entity newEntity = FLEntityFactory::Create(nECS.get(), "Temp");
		//Component& cloneComp = FLEngine::Instance().Get<FLComponentFactory>()->Create(comp->Name(), newEntity);
		//ComponentPtr origComp = ecs->GetComponent(components, typeId);

		//cloneComp = *origComp;

		struct Add
		{
			static void AddComp(ECS* ecs, Component& comp, EntityID id, EntityComponents& components)
			{

				//comp.SetID() = id;
				//components.push_back(comp.Name().data());

				//ecs->AddComponentTomanager(comp);



			}
		};



		//std::function<void(void)> undo = std::bind(Add::AddComp, ecs, std::ref(cloneComp), typeId, std::ref(ecs->EManager().mInternalEntities[typeId]));

		//ActionRecord::LogAction(action, undo, "Delete Component");
	}


	// remove from ecs
	ecs->RemoveComponentFrommanager(typeId, components);

}


ImRect ComponentViews::treeDisplay(Branch* branch)
{

	bool opened = ImGui::TreeNodeEx(branch->Name().data());
	const ImRect nodeRect = ImRect(ImGui::GetItemRectMin(), ImGui::GetItemRectMax());

	if (opened)
	{
		Branch* child = branch->GetChild();
		std::vector<Branch*>* childLs = branch->GetChildren();


		ImColor TreeLineColor = ImGui::GetColorU32(ImGuiCol_Text);
		const float SmallOffsetX = 0.0f; //for now, a hardcoded value; should take into account tree indent size
		ImDrawList* drawList = ImGui::GetWindowDrawList();

		ImVec2 verticalLineStart = ImGui::GetCursorScreenPos();
		verticalLineStart.x += SmallOffsetX; //to nicely line up with the arrow symbol
		ImVec2 verticalLineEnd = verticalLineStart;


		if (child)
		{
			const float HorizontalTreeLineSize = 8.0f; //chosen arbitrarily

			switch (child->mState)
			{
			case (TreeState::RUNNING):
			{
				TreeLineColor = ImColor(255, 255, 0);
				break;
			}
			case (TreeState::FAILURE):
			{
				TreeLineColor = ImColor(255, 0, 0);
				break;
			}
			case (TreeState::SUCCESS):
			{
				TreeLineColor = ImColor(0, 255, 0);
				break;
			}
			}


			const ImRect childRect = treeDisplay(child);
			const float midpoint = (childRect.Min.y + childRect.Max.y) / 2.0f;
			drawList->AddLine(ImVec2(verticalLineStart.x, midpoint), ImVec2(verticalLineStart.x + HorizontalTreeLineSize, midpoint), TreeLineColor);
			verticalLineEnd.y = midpoint;
		}
		else if (childLs)
		{
			for (auto* chil : *childLs)
			{
				switch (chil->mState)
				{
				case (TreeState::RUNNING):
				{
					TreeLineColor = ImColor(255, 255, 0);
					break;
				}
				case (TreeState::FAILURE):
				{
					TreeLineColor = ImColor(255, 0, 0);
					break;
				}
				case (TreeState::SUCCESS):
				{
					TreeLineColor = ImColor(0, 255, 0);
					break;
				}
				}
				const float HorizontalTreeLineSize = 8.0f; //chosen arbitrarily
				const ImRect childRect = treeDisplay(chil);
				const float midpoint = (childRect.Min.y + childRect.Max.y) / 2.0f;
				drawList->AddLine(ImVec2(verticalLineStart.x, midpoint), ImVec2(verticalLineStart.x + HorizontalTreeLineSize, midpoint), TreeLineColor);
				verticalLineEnd.y = midpoint;
			}
		}

		drawList->AddLine(verticalLineStart, verticalLineEnd, TreeLineColor);
		ImGui::TreePop();
	}




	return nodeRect;


	//for (auto* child : branch.)

}

void ComponentViews::viewBehaviour(ECS* ecs, EntityID obj)
{

	Behaviour* behaviour = nullptr;

	/*if (ecs->HasComponent<BehaviourPlayer>(obj))
	{
		behaviour = getBehaviour<Behaviour, BehaviourPlayer>(ecs, obj);
	}
	if (ecs->HasComponent<BehaviourEnemy>(obj))
	{
		behaviour = getBehaviour<Behaviour, BehaviourEnemy>(ecs, obj);
	}
	if (ecs->HasComponent<BehaviourBackgroundAudio>(obj))
	{
		behaviour = getBehaviour<Behaviour, BehaviourBackgroundAudio>(ecs, obj);
	}
	if (ecs->HasComponent<BehaviourSpeaker>(obj))
	{
		behaviour = getBehaviour<Behaviour, BehaviourSpeaker>(ecs, obj);
	}
	if (ecs->HasComponent<BehaviourBlock>(obj))
	{
		behaviour = getBehaviour<Behaviour, BehaviourBlock>(ecs, obj);
	}
	if (ecs->HasComponent<BehaviourStub>(obj))
	{
		behaviour = getBehaviour<Behaviour, BehaviourStub>(ecs, obj);
	}
	if (ecs->HasComponent<BehaviourCamera>(obj))
	{
		behaviour = getBehaviour<Behaviour, BehaviourCamera>(ecs, obj);
	}
	if (ecs->HasComponent<BehaviourReload>(obj))
	{
		behaviour = getBehaviour<Behaviour, BehaviourReload>(ecs, obj);
	}
	if (ecs->HasComponent<BehaviourBullet>(obj))
	{
		behaviour = getBehaviour<Behaviour, BehaviourBullet>(ecs, obj);
	}
	if (ecs->HasComponent<Behaviour>(obj))
	{
		behaviour = getBehaviour<Behaviour, BehaviourAudioTrigger>(ecs, obj);
	}
*/


	if (behaviour)
	{
		static ImGuiTextFilter filter;
		ImGui::Text("Search:");
		filter.Draw("##searchbar", 340.f);
		str = magic_enum::enum_name(behaviour->GetType());

		if (ImGui::BeginCombo("##beh", str.c_str()))
		{
			std::vector<std::string> behs = FLEngine::Instance().Get<FLComponentFactory>()->GetNames();
			for (int i = 0; i < behs.size(); ++i)
			{
				if (behs[i].find("Behaviour") == std::string::npos || behs[i] == "BehaviourTree")
				{
					behs.erase(i + behs.begin());
				}
			}
				
			for (int i = 1; i < behs.size(); i++) {
				//auto lab = magic_enum::enum_name(behaviorTypes[i]);
				std::string nam = behs[i];
				if (filter.PassFilter(nam.c_str())) {
					//std::string dat = lab.data();
					std::string label = behs[i] + "##" + std::to_string(i); //do this or you will have problems selecting elements with the same name

					if (ImGui::Selectable(label.c_str()))
					{
						//behaviour->GetType() = static_cast<BehaviourType>(i); //used for skinchanger, ignore

						//removeComponent(obj, "Behaviour" + str, ecs);


						

					}
				}

			}
			ImGui::EndCombo();
			
		}


		ImGui::Text("Use Add Component->Behaviours instead");
	}

}

void ComponentViews::viewBehaviourTree(ECS* ecs, EntityID obj)
{
	if (obj && ecs->HasComponent<BehaviourTree>(obj))
	{
		BehaviourTree* tree = &ecs->GetComponentFrommanager<BehaviourTree>(obj);

		std::string pathS = tree->mFilename;

		if (pathS != "")
		{
			ImGui::Button(pathS.c_str(), { 100, 25 });
		}
		else
		{
			ImGui::Button("Drop Behaviour Tree", { 100, 25 });
		}

		if (ImGui::Button("Edit"))
		{
			ImNodes::Clear();
			ImNodes::BehaviourTreeEdit(tree->mBehaviourRoot, { 0,0 });
		}

		if (ImGui::BeginDragDropTarget())
		{
			if (const ImGuiPayload* payload = ImGui::AcceptDragDropPayload("Content_Browser_Item"))
			{

				const char* mPath = (const char*)payload->Data;

				std::string tempPath(mPath);
				std::filesystem::path pathF(tempPath);
				if (pathF.extension() == ".json")
				{
					std::string dropName = pathF.replace_extension().filename().string();
					const char* itemPath = dropName.c_str();
					std::string path(itemPath);

					tree->mFilename = path;

					tree->Shutdown();

					rapidjson::Value emp;
					tree->Read(emp);
				}
				else
				{
					MessageBoxA(NULL, "The file type you submitted was not a .json\nPlease try again", "File Type", NULL);
				}

			}

			ImGui::EndDragDropTarget();
		}

		treeDisplay(tree->mBehaviourRoot);
	}
}

void ComponentViews::viewTransform(ECS* ecs, EntityID obj)
{

	// make sure transform exists
	if (obj && ecs->HasComponent<Transform>(obj))
	{
		struct ChangeTransform
		{
			static void ChangeTran(Transform* trans, vector2D pos)
			{
				trans->Translation() = pos;
			}

			static void ChangeScale(Transform* trans, vector2D scale)
			{
				trans->Scale() = scale;
			}

			static void ChangeRot(Transform* trans, float rot)
			{
				trans->Rotation() = rot;
			}
		};

		Transform* trans = &ecs->GetComponentFrommanager<Transform>(obj);
		ImGui::PushItemWidth(100);

		// translation info
		const vector2D* pos = &trans->Translation();
		x = pos->_x; y = pos->_y;
		ImGui::Text("Position\t"); ImGui::SameLine(); ImGui::Text("X"); ImGui::SameLine(); ImGui::DragFloat("##posx", &x);
		ImGui::SameLine(); ImGui::Text("Y"); ImGui::SameLine(); ImGui::DragFloat("##posy", &y);
		vector2D newPos(x, y);
		//trans->Translation() = newPos;
		if (newPos != trans->Translation())
		{
			std::function<void(void)> action = std::bind(&ChangeTransform::ChangeTran, trans, newPos);
			std::function<void(void)> undo = std::bind(&ChangeTransform::ChangeTran, trans, trans->Translation());

			ActionRecord::LogAction(action, undo, "Change Entity Translation");
			action();
		}

		// scale info
		const vector2D* scale = &trans->Scale();
		scaleX = scale->_x; scaleY = scale->_y;
		ImGui::Text("Scale\t\t\t"); ImGui::SameLine(); ImGui::Text("X"); ImGui::SameLine(); ImGui::DragFloat("##scalex", &scaleX);
		ImGui::SameLine(); ImGui::Text("Y"); ImGui::SameLine(); ImGui::DragFloat("##scaley", &scaleY);
		vector2D newScale(scaleX, scaleY);
		//trans->Scale() = newScale;
		if (newScale != trans->Scale())
		{
			std::function<void(void)> action = std::bind(&ChangeTransform::ChangeScale, trans, newScale);
			std::function<void(void)> undo = std::bind(&ChangeTransform::ChangeScale, trans, trans->Scale());

			ActionRecord::LogAction(action, undo, "Change Entity Scale");
			action();
		}

		// rotation info
		rotation = trans->Rotation();
		ImGui::Text("Rotation\t\t  "); ImGui::SameLine(); ImGui::DragFloat("degrees", &rotation);
		//trans->Rotation() = rotation;
		ImGui::Separator();
		if (rotation != trans->Rotation())
		{
			std::function<void(void)> action = std::bind(&ChangeTransform::ChangeRot, trans, rotation);
			std::function<void(void)> undo = std::bind(&ChangeTransform::ChangeRot, trans, trans->Rotation());

			ActionRecord::LogAction(action, undo, "Change Entity Rotation");
			action();
		}
	}
}

void ComponentViews::viewPhysics(ECS* ecs, EntityID obj)
{

	// make sure exists
	if (obj && ecs->HasComponent<Physics>(obj))
	{
		struct ChangePhysics
		{
			static void ChangeAccel(Physics* physics, vector2D accel)
			{
				physics->Acceleration() = accel;
			}

			static void ChangeVel(Physics* physics, vector2D vel)
			{
				physics->Velocity() = vel;
			}

			static void ChangeRot(Physics* physics, float rot)
			{
				physics->RotationalVelocity() = rot;
			}
		};

		Physics* physics = &ecs->GetComponentFrommanager<Physics>(obj);
		ImGui::PushItemWidth(100);

		// accel info
		const vector2D* accel = &physics->Acceleration();
		x = accel->_x; y = accel->_y;
		ImGui::Text("Acceleration\t"); ImGui::SameLine(); ImGui::Text("X"); ImGui::SameLine(); ImGui::DragFloat("##accelx", &x);
		ImGui::SameLine(); ImGui::Text("Y"); ImGui::SameLine(); ImGui::DragFloat("##accely", &y);
		vector2D newAccel(x, y);
		//physics->Acceleration() = newAccel;
		if (newAccel != physics->Acceleration())
		{
			std::function<void(void)> action = std::bind(&ChangePhysics::ChangeAccel, physics, newAccel);
			std::function<void(void)> undo = std::bind(&ChangePhysics::ChangeAccel, physics, physics->Acceleration());

			ActionRecord::LogAction(action, undo, "Change Entity Acceleration");
			action();
		}

		// vel info
		const vector2D* vel = &physics->Velocity();
		velX = vel->_x; velY = vel->_y;
		ImGui::Text("Velocity\t\t\t"); ImGui::SameLine(); ImGui::Text("X"); ImGui::SameLine(); ImGui::DragFloat("##velx", &velX);
		ImGui::SameLine(); ImGui::Text("Y"); ImGui::SameLine(); ImGui::DragFloat("##vely", &velY);
		vector2D newVel(velX, velY);
		//physics->Velocity() = newVel;
		if (newVel != physics->Velocity())
		{
			std::function<void(void)> action = std::bind(&ChangePhysics::ChangeVel, physics, newVel);
			std::function<void(void)> undo = std::bind(&ChangePhysics::ChangeVel, physics, physics->Velocity());

			ActionRecord::LogAction(action, undo, "Change Entity Velocity");
			action();
		}

		// angVel info
		angularVel = physics->RotationalVelocity();
		ImGui::Text("Angular Velocity\t\t  "); ImGui::SameLine(); ImGui::DragFloat("degrees", &angularVel);
		//physics->RotationalVelocity() = angularVel;
		ImGui::Separator();

		if (angularVel != physics->RotationalVelocity())
		{
			std::function<void(void)> action = std::bind(&ChangePhysics::ChangeRot, physics, angularVel);
			std::function<void(void)> undo = std::bind(&ChangePhysics::ChangeRot, physics, physics->RotationalVelocity());

			ActionRecord::LogAction(action, undo, "Change Entity Rotational Velocity");
			action();
		}
	}
}

void ComponentViews::viewScript(ECS* ecs, EntityID obj)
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
				std::string fullN = "./Data/Scripts/" + namel + ".cpp";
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
						struct ActionScript
						{
							static void Do(Script* script, std::string newScript)
							{
								script->Detatch();
								script->ints.clear();
								script->CompileAndLink(newScript);
							}

							static void Undo(Script* script, std::string oldScript, std::map<std::string, float> oldInts)
							{
								script->Detatch();
								script->ints = oldInts;
								script->CompileAndLink(oldScript);
							}
						};

						std::function<void()> action = std::bind(&ActionScript::Do, script, newScript);
						std::function<void()> undo = std::bind(&ActionScript::Undo, script, namel, script->ints);

						ActionRecord::LogAction(action, undo, "Attatch Script");
						action();

						//script->Detatch();
						//script->ints.clear();
						//script->CompileAndLink(newScript);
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
		pannel->setButtonColor({ 0.8f,.1f,.1f,1 });
		if (ImGui::Button("Remove", ImVec2(100, 30)))
		{
			script->Detatch();
			script->ints.clear();

		}
		pannel->resetButtonColor();
		ImGui::SameLine();

		// recompile button
		pannel->setButtonColor({ 0.1f,.1f,.8f,1 });
		if (!script->compiling && ImGui::Button("Recompile", ImVec2(100, 30)))
		{
			pannel->consoleOut = ""; // reset output
			std::string namel = script->fileName();
			// detatch all scripts with same name and recompile
			for (auto* scene : pannel->mParent->Get<FLSceneManager>()->layerList)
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
		pannel->resetButtonColor();
		ImGui::Text("");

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

void ComponentViews::viewSprite(ECS* ecs, EntityID obj)
{

	// make sure exists
	if (obj && ecs->HasComponent<Sprite>(obj))
	{
		struct ChangeSprite
		{
			static void ChangeAlpha(Sprite* sprite, float alpha)
			{
				sprite->Alpha() = alpha;
			}

			static void ChangeFrame(Sprite* sprite, int index)
			{
				sprite->FrameIndex() = index;
			}
			static void ChangeUILayer(Sprite* sprite, int layer)
			{
				sprite->UILayer() = layer;
			}
			static void ChangeHide(Sprite* sprite, bool hide)
			{
				sprite->Hide() = hide;
			}
			static void ChangeDrawDepthOffset(Sprite* sprite, float offset)
			{
				sprite->DrawDepthOffset() = offset;
			}
			// new
			static void ChangeTransparent(Sprite* sprite, bool isTransparent)
			{
				sprite->IsTransparent() = isTransparent;
			}

			static void ChangeDrawOrder(Sprite* sprite, DrawOrder orderLevel)
			{
				sprite->setDrawOrder(orderLevel);
			}

			static void ChangeText(Sprite* sprite, std::string text)
			{
				sprite->Text() = text;
			}

			static void ChangeTintColor(Sprite* sprite, glm::vec4 tintColor)
			{
				sprite->SetTint(tintColor);
			}
		};

		Sprite* sprite = &ecs->GetComponentFrommanager<Sprite>(obj);
		ImGui::PushItemWidth(100);

		// alpha info
		alpha = sprite->Alpha();
		ImGui::Text("Alpha\t"); ImGui::SameLine(); ImGui::DragFloat("##alpha", &alpha);
		//sprite->Alpha() = alpha;
		if (alpha != sprite->Alpha())
		{
			std::function<void(void)> action = std::bind(&ChangeSprite::ChangeAlpha, sprite, alpha);
			std::function<void(void)> undo = std::bind(&ChangeSprite::ChangeAlpha, sprite, sprite->Alpha());

			ActionRecord::LogAction(action, undo, "Change Entity Sprite Alpha");
			action();
		}

		// frame index
		frameIndex = sprite->FrameIndex();
		ImGui::Text("Frame Index\t"); ImGui::SameLine(); ImGui::InputInt("##frameIndex", &frameIndex);
		//sprite->FrameIndex() = frameIndex;
		if (frameIndex != sprite->FrameIndex())
		{
			std::function<void(void)> action = std::bind(&ChangeSprite::ChangeFrame, sprite, frameIndex);
			std::function<void(void)> undo = std::bind(&ChangeSprite::ChangeFrame, sprite, sprite->FrameIndex());

			ActionRecord::LogAction(action, undo, "Change Entity Sprite FrameIndex");
			action();
		}

		// UILayer
		UILayer = sprite->UILayer();
		ImGui::Text("UI Layer\t"); ImGui::SameLine(); ImGui::InputInt("##UILayer", &UILayer);
		//sprite->FrameIndex() = frameIndex;
		if (UILayer != sprite->UILayer())
		{
			std::function<void(void)> action = std::bind(&ChangeSprite::ChangeUILayer, sprite, UILayer);
			std::function<void(void)> undo = std::bind(&ChangeSprite::ChangeUILayer, sprite, sprite->UILayer());

			ActionRecord::LogAction(action, undo, "Change Entity Sprite UILayer");
			action();
		}

		// drawdepthoffset
		DrawDepthOffset = sprite->DrawDepthOffset();
		ImGui::Text("DrawDepthOffset\t"); ImGui::SameLine(); ImGui::DragFloat("##DrawDepthOffset", &DrawDepthOffset);
		//sprite->FrameIndex() = frameIndex;
		if (DrawDepthOffset != sprite->DrawDepthOffset())
		{
			std::function<void(void)> action = std::bind(&ChangeSprite::ChangeDrawDepthOffset, sprite, DrawDepthOffset);
			std::function<void(void)> undo = std::bind(&ChangeSprite::ChangeDrawDepthOffset, sprite, sprite->DrawDepthOffset());

			ActionRecord::LogAction(action, undo, "Change Entity Sprite DrawDepthOffset");
			action();
		}

		// hide
		Hide = sprite->Hide();
		ImGui::Text("Hide\t"); ImGui::SameLine(); ImGui::Checkbox("##Hide", &Hide);
		//sprite->FrameIndex() = frameIndex;
		if (Hide != sprite->Hide())
		{
			std::function<void(void)> action = std::bind(&ChangeSprite::ChangeHide, sprite, Hide);
			std::function<void(void)> undo = std::bind(&ChangeSprite::ChangeHide, sprite, sprite->Hide());

			ActionRecord::LogAction(action, undo, "Change Entity Sprite Hide");
			action();
		}

		// transparency
		transparent = sprite->IsTransparent();
		ImGui::Text("Transparent\t"); ImGui::SameLine(); ImGui::Checkbox("##transparent", &transparent);

		if (transparent != sprite->IsTransparent())
		{
			std::function<void(void)> action = std::bind(&ChangeSprite::ChangeTransparent, sprite, transparent);
			std::function<void(void)> undo = std::bind(&ChangeSprite::ChangeTransparent, sprite, sprite->IsTransparent());

			ActionRecord::LogAction(action, undo, "Change Entity Sprite Transparent");
			action();
		}

		// Draw order
		drawOrder = sprite->GetDrawOrder();
		int drawOrderProxy = static_cast<int>(drawOrder); // Needed for casting between draw order and int
		ImGui::Text("Draw Order\t"); ImGui::SameLine(); ImGui::SliderInt("##drawOrder", &drawOrderProxy, static_cast<int>(DrawOrder::DEFAULT), static_cast<int>(DrawOrder::FOREGROUND));
		drawOrder = static_cast<DrawOrder>(drawOrderProxy);
		//sprite->FrameIndex() = frameIndex;
		if (drawOrder != sprite->GetDrawOrder())
		{
			std::function<void(void)> action = std::bind(&ChangeSprite::ChangeDrawOrder, sprite, drawOrder);
			std::function<void(void)> undo = std::bind(&ChangeSprite::ChangeDrawOrder, sprite, sprite->GetDrawOrder());

			ActionRecord::LogAction(action, undo, "Change Entity Sprite DrawOrder");
			action();
		}

		// Text
		tintColor = sprite->GetTint();
		ImGui::Text("Tint Color\t"); 
		ImGui::PushItemWidth(45);
		ImGui::SameLine(); ImGui::DragFloat("##rValue", &tintColor.r, 0.01f, 0.0f, 1.0f); // RILEY NOTE: Make smaller
		ImGui::SameLine(); ImGui::DragFloat("##gValue", &tintColor.g, 0.01f, 0.0f, 1.0f);
		ImGui::SameLine(); ImGui::DragFloat("##bValue", &tintColor.b, 0.01f, 0.0f, 1.0f);
		ImGui::SameLine(); ImGui::DragFloat("##aValue", &tintColor.a, 0.01f, 0.0f, 1.0f);
		ImGui::PopItemWidth();
		
		if (tintColor != sprite->GetTint())
		{
			// Drag float allows entering a value outside the range, so clamps
			tintColor.r = std::clamp(tintColor.r, 0.0f, 1.0f);
			tintColor.g = std::clamp(tintColor.g, 0.0f, 1.0f);
			tintColor.b = std::clamp(tintColor.b, 0.0f, 1.0f);
			tintColor.a = std::clamp(tintColor.a, 0.0f, 1.0f);

			std::function<void(void)> action = std::bind(&ChangeSprite::ChangeTintColor, sprite, tintColor);
			std::function<void(void)> undo = std::bind(&ChangeSprite::ChangeTintColor, sprite, sprite->GetTint()); // RILEY NOTE: These undos that get references probably won't undo it, as it'll just reference the new data when undo is called

			ActionRecord::LogAction(action, undo, "Change Entity Sprite Tint Color");
			action();
		}

		// Text
		spriteText = sprite->Text();
		ImGui::Text("Text\t"); ImGui::SameLine(); ImGui::InputText("##text", &spriteText);
		//sprite->FrameIndex() = frameIndex;
		if (spriteText != sprite->Text() && Input::KeyPressed(GLFW_KEY_ENTER))
		{
			std::function<void(void)> action = std::bind(&ChangeSprite::ChangeText, sprite, spriteText);
			std::function<void(void)> undo = std::bind(&ChangeSprite::ChangeText, sprite, sprite->Text()); // RILEY NOTE: These undos that get references probably won't undo it, as it'll just reference the new data when undo is called

			ActionRecord::LogAction(action, undo, "Change Entity Sprite Text");
			action();
		}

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
		if (source && (tex != source->GetTexture() || row != source->GetRows() || col != source->GetCols()))
		{

			SpriteSource* newSource = new SpriteSource(col, row, tex);
			sprite->GetSpriteSource() = newSource;
			sprite->SetMesh(FLEngine::Instance().Get<FLMeshManager>()->GetMesh(col, row));
		}

		ImGui::Text("Shadow");
		ImGui::SameLine();
		ImGui::Checkbox("##shadow", &sprite->Shadow());

		ImGui::Text("Shadow Offset");
		ImGui::SameLine();
		ImGui::DragFloat("##shadowOffsetx", &sprite->ShadowOffset().x, 0.01f, 0.0f, 0.0f);
		ImGui::SameLine();
		ImGui::DragFloat("##shadowOffsety", &sprite->ShadowOffset().y, 0.01f, 0.0f, 0.0f);

		ImGui::Text("Shadow Scale");
		ImGui::SameLine();
		ImGui::DragFloat("##shadowScalex", &sprite->ShadowScale().x, 0.01f, 0.0f, 0.0f);
		ImGui::SameLine();
		ImGui::DragFloat("##shadowScaley", &sprite->ShadowScale().y, 0.01f, 0.0f, 0.0f);

		ImGui::Separator();
	}
}

void ComponentViews::viewTilemap(ECS* ecs, EntityID obj)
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

void ComponentViews::viewTag(ECS* ecs, EntityID obj)
{

	if (obj && ecs->HasComponent<Tag>(obj))
	{
		struct ChangeTag
		{
			static void ChangeString(Tag* tag, std::string str)
			{
				tag->ETag() = str;
			}
		};

		Tag* eTag = &ecs->GetComponentFrommanager<Tag>(obj);
		ImGui::PushItemWidth(100);

		ImGui::Text("Object ID: "); ImGui::SameLine(); ImGui::Text(std::to_string((int)obj).c_str());
		ImGui::Separator();

		std::string str = eTag->ETag();
		ImGui::Text("Primary: "); ImGui::SameLine();
		ImGui::InputText("##tagP", &str);

		if (str != (std::string)eTag->ETag() && Input::KeyPressed(GLFW_KEY_ENTER))
		{
			std::function<void(void)> action = std::bind(&ChangeTag::ChangeString, eTag, str);
			std::function<void(void)> undo = std::bind(&ChangeTag::ChangeString, eTag, eTag->ETag());

			ActionRecord::LogAction(action, undo, "Change Entity Tag");
			action();
		}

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

void ComponentViews::viewPool(std::string_view component, ECS* ecs, EntityID obj)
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

		struct ChangePool
		{
			static void ChangeMax(Pool* pool, int max)
			{
				pool->PoolMax() = max;
			}

			static void ChangeType(AmmoPool* ammoP, AmmoType type)
			{
				ammoP->Type() = type;
			}
		};

		t = const_cast<char*>(type.c_str());
		ImGui::PushItemWidth(100);

		max = pool->PoolMax();
		ImGui::Text("Max"); ImGui::SameLine(); ImGui::Text(t);
		ImGui::SameLine(); ImGui::Text(const_cast<char*>(std::to_string(max).c_str()));
		//pool->PoolMax() = max;
		ImGui::Separator();

		if (pool->PoolMax() != max)
		{
			std::function<void(void)> action = std::bind(&ChangePool::ChangeMax, pool, max);
			std::function<void(void)> undo = std::bind(&ChangePool::ChangeMax, pool, pool->PoolMax());

			ActionRecord::LogAction(action, undo, "Change Entity PoolMax");
			action();
		}

		curr = pool->PoolCurr();
		ImGui::Text("Current"); ImGui::SameLine(); ImGui::Text(t);
		ImGui::SameLine(); ImGui::Text(const_cast<char*>(std::to_string(curr).c_str()));
		ImGui::Separator();

		if (component == "AmmoPool")
		{
			AmmoPool* ammoP = &ecs->GetComponentFrommanager<AmmoPool>(obj);
			ammoType = (int)ammoP->Type();
			std::string type;
			switch (ammoType)
			{
			case (int)AmmoType::aExplosive:
				type = "Explosive Ammo";
				break;
			case (int)AmmoType::aShield:
				type = "Shield Ammo";
				break;
			case (int)AmmoType::aSlow:
				type = "Slow Ammo";
				break;
			case (int)AmmoType::aNormal:
				type = "Normal Ammo";
				break;
			default:
				break;
			}
			char* ammo = const_cast<char*>(type.c_str());
			ImGui::Text("Type"); ImGui::SameLine(); ImGui::DragInt(ammo, &ammoType, (int)AmmoType::aType - 1);
			//ammoP->Type() = (AmmoType)ammoType;
			ImGui::Separator();

			if (ammoP->Type() != (AmmoType)ammoType)
			{
				std::function<void(void)> action = std::bind(&ChangePool::ChangeType, ammoP, (AmmoType)ammoType);
				std::function<void(void)> undo = std::bind(&ChangePool::ChangeType, ammoP, ammoP->Type());

				ActionRecord::LogAction(action, undo, "Change Ammo Type");
				action();
			}

		}

	}
}

void ComponentViews::viewChildren(ECS* ecs, EntityID obj)
{

	if (obj && ecs->HasComponent<Children>(obj))
	{
		Children* children = &ecs->GetComponentFrommanager<Children>(obj);
		ImGui::PushItemWidth(100);



		for (auto child : children->ChildrenID())
		{
			std::string name = ecs->EManager().Names(child);

			ImGui::Text("Name: "); ImGui::SameLine(); ImGui::Text(name.c_str());

			ImGui::Text("Child ID: "); ImGui::SameLine(); ImGui::Text(std::to_string(int(child)).c_str());
			ImGui::Separator();
		}

		ImGui::Button("Drop Archetype", { 100, 25 });
		if (ImGui::BeginDragDropTarget())
		{
			if (const ImGuiPayload* payload = ImGui::AcceptDragDropPayload("Content_Browser_Item"))
			{

				const char* mPath = (const char*)payload->Data;

				std::string tempPath(mPath);
				std::filesystem::path pathF(tempPath);
				if (pathF.extension() == ".json")
				{
					std::string dropName = pathF.filename().string();
					const char* itemPath = dropName.c_str();
					std::string path(itemPath);

					Children& childComponent = ecs->GetComponentFrommanager<Children>(obj);
					//Entity newObj = CreateEntity(ecs, pathF.replace_extension().filename().string());

					std::string fileP = "./Data/Objects/" + std::string(mPath);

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
							EntityID id = Scene::ReadObject(doc, ecs, pannel->mArchetypeECS, pathF.replace_extension().filename().string());

							// make this obj owner

							//ecs->mEntityManager.Add(id, id, "Owner");
							//Owner& owner = ecs->AddComponentTomanager<Owner>(newObj.ID());
							//owner.OwnerID(obj);


							childComponent.mChildrenID.push_back(id);
						}
					}


				}
				else
				{
					MessageBoxA(NULL, "The file type you submitted was not a .json\nPlease try again", "File Type", NULL);
				}

			}
		}
	}
}

void ComponentViews::viewOwner(ECS* ecs, EntityID obj)
{
	if (obj && ecs->HasComponent<Owner>(obj))
	{
		Owner* owner = &ecs->GetComponentFrommanager<Owner>(obj);
		ImGui::PushItemWidth(100);

		EntityID ownerID = owner->GetOwnerID();

		std::string name = ecs->EManager().Names(ownerID);

		ImGui::Text("Name: "); ImGui::SameLine(); ImGui::Text(name.c_str());

		ImGui::Text("Owner ID: "); ImGui::SameLine(); ImGui::Text(std::to_string(int(ownerID)).c_str());
	}
}

void ComponentViews::viewAnimation(ECS* ecs, EntityID obj)
{
	if (obj)
	{
		Animation* anim = &ecs->GetComponentFrommanager<Animation>(obj);
		ImGui::PushItemWidth(100);

	}
}

void ComponentViews::viewAnimator(ECS* ecs, EntityID obj)
{
	if (obj)
	{
		Animator* animator = &ecs->GetComponentFrommanager<Animator>(obj);
		ImGui::PushItemWidth(100);

		ImGui::Text("Animation: "); ImGui::SameLine();
		if (ImGui::BeginCombo("##Anis", selected.c_str()))
		{
			for (auto& ani : animator->mAnimations)
			{
				bool is_selected = (selected == ani.first);
				if (ImGui::Selectable(ani.first.c_str(), is_selected))
				{
					selected = ani.first;
					cycle = &ani.second;
				}
				if (is_selected)
					ImGui::SetItemDefaultFocus();
			}

			ImGui::EndCombo();
		}

		if (selected != "None" && cycle)
		{
			struct ChangeAnimation
			{
				static void ChangeFrame(Animator::AnimationCycle* cycle, int fc)
				{
					cycle->mFrameCount = fc;
				}

				static void ChangeDuration(Animator::AnimationCycle* cycle, float duration)
				{
					cycle->mFrameDuration = duration;
				}

				static void ChangeLooping(Animator::AnimationCycle* cycle, bool loop)
				{
					cycle->mIsLooping = loop;
				}

				static void ChangeReverse(Animator::AnimationCycle* cycle, bool rev)
				{
					cycle->mReversePlayback = rev;
				}

				static void ChangeStart(Animator::AnimationCycle* cycle, int sf)
				{
					cycle->mStartingFrame = sf;
				}
			};

			ImGui::Text("Frame Count: "); ImGui::SameLine();
			int fc = cycle->mFrameCount;
			ImGui::DragInt("##fc", &fc, 1, 0, 999);
			//cycle->mFrameCount = fc;

			if (cycle->mFrameCount != fc)
			{
				std::function<void(void)> action = std::bind(&ChangeAnimation::ChangeFrame, cycle, fc);
				std::function<void(void)> undo = std::bind(&ChangeAnimation::ChangeFrame, cycle, cycle->mFrameCount);

				ActionRecord::LogAction(action, undo, "Change Entity Animation Frame");

			}

			ImGui::Text("Frame Duration: "); ImGui::SameLine();
			float fd = cycle->mFrameDuration;
			ImGui::DragFloat("##fd", &cycle->mFrameDuration, 1.0f, 0, 999);

			if (cycle->mFrameDuration != fd)
			{
				std::function<void(void)> action = std::bind(&ChangeAnimation::ChangeDuration, cycle, fd);
				std::function<void(void)> undo = std::bind(&ChangeAnimation::ChangeDuration, cycle, cycle->mFrameDuration);

				ActionRecord::LogAction(action, undo, "Change Entity Frame Duration");
			}

			ImGui::Text("Is Looping: "); ImGui::SameLine();
			bool loop = cycle->mIsLooping;
			ImGui::Checkbox("##loop", &cycle->mIsLooping);

			if (cycle->mIsLooping != loop)
			{
				std::function<void(void)> action = std::bind(&ChangeAnimation::ChangeLooping, cycle, cycle->mIsLooping);
				std::function<void(void)> undo = std::bind(&ChangeAnimation::ChangeLooping, cycle, loop);

				ActionRecord::LogAction(action, undo, "Change Entity Animation Looping");
			}

			ImGui::Text("Reverse Playback: "); ImGui::SameLine();
			bool reverse = cycle->mReversePlayback;
			ImGui::Checkbox("##reverse", &cycle->mReversePlayback);

			if (cycle->mReversePlayback != reverse)
			{
				std::function<void(void)> action = std::bind(&ChangeAnimation::ChangeReverse, cycle, cycle->mReversePlayback);
				std::function<void(void)> undo = std::bind(&ChangeAnimation::ChangeReverse, cycle, reverse);

				ActionRecord::LogAction(action, undo, "Change Entity Animation Playback");
			}

			ImGui::Text("Starting Frame: "); ImGui::SameLine();
			int sf = cycle->mStartingFrame;
			ImGui::DragInt("##sf", &sf, 1, 0, 999);

			if (cycle->mStartingFrame != sf)
			{
				std::function<void(void)> action = std::bind(&ChangeAnimation::ChangeStart, cycle, sf);
				std::function<void(void)> undo = std::bind(&ChangeAnimation::ChangeStart, cycle, cycle->mStartingFrame);

				ActionRecord::LogAction(action, undo, "Change Entity Starting Frame");
				action();
			}


		}
	}
}

void ComponentViews::viewButton(ECS* ecs, EntityID obj)
{
	if (obj)
	{
		struct ChangeButton
		{
			static void ChangeOnHoverFuncs(Button* button, std::string funcNames)
			{
				button->SetOnHoverFuncsByName(funcNames);
			}

			static void ChangeOnHoldFuncs(Button* button, std::string funcNames)
			{
				button->SetOnHoldFuncsByName(funcNames);
			}

			static void ChangeOnReleaseFuncs(Button* button, std::string funcNames)
			{
				button->SetOnReleaseFuncsByName(funcNames);
			}
		};

		// Initializes
		Button* button = &ecs->GetComponentFrommanager<Button>(obj);
		ImGui::PushItemWidth(100);

		// Displays and reads hover functions -----------------------------------------------------------------
		// Func name lists
		onHoverFuncNames = button->GetOnHoverFuncNames();
		std::string oldOnHoverNames = onHoverFuncNames;

		// Set up bools
		const std::vector<std::string>& buttonFuncNames = ButtonFunction::GetFuncNames(); // Hover funcs
		const std::vector<std::string>& currOnHoverFunctions = button->GetOnHoverFuncNamesVec(); // Funcs button has
		if (hasHoverFuncBools.size() != buttonFuncNames.size()) // Resizes if needed
		{
			hasHoverFuncBools.resize(buttonFuncNames.size(), false);
		}
		
		for (int i = 0; i < buttonFuncNames.size(); i++) // For each of the hover functions
		{
			// If the button has the function
			if (std::find(currOnHoverFunctions.begin(), currOnHoverFunctions.end(), buttonFuncNames[i]) != currOnHoverFunctions.end())
			{
				hasHoverFuncBools[i] = true; // Set bool for function to true
			}
			else
			{
				hasHoverFuncBools[i] = false; // Does not have function, set false
			}
		}

		// Select menu for functions
		ImGui::Text("On Hover: ");
		ImGui::SameLine();
		ImGui::PushItemWidth(250);
		std::vector<std::string> checkOnHoverFunctions = button->GetOnHoverFuncNamesVec(); // Funcs button has
		if (ImGui::BeginCombo(" ", oldOnHoverNames.data()))
		{
			for (int i = 0; i < buttonFuncNames.size(); i++)
			{
				bool tempHasFunc = hasHoverFuncBools[i]; // Doesn't convert into a reference well, so uses a temp
				if (ImGui::Checkbox(buttonFuncNames[i].data(), &tempHasFunc)) // If box just checked
				{
					hasHoverFuncBools[i] = tempHasFunc;
					if (tempHasFunc) // If checked, adds function
					{
						// If function not already assigned
						if (std::find(checkOnHoverFunctions.begin(), checkOnHoverFunctions.end(), buttonFuncNames[i]) == checkOnHoverFunctions.end())
						{
							checkOnHoverFunctions.push_back(buttonFuncNames[i]); // Adds function
						}
					}
					else
					{
						// Removes function RILEY NOTE: Function should be there, but may break if it isn't
						checkOnHoverFunctions.erase(std::find(checkOnHoverFunctions.begin(), checkOnHoverFunctions.end(), buttonFuncNames[i]));
					}
				}
			}
			ImGui::EndCombo();
		}
		//ImGui::Separator();

		ImGui::PopItemWidth();

		/*ImGui::ListBox() try this if you want to*/
		if (currOnHoverFunctions != checkOnHoverFunctions)
		{
			// Overwrites func names with new names
			onHoverFuncNames.clear();
			JsonHelper::StringListToString(onHoverFuncNames, checkOnHoverFunctions);

 			std::function<void(void)> action = std::bind(&ChangeButton::ChangeOnHoverFuncs, button, onHoverFuncNames);
			std::function<void(void)> undo = std::bind(&ChangeButton::ChangeOnHoverFuncs, button, oldOnHoverNames);

			ActionRecord::LogAction(action, undo, "Change Entity Button On Hover Funcs");
			action();
		}

		// Displays and reads hold functions ------------------------------------------------------------------------------------
		// Func name lists

		onHoldFuncNames = button->GetOnHoldFuncNames();
		std::string oldOnHoldNames = onHoldFuncNames;

		// Set up bools
		const std::vector<std::string>& currOnHoldFunctions = button->GetOnHoldFuncNamesVec(); // Funcs button has
		if (hasHoldFuncBools.size() != buttonFuncNames.size()) // Resizes if needed
		{
			hasHoldFuncBools.resize(buttonFuncNames.size(), false); // Note: resuses button func names, as they can be on any button state
		}

		for (int i = 0; i < buttonFuncNames.size(); i++) // For each of the Hold functions
		{
			// If the button has the function
			if (std::find(currOnHoldFunctions.begin(), currOnHoldFunctions.end(), buttonFuncNames[i]) != currOnHoldFunctions.end())
			{
				hasHoldFuncBools[i] = true; // Set bool for function to true
			}
			else
			{
				hasHoldFuncBools[i] = false; // Does not have function, set false
			}
		}

		// Select menu for functions
		ImGui::Text("On Hold: ");
		ImGui::SameLine();
		ImGui::PushItemWidth(250);
		std::vector<std::string> checkOnHoldFunctions = button->GetOnHoldFuncNamesVec(); // Funcs button has
		if (ImGui::BeginCombo("  ", oldOnHoldNames.data()))
		{
			for (int i = 0; i < buttonFuncNames.size(); i++)
			{
				bool tempHasFunc = hasHoldFuncBools[i]; // Doesn't convert into a reference well, so uses a temp
				if (ImGui::Checkbox(buttonFuncNames[i].data(), &tempHasFunc)) // If box just checked
				{
					hasHoldFuncBools[i] = tempHasFunc;
					if (tempHasFunc) // If checked, adds function
					{
						// If function not already assigned
						if (std::find(checkOnHoldFunctions.begin(), checkOnHoldFunctions.end(), buttonFuncNames[i]) == checkOnHoldFunctions.end())
						{
							checkOnHoldFunctions.push_back(buttonFuncNames[i]); // Adds function
						}
					}
					else
					{
						// Removes function RILEY NOTE: Function should be there, but may break if it isn't
						checkOnHoldFunctions.erase(std::find(checkOnHoldFunctions.begin(), checkOnHoldFunctions.end(), buttonFuncNames[i]));
					}
				}
			}
			ImGui::EndCombo();
		}



		ImGui::PopItemWidth();

		/*ImGui::ListBox() try this if you want to*/
		if (currOnHoldFunctions != checkOnHoldFunctions)
		{
			// Overwrites func names with new names
			onHoldFuncNames.clear();
			JsonHelper::StringListToString(onHoldFuncNames, checkOnHoldFunctions);

			std::function<void(void)> action = std::bind(&ChangeButton::ChangeOnHoldFuncs, button, onHoldFuncNames);
			std::function<void(void)> undo = std::bind(&ChangeButton::ChangeOnHoldFuncs, button, oldOnHoldNames);

			ActionRecord::LogAction(action, undo, "Change Entity Button On Hold Funcs");
			action();
		}

		// Displays and reads release functions ---------------------------------------
		onReleaseFuncNames = button->GetOnReleaseFuncNames();
		std::string oldOnReleaseNames = onReleaseFuncNames;



		// Set up bools
		const std::vector<std::string>& currOnReleaseFunctions = button->GetOnReleaseFuncNamesVec(); // Funcs button has
		if (hasReleaseFuncBools.size() != buttonFuncNames.size()) // Resizes if needed
		{
			hasReleaseFuncBools.resize(buttonFuncNames.size(), false); // Note: resuses button func names, as they can be on any button state
		}

		for (int i = 0; i < buttonFuncNames.size(); i++) // For each of the Release functions
		{
			// If the button has the function
			if (std::find(currOnReleaseFunctions.begin(), currOnReleaseFunctions.end(), buttonFuncNames[i]) != currOnReleaseFunctions.end())
			{
				hasReleaseFuncBools[i] = true; // Set bool for function to true
			}
			else
			{
				hasReleaseFuncBools[i] = false; // Does not have function, set false
			}
		}

		// Select menu for functions
		ImGui::Text("On Release: ");
		ImGui::SameLine();
		ImGui::PushItemWidth(250);
		std::vector<std::string> checkOnReleaseFunctions = button->GetOnReleaseFuncNamesVec(); // Funcs button has
		if (ImGui::BeginCombo("   ", oldOnReleaseNames.data()))
		{
			for (int i = 0; i < buttonFuncNames.size(); i++)
			{
				bool tempHasFunc = hasReleaseFuncBools[i]; // Doesn't convert into a reference well, so uses a temp
				if (ImGui::Checkbox(buttonFuncNames[i].data(), &tempHasFunc)) // If box just checked
				{
					hasReleaseFuncBools[i] = tempHasFunc;
					if (tempHasFunc) // If checked, adds function
					{
						// If function not already assigned
						if (std::find(checkOnReleaseFunctions.begin(), checkOnReleaseFunctions.end(), buttonFuncNames[i]) == checkOnReleaseFunctions.end())
						{
							checkOnReleaseFunctions.push_back(buttonFuncNames[i]); // Adds function
						}
					}
					else
					{
						// Removes function RILEY NOTE: Function should be there, but may break if it isn't
						checkOnReleaseFunctions.erase(std::find(checkOnReleaseFunctions.begin(), checkOnReleaseFunctions.end(), buttonFuncNames[i]));
					}
				}
			}
			ImGui::EndCombo();
		}



		ImGui::PopItemWidth();

		/*ImGui::ListBox() try this if you want to*/
		if (currOnReleaseFunctions != checkOnReleaseFunctions)
		{
			// Overwrites func names with new names
			onReleaseFuncNames.clear();
			JsonHelper::StringListToString(onReleaseFuncNames, checkOnReleaseFunctions);

			std::function<void(void)> action = std::bind(&ChangeButton::ChangeOnReleaseFuncs, button, onReleaseFuncNames);
			std::function<void(void)> undo = std::bind(&ChangeButton::ChangeOnReleaseFuncs, button, oldOnReleaseNames);

			ActionRecord::LogAction(action, undo, "Change Entity Button On Release Funcs");
			action();
		}
	}
}

void ComponentViews::viewLightSource(ECS* ecs, EntityID obj)
{
	if (obj && ecs->HasComponent<LightSource>(obj))
	{
		LightSource& light = ecs->GetComponentFrommanager<LightSource>(obj);
		
		// Light type
		ImGui::Text("Is On");
		ImGui::SameLine();
		ImGui::Checkbox("##PointLight", &light.IsOn());

		ImGui::Text("Has Offset");
		ImGui::SameLine();
		ImGui::Checkbox("##PointLightOffset", &light.HasOffset());
		
		ImGui::Text("Radius");
		ImGui::SameLine();
		ImGui::PushItemWidth(250);
		float& radius = light.Radius();
		ImGui::DragFloat("##PointLightRadius", &radius, 0.1f, 0.0f, 1000.0f);
		ImGui::PopItemWidth();

		ImGui::Text("Intensity");
		ImGui::SameLine();
		ImGui::PushItemWidth(250);
		int& intensity = light.Intensity();
		ImGui::DragInt("##PointLightIntensity", &intensity, 1, 0, 1000);
		ImGui::PopItemWidth();
		
		
		ImGui::Text("Color");
		ImGui::SameLine();
		ImGui::PushItemWidth(250);
		glm::vec4& color = light.Color();
		ImGui::ColorEdit3("##PointLightColor", &color[0]);
		ImGui::PopItemWidth();

		ImGui::Text("Ambience (effects all lights)");
		ImGui::SameLine();
		ImGui::PushItemWidth(250);
		float& ambience = FLEngine::Instance().Get<FLNavigationMesh>()->GetPolymap()->GetAmbience();
		ImGui::DragFloat("##Ambience", &ambience, 0.1f, 0.0f, 1.0f);

		ImGui::Text("Point");
		ImGui::SameLine();
		bool isPoint = light.PointLight();
		if (ImGui::Button("##PointLightButton", ImVec2(50, 20)))
		{
			isPoint = !isPoint;
			light.SetPointLight(isPoint);
		}

		ImGui::Text("Siren");
		ImGui::SameLine();
		bool& isSiren = light.Siren();
		ImGui::Checkbox("##Siren", &isSiren);
		
		
		
	}
}

void ComponentViews::viewAudio(ECS* ecs, EntityID obj)
{
	if (obj && ecs->HasComponent<Audio>(obj))
	{
		//struct ChangeAudio {


		//};

		Audio& au = ecs->GetComponentFrommanager<Audio>(obj);
		ImGui::PushItemWidth(100);

		// GOID view (read only)
		ImGui::Text("Wwise GOID"); ImGui::SameLine; ImGui::Text(std::to_string(static_cast<int>(au.GO_ID())).c_str());

		// GO Name
		ImGui::PushItemWidth(200);
		std::string checkGOName = au.GetGOName().data();

		ImGui::Text("GO Name"); ImGui::SameLine(); ImGui::InputText("##GOName", &checkGOName); // Displays
		if (au.GetGOName() != checkGOName && Input::KeyPressed(GLFW_KEY_ENTER)  // If name changed
			&& checkGOName != "" && checkGOName != " ") // If name valid
		{
			au.SetGOName(checkGOName); // Sets new GO name
		}

		// Anim event name
		std::string checkAnimEventName = au.GetAnimEventName().data();

		if (checkAnimEventName.empty())
		{
			checkAnimEventName = " "; // Adds a space if empty, to work with ImGui
		}

		ImGui::Text("Animation Audio"); ImGui::SameLine(); 
		ImGui::InputText("##animEventName", &checkAnimEventName); // Displays

		if (au.GetAnimEventName() != checkAnimEventName && Input::KeyPressed(GLFW_KEY_ENTER) // if name changed
			&& checkAnimEventName != " ") // Ensures it's not just the added space
		{
			au.SetAnimEventName(checkAnimEventName); //  Sets name
		}
		ImGui::PopItemWidth();

		// Animation audio play frames
		std::string currPlayOnFrames = au.GetPlayFrames();
		std::string checkPlayOnFrames = currPlayOnFrames;

		if (checkPlayOnFrames.empty())
		{
			checkPlayOnFrames = " "; // Adds a space if empty, to work with ImGui
		}

		ImGui::Text("Play on Frames"); ImGui::SameLine(); ImGui::InputText("##playOn", &checkPlayOnFrames); // Displays
		if (currPlayOnFrames != checkPlayOnFrames && Input::KeyPressed(GLFW_KEY_ENTER)
			&& checkAnimEventName != " ") // Ensures it's not just the added space
		{
			au.SetPlayFrames(checkPlayOnFrames);
		}
	}
}

void ComponentViews::viewCollider(std::string_view component, ECS* ecs, EntityID obj)
{

	if (obj && ecs->HasComponent<Transform>(obj))
	{
		Collider* col = NULL;

		if (component == "Collider")
		{
			col = &ecs->GetComponentFrommanager<Collider>(obj);
		}
		if (component == "ColliderHurt")
		{
			col = &ecs->GetComponentFrommanager<ColliderHurt>(obj);
		}
		if (component == "ColliderEnvironment")
		{
			col = &ecs->GetComponentFrommanager<ColliderEnvironment>(obj);
		}
		ImGui::PushItemWidth(100);



		colType = (int)col->Type();
		std::string type;
		switch (colType)
		{
		case (int)ColliderType::Circle:
			type = "Circle";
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
		case (int)ColliderType::Line:
			type = "Line";
		default:
			break;
		}

		struct ChangeCollider
		{
			static void ChangeType(ColliderPtr col, ColliderType colType)
			{
				col->Type() = colType;
			}

			static void ChangePos(ColliderPtr col, vector2D newPos)
			{
				col->Translation() = newPos;
			}

			static void ChangeOffset(ColliderPtr col, vector2D newOfst)
			{
				col->Offset() = newOfst;
			}

			static void ChangeScale(ColliderPtr col, vector2D newScale)
			{
				col->Scale() = newScale;
			}
		};

		char* c = const_cast<char*>(type.c_str());
		ImGui::Text("Type"); ImGui::SameLine();
		ImGui::DragInt(c, &colType, 1.0f, 0, (int)(ColliderType::Max) - 1);
		//col->Type() = (ColliderType)colType;
		//ImGui::Separator();

		if (col->Type() != (ColliderType)colType)
		{
			std::function<void(void)> action = std::bind(&ChangeCollider::ChangeType, col, (ColliderType)colType);
			std::function<void(void)> undo = std::bind(&ChangeCollider::ChangeType, col, col->Type());

			ActionRecord::LogAction(action, undo, "Change Entity Collider Type");

			action();
		}

		const vector2D* pos = &col->Translation();
		cPosX = pos->_x; cPosY = pos->_y;
		ImGui::Text("Position\t"); ImGui::SameLine(); ImGui::Text("X"); ImGui::SameLine(); ImGui::DragFloat("##posx", &cPosX);
		ImGui::SameLine(); ImGui::Text("Y"); ImGui::SameLine(); ImGui::DragFloat("##posy", &cPosY);
		vector2D newPos(cPosX, cPosY);
		//col->Translation() = newPos;

		if (col->Translation() != newPos)
		{
			std::function<void(void)> action = std::bind(&ChangeCollider::ChangePos, col, newPos);
			std::function<void(void)> undo = std::bind(&ChangeCollider::ChangePos, col, col->Translation());

			ActionRecord::LogAction(action, undo, "Change Entity Collider Position");

			action();
		}

		const vector2D* offset = &col->Offset();
		offsetX = offset->_x; offsetY = offset->_y;
		ImGui::Text("Offset\t"); ImGui::SameLine(); ImGui::Text("X"); ImGui::SameLine(); ImGui::DragFloat("##offsetx", &offsetX);
		ImGui::SameLine(); ImGui::Text("Y"); ImGui::SameLine(); ImGui::DragFloat("##offsety", &offsetY);
		vector2D newOfst(offsetX, offsetY);
		//col->Offset() = newOfst;

		if (col->Offset() != newOfst)
		{
			std::function<void(void)> action = std::bind(&ChangeCollider::ChangeOffset, col, newOfst);
			std::function<void(void)> undo = std::bind(&ChangeCollider::ChangeOffset, col, col->Offset());

			ActionRecord::LogAction(action, undo, "Change Entity Collider Offset");

			action();
		}

		const vector2D* scale = &col->Scale();
		cScaleX = scale->_x; cScaleY = scale->_y;
		ImGui::Text("Scale\t\t\t"); ImGui::SameLine(); ImGui::Text("X"); ImGui::SameLine(); ImGui::DragFloat("##scalex", &cScaleX);
		ImGui::SameLine(); ImGui::Text("Y"); ImGui::SameLine(); ImGui::DragFloat("##scaley", &cScaleY);
		vector2D newScale(cScaleX, cScaleY);
		//col->Scale() = newScale;

		//if a change is made
		if (col->Scale() != newScale)
		{
			std::function<void(void)> action = std::bind(&ChangeCollider::ChangeScale, col, newScale);
			std::function<void(void)> undo = std::bind(&ChangeCollider::ChangeScale, col, col->Scale());

			ActionRecord::LogAction(action, undo, "Change Entity Collider Scale");

			action();
		}
	}
}