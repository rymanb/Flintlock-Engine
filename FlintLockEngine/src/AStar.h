#pragma once
//------------------------------------------------------------------------------
//
// File Name:	Astar.cpp
// Author(s):	Anthon Ried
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
#include <map>
//******************************************************************************//
// Definitions  														        //
//******************************************************************************//



//******************************************************************************//
// Public constants														        //
//******************************************************************************//

//******************************************************************************//
// Public structures													        //
//******************************************************************************//

template<typename Location, typename Grid>
class AStar
{
private:

	//template<typename T, typename priority_t>
	//struct PriorityQueue
	//{
	//	typedef std::pair<priority_t, T> PQElement;
	//	std::priority_queue<PQElement, std::vector<PQElement>,
	//		std::greater<PQElement>> elements;

	//	inline bool empty() const {
	//		return elements.empty();
	//	}

	//	inline void put(T item, priority_t priority) {
	//		elements.emplace(priority, item);
	//	}

	//	T get() {
	//		T best_item = elements.top().second;
	//		elements.pop();
	//		return best_item;
	//	}
	//};

public:
	AStar()
	{
	}

	~AStar()
	{
	}

	double Heuristic(NavNode node, NavNode goal)
	{
		int dx = node.x - goal.x;
		int dy = node.y - goal.y;
		double heuristic = std::max(std::abs(dx), std::abs(dy)) + (std::sqrt(2) - 1) * std::min(std::abs(dx), std::abs(dy));
		return heuristic;
	}


	void FindPath(Grid& grid, Location startNode, Location endNode, std::vector<Location>& path)
	{

		//std::map<double, Location, std::greater<double>> frontier;

		//frontier.emplace(0, startNode);

		//origin[startNode] = startNode;
		//cost[startNode] = 0;

		//

		//while (!frontier.empty()) {

		//	Location current = frontier.begin()->second;

		//	if (current == endNode) {
		//		break;
		//	}
		//	NodeList adjecentList = grid.AdjacentNodes(current);
		//	for (auto next : adjecentList)
		//	{
		//		double newCost = cost[current] + grid.Cost(current, next);

		//		if (cost.find(next) == cost.end() || newCost < cost[next])
		//		{
		//			cost[next] = newCost;
		//			double priority = newCost + Heuristic(next, endNode);
		//			frontier.emplace(priority, next);
		//			origin[next] = current;
		//		}
		//	}
		//}




		std::vector<Location> OpenList;
		std::vector<Location> ProcessedList;
		OpenList.push_back(startNode);

		//origin[startNode] = startNode;
		//cost[startNode] = 0;



		while (!OpenList.empty()) 
		{

			Location current = OpenList[0];

			for (Location node : OpenList)
			{
				if (node.mNode.F < current.mNode.F || node.mNode.F == current.mNode.F && node.mNode.H < current.mNode.H)
				{
					current = node;
				}
			}



			ProcessedList.push_back(current);
			auto itr = std::find(OpenList.begin(), OpenList.end(), current);
			int index = itr - OpenList.begin();
			OpenList.erase(OpenList.begin() + index);


			if (current == endNode) 
			{
				Location currentPath = current;
				endNode = currentPath;
				while (currentPath != startNode)
				{
					path.push_back(currentPath);
					currentPath = *currentPath.mNext;
				}
				//std::sort(path.begin(), path.end(), NodeSorter());
				break;
			}

			NodeList adjecentList = grid.AdjacentNodes(current);
			for (auto next : adjecentList)
			{
				if (std::find(ProcessedList.begin(), ProcessedList.end(), next) == ProcessedList.end())
				{
					bool inOpenList = false;
					if (std::find(OpenList.begin(), OpenList.end(), next) != OpenList.end())
					{
						inOpenList = true;
					}

					double newCost = current.mNode.G + grid.Cost(current, next);

					if (!inOpenList || newCost < next.mNode.G)
					{
						next.mNode.SetCost(newCost);
						next.mNext = new Location(current.x, current.y, current.mNext, current.mNode);

						//next.mNode.SetHeuristic(Heuristic(next, endNode));
						double priority = newCost + Heuristic(next, endNode);
						next.mNode.SetPriority(priority);

						if (!inOpenList)
						{
							next.mNode.SetHeuristic(grid.Cost(next, endNode));
							OpenList.push_back(next);
						}
					}
				}
			}
		}


		for (auto node : OpenList)
		{
			if (node.mNext)
			{
				delete node.mNext;
				node.mNext = nullptr;
			}
		}	
		
		for (auto node : ProcessedList)
		{
			if (node.mNext)
			{
				delete node.mNext;
				node.mNext = nullptr;
			}
		}

	}

private:

};

