//------------------------------------------------------------------------------
//
// File Name:	BehaviourNode.h
// Author(s):	Ryman Barnett 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#pragma once
#include "stdafx.h"
#include "Node.h"
#include "BTBranch.h"


class BehaviourNode : public Node
{
public:

	Branch* mBranch = nullptr;
	
	BehaviourNode(int id, const char* name, const ImVec2& pos, float value, const ImVec4& color, int inputs_count, int outputs_count, Branch* branch);

	virtual void Delete();

	virtual void Connect(Node& out);

	virtual void Disconnect(Node& out);
	

	virtual void Info();
	
};