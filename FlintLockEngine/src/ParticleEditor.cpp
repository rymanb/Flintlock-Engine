
//------------------------------------------------------------------------------
//
// File Name:	ParticleEditor.cpp
// Author(s):	Ryman Barnett
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------#include "stdafx.h"

#include "stdafx.h"
#include "ParticleEditor.h"
#include "BTBranch.h"
#include "FLEntityFactory.h"
#include "FLEngine.h"
#include "FLGraphics.h"
#include "FLBranchFactory.h"
#include "TransformMod.h"
#include "LifetimeMod.h"
#include "PhysicsMod.h"
#include "AlphaMod.h"
#include "SizeMod.h"
#include "FLParticleComponentFactory.h"
#include "FLSpriteSourceManager.h"
#include "ParticleSettings.h"
#include "FLCameraController.h"
#include "FLRenderer.h"
#include "FLShaderManager.h"
#include "RotationMod.h"
#include "FLMeshManager.h"
#include "TintMod.h"
#include "PulseMod.h"
#include "AnimationMod.h"
#define GLFW_EXPOSE_NATIVE_WIN32
#include <GLFW/glfw3native.h>

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/glm/gtx/matrix_decompose.hpp>

static bool show = true;


bool DecomposeTransformPE(const glm::mat4& transform, glm::vec3& translation, glm::vec3& rotation, glm::vec3& scale)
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

inline bool ends_with(std::string const& value, std::string const& ending)
{
	if (ending.size() > value.size()) return false;
	return std::equal(ending.rbegin(), ending.rend(), value.rbegin());
}

// function addapted from The Cherno Game Engine series 
std::string OpenFilePE(const char* filter)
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

ParticleEditor::ParticleEditor(ImGuiPannel* pannel)
{
	GLFWwindow* window = glfwGetCurrentContext();
	int winWidth, winHeight;
	glfwGetWindowSize(window, &winWidth, &winHeight);
	mWidth = static_cast<float>(winWidth);
	mHeight = static_cast<float>(winHeight);
	m_frameBuffer = FrameBuffer(winWidth, winHeight);

	m_camera = Camera();
	
	m_pannel = pannel;

	
}

ParticleEditor::~ParticleEditor()
{
}

void ParticleEditor::loadParticle(std::string filename, EntityID id)
{
	std::string path = filename;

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
		if (!doc.HasParseError() && doc.HasMember("ParticleComponents"))
		{

			//type = doc["branchType"].GetString();


			rapidjson::Value& list = doc["ParticleComponents"];  // Object array
			// Read it into object

			if (list.IsArray())
			{
				// Read the components
				for (rapidjson::SizeType i = 0; i < list.Size(); i++)
				{
					if (list[i].IsObject())
						// Check object type to read
						if (list[i].IsObject()) {
							std::string type = list[i]["type"].GetString();
							rapidjson::Value& component = list[i];
							if (list[i].IsObject())
							{
								FLParticleComponentFactory* factory = FLEngine::Instance().Get<FLParticleComponentFactory>();

								if (factory->Has(type))
								{
									ParticleComponent* newComponent = factory->Create(type);

									newComponent->SetParent(&ecs->GetComponentFrommanager<ParticleEmitter>(id));
									newComponent->Read(component);

									ParticleEmitter& emitter = ecs->GetComponentFrommanager<ParticleEmitter>(id);
									emitter.AddParticleComponent(newComponent);

									//Trace::log("Added: " + (std::string)newComponent.Name() + "to entity with ID " + std::to_string((int)entity->ID()) + ", " + entity->Name());
								}
							}
						}
				}
			}
		}
	}
}

