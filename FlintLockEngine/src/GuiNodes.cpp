//------------------------------------------------------------------------------
//
// File Name:	GuiNodes.cpp
// Author(s):	Ryman Barnett 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "GuiNodes.h"
#include "Random.h"
#include "FLEngine.h"
#include "FLBranchFactory.h"

#include <ImGui/imgui_internal.h> //imgui_internal.h
#define IMGUI_DEFINE_MATH_OPERATORS

// Basic functionality of displaying nodes adapted from imgui demo code at https://gist.github.com/ocornut/7e9b3ec566a333d725d4

static ImVector<Node*> nodes;
static ImVector<NodeLink> links;
static ImVec2 scrolling = ImVec2(0.0f, 0.0f);
static bool inited = false;
static bool show_grid = false;
static int node_selected = -1;
bool open_context_menu = false;
//int node_hovered_in_list = -1;
static int node_hovered_in_scene = -1;

ImVec2 offset;
ImDrawList* draw_list;

const float NODE_SLOT_RADIUS = 4.0f;
const ImVec2 NODE_WINDOW_PADDING(8.0f, 8.0f);

void ImNodes::Clear()
{
    nodes.clear();
    links.clear();
}

ImVec2 ImNodes::BehaviourTreeEdit(Branch* branch, ImVec2 off, int pos, int connector, ImColor color)
{

    const int xoff = 170;
    const int yoff = 100;
    Branch* child = branch->GetChild();
    std::vector<Branch*>* childLs = branch->GetChildren();
    
    ImVec2 temp = off;

    color = { Random::RangeInt(150, 255), Random::RangeInt(150, 255) , Random::RangeInt(150, 255) , 255 };
    
    if (child)
    {
        nodes.push_back(new BehaviourNode(nodes.Size, branch->Name().data(), ImVec2(40, 50) + off, 0.5f, ImColor(255, 100, 100), 1, 1, branch));
        //nodes.back().mBranch = branch;
        links.push_back(NodeLink(pos, 0, nodes.Size, 0, color));
        off.x += xoff;
        off = BehaviourTreeEdit(child, off, nodes.Size);


    }
    else if (childLs)
    {
        
        
        nodes.push_back(new BehaviourNode(nodes.Size, branch->Name().data(), ImVec2(40, 50) + off, 0.5f, ImColor(255, 100, 100), 1, childLs->size(), branch));
        //nodes.back().mBranch = branch;
        off.x += xoff;
        int i = 0;
        
        for (auto* chil : *childLs)
        {
            color = { Random::RangeInt(100, 255), Random::RangeInt(100, 255) , Random::RangeInt(100, 255) , 255 };
            off.y += yoff;
            

            links.push_back(NodeLink(pos, i, nodes.Size, 0, color));
            off = BehaviourTreeEdit(chil, off, nodes.Size);

            i++;
        }
        

    }
    else
    {
        nodes.push_back(new BehaviourNode(nodes.Size, branch->Name().data(), ImVec2(40, 50) + off, 0.5f, ImColor(255, 100, 100), 1, 1, branch));
       // nodes.back().mBranch = branch;
    }
	
	off.x = temp.x;
    return off;
}

void ImNodes::Render(bool open)
{

    ImGui::SetNextWindowSize(ImVec2(3000, 600), ImGuiCond_FirstUseEver);
    if (!ImGui::Begin("Behaviour Editor", &open))
    {
        ImGui::End();
        return;
    }


	
    Init(open);
    Canvas();

    ImGui::End();
}

void ImNodes::Init(bool open)
{
    // Initialization
    ImGuiIO& io = ImGui::GetIO();
    if (!inited)
    {
        inited = true;
    }

    open_context_menu = false;
    node_hovered_in_scene = -1;

    if (ImGui::IsMouseClicked(1))
    {
        node_selected = node_hovered_in_scene = -1;
    }
}


