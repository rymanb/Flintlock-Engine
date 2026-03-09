//------------------------------------------------------------------------------
//
// File Name:	Node.cpp
// Author(s):	Ryman Barnett 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "Node.h"

Node::Node() {}

Node::Node(int id, const char* name, const ImVec2& pos, float value, const ImVec4& color, int inputs_count, int outputs_count) 
{ 
	ID = id; 
	strcpy_s(Name, name); 
	Pos = pos; 
	Value = value; 
	//Color = color; 
	InputsCount = inputs_count; 
	OutputsCount = outputs_count; 
}

void Node::Delete() {}

void Node::Info() 
{
	ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 5);
	ImVec2 size(200, 100);
	ImGui::InputTextMultiline("##comment", &text, size);
}

void Node::Connect(Node& out) {}

void Node::Disconnect(Node& out) {}

ImVec2 Node::GetInputSlotPos(int slot_no) const 
{ return ImVec2(Pos.x, Pos.y + Size.y * ((float)slot_no + 1) / ((float)InputsCount + 1)); 
}

ImVec2 Node::GetOutputSlotPos(int slot_no) const 
{ 
	return ImVec2(Pos.x + Size.x, Pos.y + Size.y * ((float)slot_no + 1) / ((float)OutputsCount + 1)); 
}
