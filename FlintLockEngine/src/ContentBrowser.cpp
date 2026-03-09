//------------------------------------------------------------------------------
//
// File Name:	ContentBrowser.cpp
// Author(s):	Ryman Barnett 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "ContentBrowser.h"
#include <filesystem>
#include "Texture.h"
#include <tchar.h>
#include "FLInput.h"
#include <cstdio>


static const std::filesystem::path s_DataPath = "Data";

static bool rClick = false;
static bool renameB = false;
static std::string rFile = "";
static std::string renameF = "";

ContentBrowserPannel::ContentBrowserPannel() : m_CurrentDir(s_DataPath)
{
	GLFWwindow* window = glfwGetCurrentContext();

	m_FileIcon = new Texture("./Data/Textures/file.png");
	m_DirIcon = new Texture("./Data/Textures/folder-icon.png");
}

ContentBrowserPannel::~ContentBrowserPannel()
{
	delete m_DirIcon;
	delete m_FileIcon;

	for (auto& icon : icons)
	{
		delete icon.second;
	}
}

void ContentBrowserPannel::Render()
{
	ImGui::Begin("Content Browser");

	if (m_CurrentDir != std::filesystem::path(s_DataPath))
	{
		if (ImGui::Button("Back"))
		{
			m_CurrentDir = m_CurrentDir.parent_path();
			renameB = false;
			rFile = "";
			renameF = "";
			rClick = false;
		}
	}

	static float padding = 16.0f;
	static float thumbnailSize = 100.0f;
	float cellSize = thumbnailSize + padding;

	float pannelWidth = ImGui::GetContentRegionAvail().x;
	int colCount = (int)(pannelWidth / cellSize);
	if (colCount < 1)
		colCount = 1;

	static ImGuiTextFilter filter;
	ImGui::SameLine(ImGui::GetWindowWidth() - 350 - 50);
	ImGui::Text("Search:");
	ImGui::SameLine(ImGui::GetWindowWidth() - 350);
	filter.Draw("##searchbar", 340.f);

	ImGui::Columns(colCount, 0, false);
	bool set = false;
	for (auto& dirEntry : std::filesystem::directory_iterator(m_CurrentDir))
	{

		const auto& path = dirEntry.path();
		auto relativePath = std::filesystem::relative(path, s_DataPath);
		std::string filenameStr = relativePath.filename().string();


		//ImGui::BeginChild("serchBx child", ImVec2(340, 400));
		if (filter.PassFilter(filenameStr.c_str())) {

			ImGui::PushID(filenameStr.c_str());


			Texture* icon;
			if (m_CurrentDir == "Data\\Textures")
			{
				if (!icons[path.filename().string()] && !set)
				{
					std::string img = "./Data/Textures/" + path.filename().string();
					icon = new Texture(img);
					icons[path.filename().string()] = icon;
					set = true;
				}
				else if (icons[path.filename().string()])
				{
					icon = icons[path.filename().string()];
				}
				else
				{
					icon = m_FileIcon;
				}
			}
			else
			{
				icon = dirEntry.is_directory() ? m_DirIcon : m_FileIcon;
			}
			ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0, 0, 0, 0));
			ImGui::ImageButton((void*)(__int64)icon->getID(), { thumbnailSize, thumbnailSize }, { 1,0 }, { 0,1 });;


			//ImGui::EndChild();

			if (ImGui::BeginPopupContextWindow(nullptr, ImGuiMouseButton_Right))
			{
				if (m_CurrentDir.filename() == "Scripts")
				{
					if (ImGui::MenuItem("Create Script"))
					{
						if (!std::filesystem::exists(std::string(m_CurrentDir.string() + "/New Script.cpp")))
						{
							std::filesystem::copy_file("./Templates/New Script.cpp", "./Data/Scripts/New Script.cpp");
						}
						else
						{
							for (int i = 1; i < 100; ++i)
							{
								std::string path = m_CurrentDir.string() + "/New Script(" + std::to_string(i) + ").cpp";
								if (!std::filesystem::exists(path))
								{
									std::filesystem::copy_file("./Templates/New Script.cpp", path);
									break;
								}
							}
						}
					}
				}
				if (ImGui::MenuItem("Create File"))
				{

					if (!std::filesystem::exists(std::string(m_CurrentDir.string() + "/newFile.txt")))
					{
						std::string path = m_CurrentDir.string() + "/newFile.txt";
						std::ofstream ofs(path);
						ofs.close();
					}
					else
					{
						for (int i = 1; i < 100; ++i)
						{
							std::string path = m_CurrentDir.string() + "/newFile(" + std::to_string(i) + ").txt";
							if (!std::filesystem::exists(path))
							{
								std::ofstream ofs(path);
								ofs.close();
								break;
							}
						}
					}

				}
				else if (ImGui::MenuItem("Create Folder"))
				{

					if (!std::filesystem::exists(std::string(m_CurrentDir.string() + "/New Folder")))
					{
						std::string path = m_CurrentDir.string() + "/New Folder";
						std::filesystem::create_directory(path);
					}
					else
					{
						for (int i = 1; i < 100; ++i)
						{
							std::string path = m_CurrentDir.string() + "/New Folder(" + std::to_string(i) + ")";
							if (!std::filesystem::exists(path))
							{
								std::filesystem::create_directory(path);
								break;
							}
						}
					}

				}
				ImGui::EndPopup();
			}

			if (rClick && dirEntry.is_directory())
			{
				if (ImGui::BeginPopupContextWindow(nullptr, ImGuiMouseButton_Right))
				{
					std::string del = "Delete Folder: " + rFile;
					if (ImGui::MenuItem(del.c_str()))
					{
						std::string path = m_CurrentDir.string() + "/" + rFile;
						std::filesystem::remove_all(path);
						renameB = false;
						rFile = "";
						renameF = "";
						rClick = false;
					}
					std::string ren = "Rename Folder: " + rFile;
					if (ImGui::MenuItem(ren.c_str()))
					{
						renameB = true;
						renameF = rFile;
					}
					ImGui::EndPopup();
				}
			}
			else
			{
				if (ImGui::BeginPopupContextWindow(nullptr, ImGuiMouseButton_Right))
				{
					std::string del = "Delete File: " + rFile;
					if (ImGui::MenuItem(del.c_str()))
					{

						std::string path = m_CurrentDir.string() + "/" + rFile;
						std::filesystem::remove(path);
						renameB = false;
						rFile = "";
						renameF = "";
						rClick = false;
					}
					std::string ren = "Rename File: " + rFile;
					if (ImGui::MenuItem(ren.c_str()))
					{
						renameB = true;
						renameF = rFile;
					}
					ImGui::EndPopup();
				}
			}

			if (ImGui::IsItemHovered() && ImGui::IsMouseClicked(ImGuiMouseButton_Right))
			{
				rClick = true;
				rFile = filenameStr;
			}
			if (!ImGui::IsItemHovered() && (ImGui::IsMouseClicked(ImGuiMouseButton_Left)))
			{
			}




			if (ImGui::BeginDragDropSource())
			{
				auto tempPath(relativePath);
				std::string dropName = tempPath.filename().string();
				const char* itemPath = dropName.c_str();

				ImGui::SetDragDropPayload("Content_Browser_Item", itemPath, dropName.size() + 1);
				ImGui::EndDragDropSource();
			}

			ImGui::PopStyleColor();
			if (ImGui::IsItemHovered() && ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left))
			{
				renameB = false;
				rFile = "";
				renameF = "";
				rClick = false;
				if (dirEntry.is_directory())
				{
					m_CurrentDir /= path.filename();
				}
				else
				{
					std::string fileP = std::filesystem::absolute(dirEntry.path()).string();
					ShellExecuteA(0, 0, fileP.c_str(), 0, 0, SW_SHOW);
				}
			}

			if (filenameStr == rFile && renameB)
			{
				ImGui::PushItemWidth(110);
				ImGui::InputText("##rename", &renameF);
				if (Input::KeyPressed(GLFW_KEY_ENTER))
				{
					std::string newPath(std::string(m_CurrentDir.string() + "/" + renameF));
					std::string oldPath(std::string(m_CurrentDir.string() + "/" + rFile));
					std::rename(oldPath.c_str(), newPath.c_str());
					renameB = false;
					rFile = "";
					renameF = "";
					rClick = false;
				}
				if (Input::KeyPressed(GLFW_KEY_ESCAPE))
				{
					renameB = false;
					rFile = "";
					renameF = "";
					rClick = false;
				}

			}
			else
			{
				ImGui::TextWrapped(filenameStr.c_str());
			}

			ImGui::NextColumn();
			ImGui::PopID();

		}

	}
	ImGui::Columns(1);



	ImGui::End();
}
