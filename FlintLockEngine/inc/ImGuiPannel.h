#pragma once
#include "stdafx.h"
#include "Core.h"
#include "Module.h"
#include "ContentBrowser.h"
#include "Scene.h"
#include "Entity.h"
#include "ECS.h"
#include "Mesh.h"

#include "Texture.h"

class FL_API ImGuiPannel
{
public:

	ImGuiPannel(unsigned fb);
	void Init(IEngine* engine);
	void Pannel();

	template<typename T>
	void DisplayAddComponentEntry(const std::string& entryName, ECS* ecs,  EntityID obj) {

		if (ImGui::MenuItem(entryName.c_str()))
		{
			if (T::TypeName() == entryName)
			{
				ecs->AddComponentTomanager<T>(obj);
				ecs->mEntityManager.Add(obj, T::TypeName());
			}

			ImGui::CloseCurrentPopup();
		}
	}


private:
	void drawSceneTree(Scene* scene);
	void drawComponentTree();
	void drawObjectTree(EntityID obj);
	void addComponent(std::string typeId);
	void removeComponent(EntityID typeId, std::string component);
	void setButtonColor(ImVec4 color);
	void viewTransform();
	void viewPhysics();
	void viewSprite();
	void viewScript();
	EntityID object;
	std::string currItem = "";
	std::string currentScene = "";
	std::string sceneRename = "";
	bool sceneActive = 0;


	unsigned cfb;
	float x, y;
	float scaleX, scaleY;
	float rotation;

	float alpha;
	int frameIndex;
	Texture* tex;
	int col;
	int row;

	float oldx, oldy;
	float velX, velY;
	float angularVel;

	std::string name;

	std::vector<std::string> items = { "Transform","Physics" };

	IEngine* mParent;

};