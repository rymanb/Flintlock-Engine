//------------------------------------------------------------------------------
//
// File Name:	Node.h
// Author(s):	Ryman Barnett 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#pragma once
#include "stdafx.h"

//#include "BTBranch.h"

class Node
{
public:
    int     ID;
    char    Name[32];
    ImVec2  Pos, Size;
    float   Value;
	ImVec4  Color = ImVec4(.5f, .5f, .5f, .5f);
    int     InputsCount, OutputsCount;
    //Branch* mBranch = nullptr;

    Node();
    Node(int id, const char* name, const ImVec2& pos, float value, const ImVec4& color, int inputs_count, int outputs_count);

    virtual void Delete();

    virtual void Info();

    virtual void Connect(Node& out);

    virtual void Disconnect(Node& out);

    ImVec2 GetInputSlotPos(int slot_no) const;
    ImVec2 GetOutputSlotPos(int slot_no) const;

private:
    std::string text = "";
};