void ImNodes::Canvas()
{

    ImGui::BeginGroup();
    ImGuiIO& io = ImGui::GetIO();

    ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(1, 1));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
    ImGui::PushStyleColor(ImGuiCol_ChildBg, IM_COL32(60, 60, 70, 200));
    ImGui::BeginChild("scrolling_region", ImVec2(0, 0), true, ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoMove);
    ImGui::PopStyleVar(); // WindowPadding
    ImGui::PushItemWidth(120.0f);

    offset = ImGui::GetCursorScreenPos() + scrolling;
    draw_list = ImGui::GetWindowDrawList();

    ImU32 GRID_COLOR = IM_COL32(200, 200, 200, 40);
    float GRID_SZ = 64.0f;
    ImVec2 win_pos = ImGui::GetCursorScreenPos();
    ImVec2 canvas_sz = { 200000, 200000 };
    for (float x = fmodf(scrolling.x, GRID_SZ); x < canvas_sz.x; x += GRID_SZ)
        draw_list->AddLine(ImVec2(x, 0.0f) + win_pos, ImVec2(x, canvas_sz.y) + win_pos, GRID_COLOR);
    for (float y = fmodf(scrolling.y, GRID_SZ); y < canvas_sz.y; y += GRID_SZ)
        draw_list->AddLine(ImVec2(0.0f, y) + win_pos, ImVec2(canvas_sz.x, y) + win_pos, GRID_COLOR);

    DrawLinks();
    DrawNodes();

    // Open context menu
    if (ImGui::IsMouseReleased(ImGuiMouseButton_Right))
        if (ImGui::IsWindowHovered(ImGuiHoveredFlags_AllowWhenBlockedByPopup) || !ImGui::IsAnyItemHovered())
        {
            open_context_menu = true;
        }
    if (open_context_menu)
    {
        
        ImGui::OpenPopup("context_menu");
        if (node_hovered_in_scene != -1)
            node_selected = node_hovered_in_scene;
    }


    // Draw context menu
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(8, 8));
    if (ImGui::BeginPopup("context_menu"))
    {
        Node* node = node_selected != -1 ? nodes[node_selected] : NULL;
        ImVec2 scene_pos = ImGui::GetMousePosOnOpeningCurrentPopup() - offset;
        if (node)
        {
            ImGui::Text("Node '%s'", node->Name);
            ImGui::Separator();
            if (ImGui::MenuItem("Add Input")) 
            {
                node->InputsCount++;
            }
            if (ImGui::MenuItem("Add Output"))
            {
                node->OutputsCount++;
            }
            if (ImGui::MenuItem("Delete")) 
            {
                node->Delete();
				// remove node from list
				nodes.erase(nodes.begin() + node_selected);
				// remove links to node
                for (int i = 0; i < links.Size; i++)
                {
                    if (links[i].InputIdx == node_selected || links[i].OutputIdx == node_selected)
                    {
                        links.erase(links.begin() + i);
                        i--;
                    }
                }
				
				// update links node index
				for (int i = 0; i < links.Size; i++)
				{
					if (links[i].InputIdx > node_selected)
						links[i].InputIdx--;
					if (links[i].OutputIdx > node_selected)
						links[i].OutputIdx--;
				}
				
				node_selected = -1;
			
            }
            if (ImGui::MenuItem("Copy", NULL, false, false)) {}
        }
        else
        {

            if (ImGui::BeginMenu("Add"))
            {
                    if (ImGui::MenuItem("Comment"))
                    {
                        nodes.push_back(new Node(nodes.Size, "New node", scene_pos, 0.5f, ImColor(100, 100, 200), 2, 2));
                    }
                    
					if (ImGui::BeginMenu("BehaviourTree"))
                    {
                        std::vector<std::string> names = FLEngine::Instance().Get<FLBranchFactory>()->GetNames();
                        static ImGuiTextFilter filterBeh;

                        filterBeh.Draw("##searchbar");

                        ImGui::Separator();
						
                        for (auto name : names)
                        {
                            if (filterBeh.PassFilter(name.c_str()))
                            {
                                if (ImGui::MenuItem(name.c_str()))
                                {
                                    Branch* newBranch = FLEngine::Instance().Get<FLBranchFactory>()->Create(name);
                                    nodes.push_back(new BehaviourNode(nodes.Size, name.c_str(), scene_pos, 0.5f, ImColor(100, 100, 200), 2, 2, newBranch));
                                    
                                }
                            }
                        }
						
                        ImGui::EndMenu();
                    }
                
                //nodes.push_back(Node(nodes.Size, "New node", scene_pos, 0.5f, ImColor(100, 100, 200), 2, 2)); 
                ImGui::EndMenu();
            }
            if (ImGui::MenuItem("Paste", NULL, false, false)) {}
        }
        ImGui::EndPopup();
    }
    ImGui::PopStyleVar();

    // Scrolling
    if (ImGui::IsWindowHovered() && !ImGui::IsAnyItemActive() && ImGui::IsMouseDragging(ImGuiMouseButton_Middle, 0.0f))
        scrolling = scrolling + io.MouseDelta;

    //zoom
	if (ImGui::IsWindowHovered() && !ImGui::IsAnyItemActive() && ImGui::GetIO().MouseWheel != 0.0f)
	{
		float zoom = 1.0f + ImGui::GetIO().MouseWheel * 0.1f;


	}

    ImGui::PopItemWidth();
    ImGui::EndChild();
    ImGui::PopStyleColor();
    ImGui::PopStyleVar();
    ImGui::EndGroup();

}

