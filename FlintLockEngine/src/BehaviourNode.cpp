//------------------------------------------------------------------------------
//
// File Name:	BehaviourNode.cpp
// Author(s):	Ryman Barnett 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "BehaviourNode.h"

BehaviourNode::BehaviourNode(int id, const char* name, const ImVec2& pos, float value, const ImVec4& color, int inputs_count, int outputs_count, Branch* branch)
{
	ID = id;
	strcpy_s(Name, name);
	Pos = pos;
	Value = value;
	Color = { 49 / 255, 89.0f / 255, 52.0f / 255, 1.0f };
	InputsCount = inputs_count;
	OutputsCount = outputs_count;
	mBranch = branch;

}

void BehaviourNode::Delete()
{
	delete mBranch;
	mBranch = nullptr;
}

void BehaviourNode::Connect(Node& out)
{
	Branch* branch = mBranch;
	Branch* endBranch = dynamic_cast<BehaviourNode&>(out).mBranch;
	if (branch && endBranch)
	{
		Branch* child = branch->GetChild();
		std::vector<Branch*>* children = branch->GetChildren();

		if (!child && (!children || std::find(children->begin(), children->end(), endBranch) == children->end()))
		{
			branch->AddChild(endBranch);
			endBranch->SetBlackboard(branch->BlackBoard());
		}
	}
}

void BehaviourNode::Disconnect(Node& out)
{
	Branch* branch = mBranch;
	Branch* endBranch = static_cast<BehaviourNode&>(out).mBranch;
	if (branch && endBranch)
	{
		branch->Remove(endBranch);
	}
}

void BehaviourNode::Info()
{
	ImGui::Text("State %d", mBranch->State());
}
