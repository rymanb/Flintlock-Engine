//------------------------------------------------------------------------------
//
// File Name:	GuiNodes.h
// Author(s):	Ryman Barnett 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include <math.h> // fmodf
#include "btbranch.h"

#include "Node.h"
#include "BehaviourNode.h"



struct NodeLink
{
    int     InputIdx, InputSlot, OutputIdx, OutputSlot;
    ImColor Color;
    bool draggingS = false;
    bool draggingE = false;
	


    NodeLink(int input_idx, int input_slot, int output_idx, int output_slot, ImColor color = { 200, 200, 100, 255 }) { InputIdx = input_idx; InputSlot = input_slot; OutputIdx = output_idx; OutputSlot = output_slot; Color = color; }
};

class ImNodes
{
public:
	static void Render(bool open);

    static ImVec2 BehaviourTreeEdit(Branch* branch,  ImVec2 off, int pos = 0, int connector = 0, ImColor color = { 255, 0, 0, 255 });

    static void Clear();

private:
    static void Init(bool open);
	
    static void Canvas();

    static void DrawNodes();
    static void DrawLinks();

	
	
};

static inline ImVec2 operator+(const ImVec2& lhs, const ImVec2& rhs) { return ImVec2(lhs.x + rhs.x, lhs.y + rhs.y); }
static inline ImVec2 operator-(const ImVec2& lhs, const ImVec2& rhs) { return ImVec2(lhs.x - rhs.x, lhs.y - rhs.y); }