void ImNodes::DrawNodes()
{
    ImGuiIO& io = ImGui::GetIO();
    ImVec2 mousePos = io.MousePos;
	
    // Display nodes
    for (int node_idx = 0; node_idx < nodes.Size; node_idx++)
    {
        Node* node = nodes[node_idx];
        ImGui::PushID(node->ID);
        ImVec2 node_rect_min = offset + node->Pos;

        // Display node contents first
        draw_list->ChannelsSetCurrent(1); // Foreground
        bool old_any_active = ImGui::IsAnyItemActive();
        ImGui::SetCursorScreenPos(node_rect_min + NODE_WINDOW_PADDING);
        ImGui::BeginGroup(); // Lock horizontal position
        std::string name = node->Name;
        ImGui::InputText("##nname", &name);
        strncpy_s(node->Name, name.c_str(), 32);
        ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 5);
		
        node->Info();

        ImGui::EndGroup();

        // Save the size of what we have emitted and whether any of the widgets are being used
        bool node_widgets_active = (!old_any_active && ImGui::IsAnyItemActive());
        node->Size = ImGui::GetItemRectSize() + NODE_WINDOW_PADDING + NODE_WINDOW_PADDING;
        ImVec2 node_rect_max = node_rect_min + node->Size;

        // Display node box
        draw_list->ChannelsSetCurrent(0); // Background
        ImGui::SetCursorScreenPos(node_rect_min);
        ImGui::InvisibleButton("node", node->Size);
        if (ImGui::IsItemHovered())
        {
            node_hovered_in_scene = node->ID;
            open_context_menu |= ImGui::IsMouseClicked(1);
        }
        bool node_moving_active = ImGui::IsItemActive();
        if (node_widgets_active || node_moving_active)
            node_selected = node->ID;
        if (node_moving_active && ImGui::IsMouseDragging(ImGuiMouseButton_Left))
            node->Pos = node->Pos + io.MouseDelta;

        ImU32 headColor = IM_COL32(node->Color.x * 255, node->Color.y * 255, node->Color.z * 255, 255);
        ImVec2 headdim(node_rect_max.x, node_rect_min.y + 35 );
        ImVec2 straightdim(node_rect_min.x, node_rect_min.y + 20);

        ImU32 node_bg_color = ( node_hovered_in_scene == node->ID || ( node_selected == node->ID)) ? IM_COL32(75, 75, 75, 255) : IM_COL32(60, 60, 60, 255);
        draw_list->AddRectFilled(node_rect_min, node_rect_max, node_bg_color, 4.0f);
        draw_list->AddRectFilled(node_rect_min, headdim, headColor, 4.0f);
        draw_list->AddRectFilled(straightdim, headdim, headColor);
        draw_list->AddLine({node_rect_min.x, headdim.y}, { node_rect_max.x, headdim.y }, IM_COL32(50, 50, 50, 255), 2.0f);
        draw_list->AddRect(node_rect_min, node_rect_max, IM_COL32(100, 100, 100, 255), 4.0f);

        for (int slot_idx = 0; slot_idx < node->InputsCount; slot_idx++)
        {
            draw_list->AddCircleFilled(offset + node->GetInputSlotPos(slot_idx), NODE_SLOT_RADIUS, IM_COL32(150, 150, 150, 150));

            if (!node_moving_active && ImGui::IsMouseDragging(ImGuiMouseButton_Left))
            {
                ImVec2 p = offset + node->GetInputSlotPos(slot_idx);

                bool notFound = true;
                for (const auto& link : links)
                {
                    if (link.draggingE || link.draggingS)
                    {
                        notFound = false;
                        break;
                    }
                    if (link.OutputIdx == node_idx && link.OutputIdx == slot_idx)
                    {
                        notFound = false;
                        break;
                    }
                }

                if (notFound)
                {
                    if (mousePos.x >= p.x - 30 && mousePos.x <= p.x + 5)
                    {
                        if (mousePos.y >= p.y - 5 && mousePos.y <= p.y + 5)
                        {
                            links.push_back(NodeLink(0, 0, node_idx, slot_idx));
                            links.back().draggingS = true;
                        }
                    }
                }
            }
        }

        for (int slot_idx = 0; slot_idx < node->OutputsCount; slot_idx++)
        {
            draw_list->AddCircleFilled(offset + node->GetOutputSlotPos(slot_idx), NODE_SLOT_RADIUS, IM_COL32(150, 150, 150, 150));
            if (!node_moving_active && ImGui::IsMouseDragging(ImGuiMouseButton_Left))
            {
                ImVec2 p = offset + node->GetOutputSlotPos(slot_idx);
                
                bool notFound = true;
                for (const auto& link : links)
                {
                    if (link.draggingE || link.draggingS)
                    {
                        notFound = false;
                        break;
                    }
                    if (link.InputIdx == node_idx && link.InputSlot == slot_idx)
                    {
                        notFound = false;
                        break;
                    }
                }

                if (notFound)
                {
                    if (mousePos.x >= p.x - 5 && mousePos.x <= p.x + 30)
                    {
                        if (mousePos.y >= p.y - 5 && mousePos.y <= p.y + 5)
                        {
                            links.push_back(NodeLink(node_idx, slot_idx, 0, 0));
                            links.back().draggingE = true;
                        }
                    }
                }
            }
        }
        ImGui::PopID();
    }
    draw_list->ChannelsMerge();
}

