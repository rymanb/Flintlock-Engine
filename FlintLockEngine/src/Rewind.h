#pragma once
//------------------------------------------------------------------------------
//
// File Name:	Rewind.h
// Author(s):	Porter
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

//******************************************************************************//
// Includes																        //
//******************************************************************************//
#include "stdafx.h"
#include "Core.h"
#include "Module.h"

//******************************************************************************//
// Definitions  														        //
//******************************************************************************//
struct rNode
{
	glm::vec2 pos;
	rNode* next;
};

class RewindHandler
{
public:
	void AddPos(glm::vec2 pos) 
	{ 
		if (head && pos != head->pos) //the player wasn't stationary and head exists
		{
			//player not within N units of previous position (Reverse CircleCircle Collision)
			float N = 700; // Total radius
			glm::vec2 tHead = head->pos;
			glm::vec2 tPos = pos;
			tPos -= tHead; //diference of positions

			if ((tPos.x * tPos.x) + (tPos.y * tPos.y) > (N * N))
			{
				rNode* nNode = new rNode;
				nNode->next = head;
				head = nNode;
				nNode->pos = pos;
				++size;
			}
		}
		else if (!head ) //set initial position
		{
			rNode* nNode = new rNode;
			nNode->next = head;
			head = nNode;
			nNode->pos = pos;
			++size;
		}
	};

	rNode* GetPos() { return head; };

	glm::vec2 operator[](int index)
	{
		rNode* temp = head;
		int i = 0;
		while (temp)
		{
			if (i == index)
			{
				return temp->pos;
			}
			
			++i;
			temp = temp->next;
		}

		return { 0,0 };
	};

	int Size() { return size; };

private:
	int size = 0;
	rNode* head =  nullptr;
};


//******************************************************************************//
// Public constants														        //
//******************************************************************************//

//******************************************************************************//
// Public structures													        //
//******************************************************************************//