void ParticleEditor::Render()
{
	//glm::vec2 old = FLEngine::Instance().Get<FLCameraController>()->GetMainCamera()->GetTranslationVec3();
	FLEngine::Instance().Get<FLCameraController>()->GetMainCamera()->SetTranslationXY(0, 0);
	FLEngine::Instance().Get<FLCameraController>()->GetMainCamera()->SetZoomXY(0.75, 0.75);
	if (!ecs)
	{
		ecs = new ECS();
		ecsA = new ECSArchetype;

		ecs->Init();
		ecsA->Init();

		static Scene* scene = new Scene();
		scene->mInternalECS = ecs;
		scene->mArchetypeECS = ecsA;

		ecs->SetParent(scene);
		ecsA->SetParent(scene);

		FLEntityFactory::Build(ecs, "ParticleBkg");

	}



	GLFWwindow* window = glfwGetCurrentContext();
	int winWidth, winHeight;
	glfwGetWindowSize(window, &winWidth, &winHeight);

	glm::vec2 newDimensions(winWidth, winHeight);
	if (glm::vec2(mWidth, mHeight) != newDimensions)
	{

			if (m_frameBuffer.GetDimensions() != newDimensions)
			{
				m_frameBuffer.Resize(newDimensions);
			}
		
	}

	mWidth = newDimensions.x;
	mHeight = newDimensions.y;

	ImGuiWindowClass window_class1;
	ImGui::SetNextWindowClass(&window_class1);

	bool rend = false;
	if (show)
	{
		ImGuiWindowFlags window_flags;
		if (fullscreen)
		{
			window_flags = ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove;
			window_flags |= ImGuiWindowFlags_MenuBar;
		}
		else
		{
			window_flags = ImGuiWindowFlags_MenuBar;
		}
		if (fullscreen)
		{
			const ImGuiViewport* viewport = ImGui::GetMainViewport();
			ImGui::SetNextWindowPos(viewport->WorkPos);
			ImGui::SetNextWindowSize(viewport->WorkSize);
			ImGui::SetNextWindowViewport(viewport->ID);
		}
		ImGui::Begin("Particle Editor", &show, window_flags);
		// Submit the DockSpace
		ImGuiIO& io = ImGui::GetIO();
		ImGuiStyle& style = ImGui::GetStyle();
		style.WindowMinSize.x = 370.0f;
		ImGuiID dockSpace1 = ImGui::GetID("PE");




		
		//if (ImGui::IsWindowFocused()) { rend = true; }
		rend = true;
		
		ImGui::DockSpace(dockSpace1);
		style.WindowMinSize.x = 32.0f;

		// file 
		ImGui::BeginMenuBar();

		if (ImGui::BeginMenu("Open"))
		{
			if (ImGui::MenuItem("Particle File"))
			{
				std::string path = OpenFilePE("Particle Files (*.json)\0*.json\0");
				if (path != "")
				{

					// Open file
					Stream file;
					std::string filename = std::string("./Data/Objects/") + "ParticleTemplate.json";
					file.Open(filename);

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

							std::string file = path.substr(path.find_last_of("\\") + 1);
							file = file.substr(0, file.find_last_of("."));
							Entity newObj = FLEntityFactory::Create(ecs, file);
							rapidjson::Value& list = doc["components"];
							// Read it into object
							ecs->Read(&newObj, list);
							ecs->EManager().Add(newObj.ID(), newObj.Name(), "");



							ecs->GetComponentFrommanager<ParticleEmitter>(newObj.ID()).mInternalComponents.clear();

							loadParticle(path, newObj.ID());

							newObj.Get<Transform>().Translation() = { 0, 0 };
							
							ecs->GetComponentFrommanager<ParticleEmitter>(newObj.ID()).ReadSprite();

							newObj.Init();
						}

						file.Close();
					}
				}
			}

			ImGui::EndMenu();
		}


		if (ImGui::BeginMenu("Save"))
		{
			if (m_selectedEmitter)
			{
				if (ImGui::MenuItem("Selected Particle"))
				{

					std::string fileP = "./Data/ParticleBehaviours/" + ecs->EManager().Names(m_selectedEmitter->ID()) + ".json";


					Stream file;
					file.OpenTruc(fileP);

					rapidjson::StringBuffer sb;
					rapidjson::PrettyWriter<rapidjson::StringBuffer> writer(sb);






					writer.StartObject();


					writer.Key("ParticleComponents");
					writer.StartArray();

					for (auto c : m_selectedEmitter->mInternalComponents)
					{
						writer.StartObject();
						c->Write(writer);
						writer.EndObject();
					}

					writer.EndArray();
					writer.EndObject();


					file.WriteToken(sb.GetString());

					file.Close();
				}
			}

			ImGui::EndMenu();
		}


			
		if (ImGui::BeginMenu("Back to Editor"))
		{
			m_pannel->showParticleEditor = false;
			
			ImGui::EndMenu();
		}

		if (ImGui::BeginMenu("Options"))
		{
			if (ImGui::MenuItem("Toggle Fullscreen"))
				fullscreen = !fullscreen;

			ImGui::EndMenu();
		}
		

		ImGui::EndMenuBar();

		ImGui::End();



		ImGui::Begin("Emitter Systems");
		rend = true; 
		for (auto& ent : ecs->EManager().EntityList())
		{
			if (ecs->HasComponent<ParticleEmitter>(ent.first))
			{
				if (ImGui::TreeNodeEx(ent.second.c_str(), ImGuiTreeNodeFlags_Leaf))
				{
					if (ImGui::IsItemClicked())
					{
						m_selectedEmitter = &ecs->GetComponentFrommanager<ParticleEmitter>(ent.first);

					}
					ImGui::TreePop();
				}

				// ON RIGHT CLICK MAKE DROP DOWN MENU TO delete
				if (ImGui::BeginPopupContextWindow())
				{
					if (ImGui::Selectable("Delete"))
					{
						ecs->DestroyEntity(ent.first);
						m_selectedEmitter = nullptr;
					}
					ImGui::EndPopup();
				}
			}
		}
		
		if (ecs->EManager().EntityList().size() == 0)
		{
			ImGui::Text("No Emitters");
		}
		
		ImGui::Separator();
		ImVec2 ObjbuttonSize({ 0.5f * ImGui::GetWindowSize().x, 30 });
		ImGui::SetCursorPosX((ImGui::GetWindowSize().x / 2) - (ObjbuttonSize.x / 2));
		if (ImGui::Button("Add Emitter", ObjbuttonSize))
		{
			std::string path = std::string("./Data/Objects/") + "ParticleTemplate.json";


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
					Entity newObj = FLEntityFactory::Create(ecs, "Emitter");
					rapidjson::Value& list = doc["components"];
					// Read it into object
					ecs->Read(&newObj, list);
					ecs->EManager().Add(newObj.ID(), newObj.Name(), "");

					newObj.Get<Transform>().Translation() = { 0, 0 };

					newObj.Init();

					//m_emitter.push_back(&ecs->GetComponentFrommanager<ParticleEmitter>(newObj.ID()));

				}

				file.Close();
			}
		}


		
		ImGui::End();


		ImGui::Begin("Emitter Settings");
		if (ImGui::IsWindowFocused()) { rend = true; }
		if (!m_selectedEmitter)
		{
			ImGui::Text("No Emitter Selected");
		}
		else
		{
			std::string name = ecs->EManager().Names(m_selectedEmitter->ID());
			//if (name.empty())
			//{
			//	name = "Deez";
			//}
			ImGui::Text("Name: ");
			ImGui::SameLine();
			ImGui::InputText("##name", &name, 64);
			if (name.empty()) // Makes the name a placeholder (setting an empty name likely causes a crash when imgui tries to draw the name later)
			{
				name = "Deez";
			}
			ecs->EManager().UpdateName(m_selectedEmitter->ID(), name);
			
			
			ImGui::Separator();
			ImGuiTreeNodeFlags flags = ImGuiTreeNodeFlags_DefaultOpen | ImGuiTreeNodeFlags_Framed | ImGuiTreeNodeFlags_AllowItemOverlap | ImGuiTreeNodeFlags_OpenOnArrow | ImGuiTreeNodeFlags_FramePadding;
			flags |= ImGuiTreeNodeFlags_OpenOnDoubleClick;
			flags |= ImGuiTreeNodeFlags_SpanAvailWidth;
			ImGuiIO& io = ImGui::GetIO();
			auto boldFont = io.Fonts->Fonts[0];
			boldFont->FontSize = 17.0f;

			// go through each component in selected enetity
			for (auto* component : m_selectedEmitter->mInternalComponents)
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

				//pannel->setButtonColor(ImVec4{ 0.5f,0,0,1.0f });
				ImGui::PopFont();
				// delete button
				if (ImGui::Button("X", ImVec2{ lineHeight, lineHeight }))
				{
					m_selectedEmitter->mInternalComponents.erase(std::find(m_selectedEmitter->mInternalComponents.begin(), m_selectedEmitter->mInternalComponents.end(), component));
					component = NULL;

				}
				//pannel->resetButtonColor();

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
						ImGui::PushItemWidth(100);
						if (component->Name() == "TransformMod")
						{
							TransformMod* t = (TransformMod*)component;
							ImGui::Text("Offset");
							ImGui::DragFloat("##Offsetx", &t->mOffset.x, 0.1f, 0.0f, 0.0f, "%.1f");
							ImGui::SameLine();
							ImGui::DragFloat("##Offsety", &t->mOffset.y, 0.1f, 0.0f, 0.0f, "%.1f");
							
							ImGui::Text("Follow Source");
							ImGui::Checkbox("##Follow", &t->mFollowParent);
							
							ImGui::Text("Type");
							// drop down menu
							// turn t->mType into a string using magic_enum
							std::string_view type = magic_enum::enum_name(t->mType);
							if (ImGui::BeginCombo("##Type", type.data()))
							{
								if (ImGui::Selectable("Circle"))
								{
									t->mType = TransformMod::CIRCLE;
								}
								if (ImGui::Selectable("Point"))
								{
									t->mType = TransformMod::POINT;
								}
								if (ImGui::Selectable("Line"))
								{
									t->mType = TransformMod::LINE;
								}
								if (ImGui::Selectable("Donut"))
								{
									t->mType = TransformMod::DONUT;
								}
								if (ImGui::Selectable("Rect"))
								{
									t->mType = TransformMod::RECT;
								}
								ImGui::EndCombo();
							}

							if (type == "CIRCLE")
							{
								ImGui::Text("Radius");
								ImGui::DragFloat("##Radius", &t->mCircle.radius, 0.1f, 0.0f, 0.0f, "%.1f");
							}
							else if (type == "LINE")
							{
								ImGui::Text("Point1");
								ImGui::DragFloat("##Lengthx1", &t->mLine.point1.x, 0.1f, 0.0f, 0.0f, "%.1f");
								ImGui::SameLine();
								ImGui::DragFloat("##Lengthy1", &t->mLine.point1.y, 0.1f, 0.0f, 0.0f, "%.1f");
								ImGui::Text("Point2");
								ImGui::DragFloat("##Lengthx2", &t->mLine.point2.x, 0.1f, 0.0f, 0.0f, "%.1f");
								ImGui::SameLine();
								ImGui::DragFloat("##Lengthy2", &t->mLine.point2.y, 0.1f, 0.0f, 0.0f, "%.1f");
							}
							else if (type == "POINT")
							{
								ImGui::Text("Point");
								ImGui::DragFloat("##Pointx", &t->mPoint.point.x, 0.1f, 0.0f, 0.0f, "%.1f");
								ImGui::SameLine();
								ImGui::DragFloat("##Pointy", &t->mPoint.point.y, 0.1f, 0.0f, 0.0f, "%.1f");

							}
							else if(type == "DONUT")
							{
								ImGui::Text("Radius1");
								ImGui::SameLine();
								ImGui::DragFloat("##radius1", &t->mDonut.radius1, 0.1f, 0.0f, 0.0f, "%.1f");
								ImGui::Text("Radius2");
								ImGui::SameLine();
								ImGui::DragFloat("##radius2", &t->mDonut.radius2, 0.1f, 0.0f, 0.0f, "%.1f");
							}
							else if (type == "RECT")
							{
								ImGui::Text("x1");
								ImGui::SameLine();
								ImGui::DragFloat("##x1", &t->mRect.x1, 0.1f, 0.0f, 0.0f, "%.1f");
								ImGui::Text("x2");
								ImGui::SameLine();
								ImGui::DragFloat("##x2", &t->mRect.x2, 0.1f, 0.0f, 0.0f, "%.1f");
								ImGui::Text("y1");
								ImGui::SameLine();
								ImGui::DragFloat("##y1", &t->mRect.y1, 0.1f, 0.0f, 0.0f, "%.1f");
								ImGui::Text("y2");
								ImGui::SameLine();	
								ImGui::DragFloat("##y2", &t->mRect.y2, 0.1f, 0.0f, 0.0f, "%.1f");
							}
							
							
						}
						else if (component->Name() == "LifetimeMod")
						{
							LifetimeMod* l = (LifetimeMod*)component;
							ImGui::Text("Max Lifetime");
							ImGui::SameLine();
							ImGui::DragFloat("##MaxLifetime", &l->mMaxValue, 0.1f, 0.0f, 0.0f, "%.1f");
							
							ImGui::Text("Min Lifetime");
							ImGui::SameLine();
							ImGui::DragFloat("##MinLifetime", &l->mMinValue, 0.1f, 0.0f, 0.0f, "%.1f");
							
							ImGui::Text("Randomize");
							ImGui::SameLine();
							ImGui::Checkbox("##Randomize", &l->mRandomize);
							
						}
						else if (component->Name() == "PhysicsMod")
						{
							PhysicsMod* p = (PhysicsMod*)component;
							ImGui::Text("Start Speed");
							ImGui::SameLine();
							ImGui::DragFloat("##Start Speed", &p->mStartSpeed, 0.1f, 0.0f, 0.0f, "%.1f");
							
							
							ImGui::Text("End Speed");
							ImGui::SameLine();
							ImGui::DragFloat("##End Speed", &p->mEndSpeed, 0.1f, 0.0f, 0.0f, "%.1f");

							ImGui::Text("AccelerationX");
							ImGui::SameLine();
							ImGui::DragFloat("##AccelerationX", &p->mAcceleration.x, 0.1f, 0.0f, 0.0f, "%.1f");

							ImGui::Text("AccelerationY");
							ImGui::SameLine();
							ImGui::DragFloat("##AccelerationY", &p->mAcceleration.y, 0.1f, 0.0f, 0.0f, "%.1f");

							ImGui::Text("Angle");
							ImGui::SameLine();
							ImGui::DragFloat("##Angle", &p->mAngle , 0.1f, 0.0f, 0.0f, "%.1f");

							ImGui::Text("AngleRange");
							ImGui::SameLine();
							ImGui::DragFloat("##AngleRange", &p->mAngleRange, 0.1f, 0.0f, 0.0f, "%.1f");

							ImGui::Text("Explode");
							ImGui::SameLine();
							ImGui::Checkbox("##Explode", &p->mExplode);

							ImGui::Text("Implode");
							ImGui::SameLine();
							ImGui::Checkbox("##Implode", &p->mImplode);
						}
						else if (component->Name() == "AlphaMod")
						{
							AlphaMod* a = (AlphaMod*)component;
							ImGui::Text("Init Value");
							ImGui::SameLine();
							ImGui::DragFloat("##InitValue", &a->mInitValue, 0.1f, 0.0f, 0.0f, "%.1f");
							
							ImGui::Text("End Value");
							ImGui::SameLine();
							ImGui::DragFloat("##EndValue", &a->mEndValue, 0.1f, 0.0f, 0.0f, "%.1f");

							ImGui::Text("FadeInAndOut");
							ImGui::SameLine();
							ImGui::Checkbox("##FadeInAndOut", &a->mFadeInAndOut);
						}
						else if (component->Name() == "SizeMod")
						{
							SizeMod* s = (SizeMod*)component;
							ImGui::Text("InitScaleX");
							ImGui::SameLine();
							ImGui::DragFloat("##InitScaleX", &s->mInitSize.x, 0.1f, 0.0f, 0.0f, "%.1f");

							ImGui::Text("InitScaleY");
							ImGui::SameLine();
							ImGui::DragFloat("##InitScaleY", &s->mInitSize.y, 0.1f, 0.0f, 0.0f, "%.1f");	
							
							ImGui::Text("EndScaleX");
							ImGui::SameLine();
							ImGui::DragFloat("##EndScaleX", &s->mEndSize.x, 0.1f, 0.0f, 0.0f, "%.1f");

							ImGui::Text("EndScaleY");
							ImGui::SameLine();
							ImGui::DragFloat("##EndScaleY", &s->mEndSize.y, 0.1f, 0.0f, 0.0f, "%.1f");
						}
						else if (component->Name() == "RotationMod")
						{
							RotationMod* s = (RotationMod*)component;
							ImGui::Text("RotateWithParentVelocity");
							ImGui::SameLine();
							ImGui::Checkbox("##RotateWithParentVelocity", &s->mRotateWithParentVelocity);

							ImGui::Text("RotateTowardsParent");
							ImGui::SameLine();
							ImGui::Checkbox("##RotateTowardsParent", &s->mRotateTowardsParent);

							ImGui::Text("InitRotation");
							ImGui::SameLine();
							ImGui::DragFloat("##InitScaleY", &s->mInitRotation, 0.1f, 0.0f, 0.0f, "%.1f");

							ImGui::Text("EndRotation");
							ImGui::SameLine();
							ImGui::DragFloat("##EndRotation", &s->mEndRotation, 0.1f, 0.0f, 0.0f, "%.1f");

							ImGui::Text("RotationOffset");
							ImGui::SameLine();
							ImGui::DragFloat("##RotationOffset", &s->mRotationOffset, 0.1f, 0.0f, 0.0f, "%.1f");
						}

						else if (component->Name() == "TintMod")
						{
							TintMod* s = (TintMod*)component;

							ImGui::Text("InitTint");
							ImGui::SameLine();
							ImGui::ColorEdit4("##InitTint", &s->mInitTint[0]);

							ImGui::Text("EndTint");
							ImGui::SameLine();
							ImGui::ColorEdit4("##EndTint", &s->mEndTint[0]);
						}
						else if (component->Name() == "PulseMod")
						{
							PulseMod* s = (PulseMod*)component;

							ImGui::Text("Rate");
							ImGui::SameLine();
							ImGui::DragFloat("##Rate", &s->mRate);

							ImGui::Text("StartDistance");
							ImGui::SameLine();
							ImGui::DragFloat("##StartDistance", &s->mStartDistance);

							ImGui::Text("EndDistance");
							ImGui::SameLine();
							ImGui::DragFloat("##EndDistance", &s->mEndDistance);
						}
						else if (component->Name() == "AnimationMod")
						{
							AnimationMod* s = (AnimationMod*)component;

							ImGui::Text("FrameCount");
							ImGui::SameLine();
							ImGui::DragInt("##FrameCount", &s->mFrameCount);

							ImGui::Text("RepeatNum");
							ImGui::SameLine();
							ImGui::DragInt("##RepeatNum", &s->mRepeatNum);
						}

						ImGui::PopItemWidth();
					}

					ImGui::TreePop();
				}

				// delete component from ecs
				if (isDeleted && component)
				{
					// find iterator of component
					
					m_selectedEmitter->mInternalComponents.erase(std::find(m_selectedEmitter->mInternalComponents.begin(), m_selectedEmitter->mInternalComponents.end(), component));

				}
			}
			boldFont->FontSize = 20.0f;
		
		}
		
		ImGui::Separator();

		auto* fac =FLEngine::Instance().Get<FLParticleComponentFactory>();
		auto names = fac->GetNames();
		// drop down menu for adding new components
		ImVec2 buttonSize({ 0.75f * ImGui::GetWindowSize().x, 30 });
		ImGui::SetCursorPosX((ImGui::GetWindowSize().x / 2) - (buttonSize.x / 2));
		if (ImGui::Button("Add Component", buttonSize))
		{
			ImGui::OpenPopup("AddComponent");
		}
		// add options
		if (ImGui::BeginPopup("AddComponent"))
		{
			for (auto& name : names)
			{
				if (ImGui::MenuItem(name.c_str()))
				{
					// add component to ecs
					m_selectedEmitter->AddParticleComponent(fac->Create(name));
				}
			}
			ImGui::EndPopup();
		}

		
		ImGui::End();

		ImGui::Begin("Preview");
		if (ImGui::IsWindowFocused()) { rend = true; }

		if (rend)
		{

			FLEngine::Instance().Get<FLGfx>()->BeginRender();
			ecs->Update();
			ecs->Draw();

			FLEngine::Instance().Get<FLGfx>()->EndRender();
			FLEngine::Instance().Get<FLSys>()->GetGuiLayer()->ScreenshotGame();

			glm::vec2 winDims = { 1920, 1080  };

			winDims = ((ImGui::GetWindowSize().y / 9) > (ImGui::GetWindowSize().x / 16)) ? glm::vec2{ ImGui::GetWindowSize().x, (ImGui::GetWindowSize().x / 16) * 9 } : glm::vec2{ (ImGui::GetWindowSize().y / 9) * 16, ImGui::GetWindowSize().y };
			
			ImGui::Image((void*)FLEngine::Instance().Get<FLSys>()->GetGuiLayer()->mPannel->cfb, { winDims.x , winDims.y  }, { 0, 1 }, { 1, 0 });


			FLEngine::Instance().Get<FLSys>()->GetGuiLayer()->ScreenshotGame();

			static bool move = false;

			if (ImGui::IsWindowFocused() && ImGui::IsMouseClicked(0))
			{
				move = true;
			}
			if (!ImGui::IsWindowFocused())
			{
				move = false;
			}

			if (m_selectedEmitter && move)
			{
				ImGuizmo::SetOrthographic(true);
				ImGuizmo::SetDrawlist();
				float winWidth = (float)ImGui::GetWindowWidth();
				float winHeight = (float)ImGui::GetWindowHeight();
				ImGuizmo::SetRect(ImGui::GetWindowPos().x, ImGui::GetWindowPos().y, winDims.x, winDims.y);

				// camera/view/projection matrices
				glm::mat4 cameraMatrix = FLEngine::Instance().Get<FLCameraController>()->GetMainCamera()->GetTranslation();
				const glm::mat4& projectionMatrix = FLEngine::Instance().Get<FLRenderer>()->GetProjection(true);

				Transform& trans = ecs->GetComponentFrommanager<Transform>(m_selectedEmitter->ID());
				//glm::vec2 t = trans.Translation().glm();
				//glm::vec2 scale = trans.Scale().glm();
				//float rot = trans.Rotation();
				//
				//// make mat4 from t scale and rot
				//glm::mat4 pos = glm::translate(glm::mat4(1.0f), glm::vec3(t, 0));
				glm::mat4 pos = trans.Matrix2D();

				bool snap = Input::KeyDown(GLFW_KEY_LEFT_CONTROL);
				float snapValue = 0.5f; // Snap to 0.5 m if CTRL is held
				float snapValues[3] = { snapValue, snapValue, snapValue };

				ImGuizmo::Manipulate(glm::value_ptr(cameraMatrix), glm::value_ptr(projectionMatrix), ImGuizmo::OPERATION::TRANSLATE, ImGuizmo::LOCAL, glm::value_ptr(pos), nullptr, snap ? snapValues : nullptr);

				if (ImGuizmo::IsUsing())
				{

					glm::vec3 translation, rotation, scale;
					DecomposeTransformPE(pos, translation, rotation, scale);

					// find delta rotation
					glm::vec3 deltaRotation = glm::degrees(rotation) - glm::vec3(0, 0, trans.Rotation());

					float newRot = deltaRotation.z + deltaRotation.z;

					trans.Translation() = vector2D(translation.x, translation.y);
					trans.Rotation() += deltaRotation.z;
					trans.Scale() = vector2D(scale.x, scale.y);
				}
			}
		
		}
		ImGui::End();
	}

	if (m_selectedEmitter)
	{
		ImGui::Begin("Extra Settings");
		
		ImGuiTreeNodeFlags flags = ImGuiTreeNodeFlags_DefaultOpen | ImGuiTreeNodeFlags_Framed | ImGuiTreeNodeFlags_AllowItemOverlap | ImGuiTreeNodeFlags_OpenOnArrow | ImGuiTreeNodeFlags_FramePadding;
		flags |= ImGuiTreeNodeFlags_OpenOnDoubleClick;
		flags |= ImGuiTreeNodeFlags_SpanAvailWidth;
		ImGuiIO& io = ImGui::GetIO();
		auto boldFont = io.Fonts->Fonts[0];
		boldFont->FontSize = 17.0f;

		ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2{ 4,4 });
		ImGui::PushFont(boldFont);
		float lineHeight = ImGui::GetFontSize() + ImGui::GetStyle().FramePadding.y * 2.0f;
		ImVec2 contentRegion = ImGui::GetContentRegionAvail();

		if (ImGui::TreeNodeEx("Emitter Settings", flags))
		{

			ImGui::PopFont();
			ImGui::PopStyleVar();

			ImGui::Text("Emmit Rate");
			ImGui::SameLine();
			ImGui::DragFloat("##EmmitRate", &m_selectedEmitter->mEmitter.mEmitRate, 0.1f, 0.0f, 0.0f, "%.1f");

			ImGui::Text("Max Particles");
			ImGui::SameLine();
			float max = m_selectedEmitter->mEmitter.mMaxParticles;
			ImGui::DragInt("##MaxParticles", &m_selectedEmitter->mEmitter.mMaxParticles, 1, 0, 0, "%.1f");
			// Clamps max particles to at least 0
			if (m_selectedEmitter->mEmitter.mMaxParticles < 0)
			{
				m_selectedEmitter->mEmitter.mMaxParticles = 0;
			}

			if (max != m_selectedEmitter->mEmitter.mMaxParticles)
			{
				m_selectedEmitter->mEmitter.mParticles.resize(m_selectedEmitter->mEmitter.mMaxParticles);
				m_selectedEmitter->Init();
			}

			ImGui::Text("Emit Cycle Cooldown");
			ImGui::SameLine();
			float tempCooldown = m_selectedEmitter->mEmitter.mEmitCycleCooldown;
			ImGui::DragFloat("##EmitCycleCooldown", &m_selectedEmitter->mEmitter.mEmitCycleCooldown, 0.1f, 0.0f, 0.0f, "%.1f");
			if (tempCooldown != m_selectedEmitter->mEmitter.mEmitCycleCooldown)
			{
				// Resets current cooldown so you don't have to wait based on the last one
				m_selectedEmitter->mEmitter.mCurrEmitCycleCooldown = 0;
			}

			ImGui::Text("Emit Cycle Limit");
			ImGui::SameLine();
			int tempCycleLimit = m_selectedEmitter->mEmitter.mEmitCycleLimit;
			ImGui::DragInt("##EmitCycleLimit", &m_selectedEmitter->mEmitter.mEmitCycleLimit);
			if (tempCycleLimit != m_selectedEmitter->mEmitter.mEmitCycleLimit)
			{
				// Resets current cycle count so that it will be incremented again based on the new limit
				m_selectedEmitter->mEmitter.mCurrentCycleCount = 0;
			}


			
			ImGui::Text("Burst");
			ImGui::SameLine();
			bool tempBurst= m_selectedEmitter->mEmitter.mBurst;
			ImGui::Checkbox("##Burst", &m_selectedEmitter->mEmitter.mBurst);
			if (tempBurst != m_selectedEmitter->mEmitter.mBurst)
			{
				m_selectedEmitter->Init();
			}

			ImGui::TreePop();
		}
		else
		{
			ImGui::PopFont();
			ImGui::PopStyleVar();
		}
		
		ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2{ 4,4 });
		ImGui::PushFont(boldFont);


		if (ImGui::TreeNodeEx("Shader Settings", flags))
		{

			ImGui::PopFont();
			ImGui::PopStyleVar();

			auto shaders = FLEngine::Instance().Get<FLShaderManager>()->GetShaderList();

			ImGui::Text("Shader: ");
			ImGui::SameLine();
			if (ImGui::BeginCombo("##Shader", m_selectedEmitter->GetSettings().shaderName.c_str()))
			{
				for (auto& s : shaders)
				{
					bool isSelected = s == m_selectedEmitter->GetSettings().shaderName;
					if (ImGui::Selectable(s.c_str(), isSelected))
					{
						m_selectedEmitter->GetSettings().shaderName = s;
						m_selectedEmitter->Init();
					}
				}
				ImGui::EndCombo();
			}
			
			if (ImGui::Button("Open Source"))
			{
				// open file in default editor
				std::string path = "./Data/Shaders/Data/" + m_selectedEmitter->GetSettings().shaderName + "F.glsl";
				std::string fileP = std::filesystem::absolute(path.c_str()).string();
				ShellExecuteA(0, 0, fileP.c_str(), 0, 0, SW_SHOW);
			}

			ImGui::SameLine();
			
			if (ImGui::Button("ReloadShader"))
			{
				FLEngine::Instance().Get<FLShaderManager>()->Reload();
			}

			ImGui::Separator();
			ImGui::Text("New Shader Name: ");
			static std::string newShaderName = "NewShader";
			ImGui::InputText("##newShader", &newShaderName);
			if (ImGui::Button("Create Shader"))
			{
				FLEngine::Instance().Get<FLShaderManager>()->NewShader(newShaderName);

			}

			ImGui::TreePop();
		}
		else
		{
			ImGui::PopFont();
			ImGui::PopStyleVar();
		}
		
		ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2{ 4,4 });
		ImGui::PushFont(boldFont);


		if (ImGui::TreeNodeEx("Sprite Settings", flags))
		{

			ImGui::PopFont();
			ImGui::PopStyleVar();

			ImGui::Text("Sprite Data Source: ");
			ImGui::SameLine();
			SpriteSource*& ss = m_selectedEmitter->mSprite.mSpriteSource;
			if (ImGui::Button(m_selectedEmitter->GetSpriteFilename().c_str(), {200, 25}))
			{
				std::string path = OpenFilePE("Sprite Data Files (*.json)\0*.json\0");
				if (path != "")
				{
					path = path.substr(path.find_last_of("\\") + 1);
					// remove .json
					path = path.substr(0, path.find_last_of("."));


					m_selectedEmitter->GetSpriteFilename() = path;

					m_selectedEmitter->ReadSprite();
					m_selectedEmitter->Init();
				}
			}


			ImGui::Text("Texture: ");
			ImGui::SameLine();
			if (ImGui::ImageButton((void*)ss->GetTexture()->getID(), { 50, 50 }))
			{
				std::string path = OpenFilePE("Texture (*.png)\0*.png\0");
				if (path != "")
				{
					path = path.substr(path.find_last_of("\\") + 1);
					// remove .png
					path = path.substr(0, path.find_last_of("."));

					
					m_selectedEmitter->GetSprite().mTexturePath = path;
					m_selectedEmitter->GetSprite().mSpriteSource = FLEngine::Instance().Get<FLSpriteSourceManager>()->GetSpriteSource(path, ss->GetCols(), ss->GetRows());
				}
			}

			ImGui::Text("Rows: ");
			ImGui::SameLine();
			int rows = ss->GetRows();
			ImGui::DragInt("##Rows", &rows, 1, 1, 100);
			
			ImGui::Text("Cols: ");
			ImGui::SameLine();
			int cols = ss->GetCols();
			ImGui::DragInt("##Cols", &cols, 1, 1, 100);
			
			if (rows != ss->GetRows() || cols != ss->GetCols())
			{
				m_selectedEmitter->GetSprite().mSpriteSource = FLEngine::Instance().Get<FLSpriteSourceManager>()->GetSpriteSource(m_selectedEmitter->GetSprite().mTexturePath, cols, rows);
				m_selectedEmitter->GetSprite().mMesh = FLEngine::Instance().Get<FLMeshManager>()->GetMesh(rows, cols);
			}

			ImGui::Text("Sprite Index: ");
			ImGui::SameLine();
			int index = m_selectedEmitter->mSprite.mFrameIndex;
			ImGui::DragInt("##SpriteIndex", &index, 1, 0, ss->GetCols() * ss->GetRows() - 1);
			
			if (index != m_selectedEmitter->mSprite.mFrameIndex)
			{
				m_selectedEmitter->mSprite.mFrameIndex = index;
			}
			
			// color picker for tint
			ImGui::Text("Tint: ");
			ImGui::SameLine();
			SpriteData& sd = m_selectedEmitter->GetSprite();
			glm::vec4 tint = sd.mTintColor;
			ImGui::ColorEdit4("##Tint", &tint[0]);
			if (tint != sd.mTintColor)
			{
				sd.mTintColor = tint;
				m_selectedEmitter->Init();
			}

			ImGui::Text("Transparent: ");
			ImGui::SameLine();
			ImGui::Checkbox("##Transparent", &sd.mTransparent);

			ImGui::Text("Draw Order: ");
			ImGui::SameLine();
			// convert to string using magic enum
			if (ImGui::BeginCombo("##DO", magic_enum::enum_name(sd.mDrawOrder).data()))
			{
				for (auto& e : magic_enum::enum_values<DrawOrder>())
				{
					bool isSelected = e == sd.mDrawOrder;
					if (ImGui::Selectable(magic_enum::enum_name(e).data(), isSelected))
					{
						sd.mDrawOrder = e;
						m_selectedEmitter->Init();
					}
					if (isSelected)
					{
						ImGui::SetItemDefaultFocus();
					}
				}
				ImGui::EndCombo();
			}
			
			
			

			// end tree
			ImGui::TreePop();
		}
		else
		{
		ImGui::PopFont();
		ImGui::PopStyleVar();
		}





		ImGui::End();
	}
	
	//FLEngine::Instance().Get<FLCameraController>()->GetMainCamera()->SetTranslationXY(old.x, old.y);
}