void ImNodes::DrawLinks()
{
    ImGuiIO& io = ImGui::GetIO();

    ImVec2 mousePos = io.MousePos;
    // Display links
    draw_list->ChannelsSplit(2);
    draw_list->ChannelsSetCurrent(0); // Background

    bool drag = false;
    bool dead = true;

    for (int link_idx = 0; link_idx < links.Size; link_idx++)
    {
        NodeLink* link = &links[link_idx];
        Node* node_inp = nodes[link->InputIdx];
        Node* node_out = nodes[link->OutputIdx];
        ImVec2  p1 = offset + node_inp->GetOutputSlotPos(link->InputSlot);
        ImVec2  p2 = offset + node_out->GetInputSlotPos(link->OutputSlot);

        const int xOut = 30;
        const int xIn = 10;
        const int yOutIn = 2;

        bool anyDrag = false;
		
        for (const auto& link : links)
        {
            if (link.draggingE || link.draggingS)
            {
				anyDrag = true;
				break;
            }
        }

        if (!anyDrag && ImGui::IsMouseDragging(ImGuiMouseButton_Left))
        {
            if (!link->draggingS && !link->draggingE)
            {
                if (mousePos.x >= p2.x - xOut && mousePos.x <= p2.x + xIn)
                {
                    if (mousePos.y >= p2.y - yOutIn && mousePos.y <= p2.y + yOutIn)
                    {
                        link->draggingE = true;
                    }
                }

                if (mousePos.x >= p1.x - xIn && mousePos.x <= p1.x + xOut)
                {
                    if (mousePos.y >= p1.y - yOutIn && mousePos.y <= p1.y + yOutIn)
                    {
                        link->draggingS = true;
                    }
                }
            }
        }

        if (link->draggingS)
        {
            drag = true;
            p1 = mousePos;

            if (ImGui::IsMouseReleased(ImGuiMouseButton_Left))
            {
                int nodeNum = 0;

                for (auto& node : nodes)
                {
                    for (int i = 0; i < node->OutputsCount; ++i)
                    {
                        ImVec2  p = offset + node->GetOutputSlotPos(i);
                        if (mousePos.x >= p.x - xIn && mousePos.x <= p.x + xOut)
                        {
                            if (mousePos.y >= p.y - yOutIn && mousePos.y <= p.y + yOutIn)
                            {
                                link->InputIdx = nodeNum;
                                link->InputSlot = i;
								
                                node->Connect(*nodes[link->OutputIdx]);


                                dead = false;
                            }
                        }

                    }
                    for (int i = 0; i < node->InputsCount; ++i)
                    {
                        ImVec2  p = offset + node->GetInputSlotPos(i);
                        if (mousePos.x >= p.x - xOut && mousePos.x <= p.x + xIn)
                        {
                            if (mousePos.y >= p.y - yOutIn && mousePos.y <= p.y + yOutIn)
                            {
                                link->OutputIdx = nodeNum;
                                link->OutputSlot = i;

                                nodes[link->OutputIdx]->Connect(*node);
    
								
                                dead = false;
                            }
                        }
                    }
                    ++nodeNum;
                }
                link->draggingS = false;

                if (dead)
                {
                    nodes[link->InputIdx]->Disconnect(*nodes[link->OutputIdx]);

                    links.erase(links.begin() + link_idx);
                }
            }
        }
        if (link->draggingE)
        {
            drag = true;
            
            p2 = mousePos;
            if (ImGui::IsMouseReleased(ImGuiMouseButton_Left))
            {
                int nodeNum = 0;

                for (auto& node : nodes)
                {
                    for (int i = 0; i < node->OutputsCount; ++i)
                    {
                        ImVec2  p = offset + node->GetOutputSlotPos(i);
                        if (mousePos.x >= p.x - xIn && mousePos.x <= p.x + xOut)
                        {
                            if (mousePos.y >= p.y - yOutIn && mousePos.y <= p.y + yOutIn)
                            {
                                link->InputIdx = nodeNum;
                                link->InputSlot = i;
								
                                node->Connect(*nodes[link->InputIdx]);
                                dead = false;
                                break;
                            }
                        }

                    }
                    for (int i = 0; i < node->InputsCount; ++i)
                    {
                        ImVec2  p = offset + node->GetInputSlotPos(i);
                        if (mousePos.x >= p.x - xOut && mousePos.x <= p.x + xIn)
                        {
                            if (mousePos.y >= p.y - yOutIn && mousePos.y <= p.y + yOutIn)
                            {
                                link->OutputIdx = nodeNum;
                                link->OutputSlot = i;


                                nodes[link->InputIdx]->Connect(*node);
                                dead = false;
                                break;
                            }
                        }
                    }
                    ++nodeNum;
                }
                link->draggingE = false;

                if (dead)
                {
                    // remove node at link->InputIdx
                    nodes[link->InputIdx]->Disconnect(*nodes[link->OutputIdx]);
					
                    links.erase(links.begin() + link_idx);
					

					
					
                }

            }
        }

        draw_list->AddBezierCurve(p1, p1 + ImVec2(+50, 0), p2 + ImVec2(-50, 0), p2, link->Color, 3.0f);
    }
}