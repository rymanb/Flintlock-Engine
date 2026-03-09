//------------------------------------------------------------------------------
//
// File Name:	ComponentViews.cpp
// Author(s):	Ryman Barnett 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#pragma once
#include "stdafx.h"
#include "Core.h"
#include <ImGui/imgui_internal.h>
#include "Entity.h"
#include "ECS.h"
#include "BTBranch.h"
#include "Animator.h"
#include "ImGuiPannel.h"


class ComponentViews
{
public:
	ComponentViews(ImGuiPannel* parent);

	void removeComponent(EntityID typeId, const std::string_view component, ECS* opt = nullptr);
	void viewTransform(ECS* ecs, EntityID obj);
	void viewPhysics(ECS* ecs, EntityID obj);
	void viewSprite(ECS* ecs, EntityID obj);
	void viewScript(ECS* ecs, EntityID obj);

	ImRect treeDisplay(Branch* branch);
	void viewBehaviour(ECS* ecs, EntityID obj);
	void viewBehaviourTree(ECS* ecs, EntityID obj);
	void viewTilemap(ECS* ecs, EntityID obj);
	void viewPool(std::string_view component, ECS* ecs, EntityID obj);
	void viewTag(ECS* ecs, EntityID obj);
	void viewCollider(std::string_view component, ECS* ecs, EntityID obj);
	void viewChildren(ECS* ecs, EntityID obj);
	void viewOwner(ECS* ecs, EntityID obj);
	void viewAnimation(ECS* ecs, EntityID obj);
	void viewAnimator(ECS* ecs, EntityID obj);
	void viewButton(ECS* ecs, EntityID obj);
	void viewLightSource(ECS* ecs, EntityID obj);
	void viewAudio(ECS* ecs, EntityID obj);

	template<typename T1, typename T2>
	T1* getBehaviour(ECS* ecs, EntityID obj)
	{
		if (ecs->HasComponent<T2>(obj))
		{
			return (T1*)&(ecs->GetComponentFrommanager<T2>(obj));
		}

		return nullptr;
	}

private:
	ImGuiPannel* pannel;

	std::string str = "";

	//Transform


	float x = 0, y = 0;
	float scaleX = 0, scaleY = 0;
	float rotation = 0;
	Texture* tex;
	int col = 0;
	int row = 0;

	//Physics
	float oldx = 0, oldy = 0;
	float velX = 0, velY = 0;
	float angularVel = 0;

	//Pools
	int curr = 0, max = 0;
	//Sprite
	float alpha = 0;
	int frameIndex = 0;
	int UILayer = 0;
	float DrawDepthOffset = 0;
	bool Hide = false;
	bool transparent = false;
	DrawOrder drawOrder = DrawOrder::DEFAULT;
	std::string spriteText = "";
	glm::vec4 tintColor = glm::vec4(0, 0, 0, 0);
	int ammoType = -1;

	//Colliders
	int colType = -1;
	float cPosX = 0, cPosY = 0;
	float offsetX = 0, offsetY = 0;
	float cScaleX = 0, cScaleY = 0;

	char* tag;

	//Animation
	Animator::AnimationCycle* cycle = nullptr;
	std::string selected = "None";

	std::vector<std::string> items = { "Transform","Physics" };

	// Button
	std::string onHoverFuncNames = "";
	std::vector<bool> hasHoverFuncBools;
	std::string onHoldFuncNames = "";
	std::vector<bool> hasHoldFuncBools;
	std::string onReleaseFuncNames = "";
	std::vector<bool> hasReleaseFuncBools;


};
