#pragma once
//------------------------------------------------------------------------------
//
// File Name:	BehaviourTree.h
// Author(s):	Anthon Reid 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------
#include "stdafx.h"
#include "Core.h"
#include "Component.h"
#include "BTBranch.h"

//typedef class FL_API BehaviourTree* BehaviourTreePtr;

//typedef class Branch* BranchPtr;


class FL_API BehaviourTree : public Component
{
public:
	BehaviourTree(EntityID parent);

	BehaviourTree(const BehaviourTree& other);

	BehaviourTree& operator=(const BehaviourTree& other);

	~BehaviourTree();

	BehaviourTree Clone() const;

	void Read(rapidjson::Value& stream);

	void Update(float dt) override;
	void Shutdown() override;
	
	static std::string_view TypeName() { return "BehaviourTree"; }

	void AddBlackboard(IBlackboard* blackboard);

	//Branch* BehaviourRoot() { return mBehaviourRoot; }

	auto operator==(BehaviourTree const& other) const
	{
		if (mFilename == other.mFilename)
		{
			return true;
		}
		return false;
	}

	void Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer);


private:
	std::string_view Name() const override { return TypeName(); }

	Branch* mBehaviourRoot;

	std::string mFilename;

	friend class ImGuiPannel;
	friend class ComponentViews;
};

