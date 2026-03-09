//------------------------------------------------------------------------------
//
// File Name:	Polymap.cpp
// Author(s):	Ryman Barnett 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "Polymap.h"
#include "FLGraphics.h"
#include "FLEngine.h"
#include <omp.h>
#include "Camera.h"
#include "FLCameraController.h"
#include "FLRenderer.h"
#include "FLShaderManager.h"
#include <glm/glm/gtx/closest_point.hpp>

#include <execution>
#include <math.h>
#define _USE_MATH_DEFINES

#define BLOCK_SIZE 64

static GLenum glError;

#define GL(function) \
while(glGetError() != GL_NO_ERROR); \
function; \
glError = glGetError(); \
if(glError != GL_NO_ERROR) \
{ \
  std::cout << "OpenGL Error [" << glError << "]" << std::endl;\
  assert(false);\
} \

void Polymap::operator=(const Polymap& other)
{
	world.clear();
	vecEdges.clear();
	// Copy the data
	for (int i = 0; i < other.world.size(); i++)
	{
		world.push_back(other.world[i]);
	}

	for (int i = 0; i < other.vecEdges.size(); i++)
	{
		vecEdges.push_back(other.vecEdges[i]);
	}

	mWidth = other.mWidth;
	mHeight = other.mHeight;
}

void CalcEdgesNoMerge(std::vector<Cell>& world, int wt, int h, std::vector<Edge>& vecEdges)
{
	float sx = -static_cast<float>(wt) / 2;
	float sy = -static_cast<float>(h) / 2;
	float pitch = BLOCK_SIZE;
	float fBlockWidth = BLOCK_SIZE;

	for (int x = 0; x < wt; x++)
		for (int y = 0; y < h; y++)
			for (int j = 0; j < 4; j++)
			{
				world[static_cast<unsigned int>((y)*pitch + (x))].edge_exist[j] = false;
				world[static_cast<unsigned int>((y)*pitch + (x))].edge_id[j] = 0;
			}

	struct Block
	{
		Edge e1; // left
		Edge e2; // right
		Edge e3; // top
		Edge e4; // bottom

	};

	std::vector<Block> blocks;

	// Iterate through region from top left to bottom right
	for (int y = 1; y < h - 1; y++)
		for (int x = 1; x < wt - 1; x++)
		{

			// Create some convenient indices
			int i = (y)*wt + (x);			// This
			int n = (y - 1) * wt + (x);		// Northern Neighbour
			int s = (y + 1) * wt + (x);		// Southern Neighbour
			int w = (y)*wt + (x + -1);	// Western Neighbour
			int e = (y)*wt + (x + +1);	// Eastern Neighbour

			// populate the blocks vector with all the blocks and their edges,
			// then we can merge them later
			if (world[i].exist)
			{
				Block b;
				b.e1 = { (sx + x) * fBlockWidth,
						(sy + y) * fBlockWidth,
						(sx + x) * fBlockWidth,
						(sy + (y + 1)) * fBlockWidth };
				b.e2 = { (sx + (x + 1)) * fBlockWidth, 
						(sy + y) * fBlockWidth, 
						(sx + (x + 1)) * fBlockWidth, 
						(sy + (y + 1)) * fBlockWidth };
				b.e3 = { (sx + x) * fBlockWidth, 
					(sy + (y + 1)) * fBlockWidth, 
					(sx + (x + 1)) * fBlockWidth, 
					(sy + (y + 1)) * fBlockWidth };
				b.e4 = { (sx + x) * fBlockWidth, 
						(sy + y) * fBlockWidth, 
						(sx + (x + 1)) * fBlockWidth, 
						(sy + y) * fBlockWidth };

				blocks.push_back(b);
			}

		}


	std::vector<Block> blocks2;
	// now we can merge the blocks
	for (int i = 0; i < blocks.size() - 1; i++)
	{
		while (true)
		{


			if (i == blocks.size() - 1)
			{
				//vecEdges.push_back(blocks[i].e1);
				//vecEdges.push_back(blocks[i].e2);
				//vecEdges.push_back(blocks[i].e3);
				//vecEdges.push_back(blocks[i].e4);
				blocks2.push_back(blocks[i]);
				break;
			}
			
			Block& b = blocks[i];
			Block& next = blocks[i + 1];

			if (b.e3.ex == next.e3.sx && b.e3.sy == next.e3.sy && b.e3.ey == next.e3.ey)
			{
				b.e3.ex = next.e3.ex;
				b.e4.ex = next.e4.ex;

				b.e2 = next.e2;
				blocks.erase(blocks.begin() + i + 1);
				
			}
			else
			{
				//vecEdges.push_back(blocks[i].e1);
				//vecEdges.push_back(blocks[i].e2);
				//vecEdges.push_back(blocks[i].e3);
				//vecEdges.push_back(blocks[i].e4);
				blocks2.push_back(blocks[i]);
				break;
			}
		}
		
	}

	// merge y
	for (int i = 0; i < blocks2.size() - 1; i++)
	{
		while (true)
		{
			if (i == blocks2.size() - 1)
			{
				vecEdges.push_back(blocks2[i].e1);
				vecEdges.push_back(blocks2[i].e2);
				vecEdges.push_back(blocks2[i].e3);
				vecEdges.push_back(blocks2[i].e4);
				break;
			}

			Block& b = blocks2[i];
			bool second = false;
			for (int k = i + 1; k < blocks2.size(); k++)
			{
				if (k == blocks2.size() - 1)
				{
					vecEdges.push_back(blocks2[i].e1);
					vecEdges.push_back(blocks2[i].e2);
					vecEdges.push_back(blocks2[i].e3);
					vecEdges.push_back(blocks2[i].e4);
					second = true;
					break;
				}
				
				Block& next = blocks2[k];

				if (b.e1.sx == next.e1.sx && b.e1.ex == next.e1.ex && b.e2.sx == next.e2.sx && b.e2.ex == next.e2.ex
					&& b.e1.ey == next.e2.sy)
				{
					b.e1.ey = next.e1.ey;
					b.e2.ey = next.e2.ey;

					b.e3 = next.e3;

					blocks2.erase(blocks2.begin() + k);

				}
			}
			if (second) break;
		}
	}


	for (auto& edge : vecEdges)
	{
		edge.ey *= -1;
		edge.sy *= -1;
	}
}

void CalcEdges(std::vector<Cell>& world, int wt, int h, std::vector<Edge>& vecEdges)
{
	float sx = -static_cast<float>(wt / 2);
	float sy = -static_cast<float>(h / 2);
	float pitch = BLOCK_SIZE;
	float fBlockWidth = BLOCK_SIZE;

	for (int x = 0; x < wt; x++)
		for (int y = 0; y < h; y++)
			for (int j = 0; j < 4; j++)
			{
				world[static_cast<unsigned int>((y)*pitch + (x))].edge_exist[j] = false;
				world[static_cast<unsigned int>((y)*pitch + (x))].edge_id[j] = 0;
			}

	// Iterate through region from top left to bottom right
	for (int x = 1; x < wt - 1; x++)
		for (int y = 1; y < h - 1; y++)
		{
			// Create some convenient indices
			int i = (y)*wt + (x);			// This
			int n = (y - 1) * wt + (x);		// Northern Neighbour
			int s = (y + 1) * wt + (x);		// Southern Neighbour
			int w = (y)*wt + (x + -1);	// Western Neighbour
			int e = (y)*wt + (x + +1);	// Eastern Neighbour

			// If this cell exists, check if it needs edges
			if (world[i].exist)
			{
				// If this cell has no western neighbour, it needs a western edge
				if (!world[w].exist)
				{
					// It can either extend it from its northern neighbour if they have
					// one, or It can start a new one.
					if (world[n].edge_exist[WEST])
					{
						// Northern neighbour has a western edge, so grow it downwards
						vecEdges[world[n].edge_id[WEST]].ey += fBlockWidth;
						world[i].edge_id[WEST] = world[n].edge_id[WEST];
						world[i].edge_exist[WEST] = true;
					}
					else
					{
						// Northern neighbour does not have one, so create one
						Edge edge;
						edge.sx = (sx + x) * fBlockWidth; edge.sy = (sy + y) * fBlockWidth;
						edge.ex = edge.sx; edge.ey = edge.sy + fBlockWidth;

						// Add edge to Polygon Pool
						int edge_id = vecEdges.size();
						vecEdges.push_back(edge);

						// Update tile information with edge information
						world[i].edge_id[WEST] = edge_id;
						world[i].edge_exist[WEST] = true;
					}
				}

				// If this cell dont have an eastern neignbour, It needs a eastern edge
				if (!world[e].exist)
				{
					// It can either extend it from its northern neighbour if they have
					// one, or It can start a new one.
					if (world[n].edge_exist[EAST])
					{
						// Northern neighbour has one, so grow it downwards
						vecEdges[world[n].edge_id[EAST]].ey += fBlockWidth;
						world[i].edge_id[EAST] = world[n].edge_id[EAST];
						world[i].edge_exist[EAST] = true;
					}
					else
					{
						// Northern neighbour does not have one, so create one
						Edge edge;
						edge.sx = (sx + x + 1) * fBlockWidth; edge.sy = (sy + y) * fBlockWidth;
						edge.ex = edge.sx; edge.ey = edge.sy + fBlockWidth;

						// Add edge to Polygon Pool
						int edge_id = vecEdges.size();
						vecEdges.push_back(edge);

						// Update tile information with edge information
						world[i].edge_id[EAST] = edge_id;
						world[i].edge_exist[EAST] = true;
					}
				}

				// If this cell doesnt have a northern neignbour, It needs a northern edge
				if (!world[n].exist)
				{
					// It can either extend it from its western neighbour if they have
					// one, or It can start a new one.
					if (world[w].edge_exist[NORTH])
					{
						// Western neighbour has one, so grow it eastwards
						vecEdges[world[w].edge_id[NORTH]].ex += fBlockWidth;
						world[i].edge_id[NORTH] = world[w].edge_id[NORTH];
						world[i].edge_exist[NORTH] = true;
					}
					else
					{
						// Western neighbour does not have one, so create one
						Edge edge;
						edge.sx = (sx + x) * fBlockWidth; edge.sy = (sy + y) * fBlockWidth;
						edge.ex = edge.sx + fBlockWidth; edge.ey = edge.sy;

						// Add edge to Polygon Pool
						int edge_id = vecEdges.size();
						vecEdges.push_back(edge);

						// Update tile information with edge information
						world[i].edge_id[NORTH] = edge_id;
						world[i].edge_exist[NORTH] = true;
					}
				}

				// If this cell doesnt have a southern neignbour, It needs a southern edge
				if (!world[s].exist)
				{
					// It can either extend it from its western neighbour if they have
					// one, or It can start a new one.
					if (world[w].edge_exist[SOUTH])
					{
						// Western neighbour has one, so grow it eastwards
						vecEdges[world[w].edge_id[SOUTH]].ex += fBlockWidth;
						world[i].edge_id[SOUTH] = world[w].edge_id[SOUTH];
						world[i].edge_exist[SOUTH] = true;
					}
					else
					{
						// Western neighbour does not have one, so I need to create one
						Edge edge;
						edge.sx = (sx + x) * fBlockWidth; edge.sy = (sy + y + 1) * fBlockWidth;
						edge.ex = edge.sx + fBlockWidth; edge.ey = edge.sy;

						// Add edge to Polygon Pool
						int edge_id = vecEdges.size();
						vecEdges.push_back(edge);

						// Update tile information with edge information
						world[i].edge_id[SOUTH] = edge_id;
						world[i].edge_exist[SOUTH] = true;
					}
				}

			}

		}

	for (auto& edge : vecEdges)
	{
		if (edge.ex == edge.sx)
		{
			edge.sy -= 0.5;
			edge.ey += 0.5;
		}
		else
		{


			edge.ex += 0.5;
			edge.sx -= 0.5;
		}

		
		edge.ey *= -1;
		edge.sy *= -1;
	}
}

Polymap::Polymap(std::vector<int> mapData, int wt, int h, Tileset* tileset) : mWidth(wt), mHeight(h)
{
	for (int i = 0; i < mapData.size(); ++i)
	{
		world.emplace_back(Cell());
		if (mapData[i] != 0)
		{
			int property = (mapData[i] - tileset->GetOffset());
			if (property)
			{
				world[i].exist = true;
			}
		}
		
	}
	
	CalcEdges(world, mWidth, mHeight, vecEdges);
	mThreadResults.reserve(25);
	
	for (int i = 0; i < 25; i++)
	{
		mThreadResults[i].reserve(1000);
	}

}

Polymap::~Polymap()
{
	mThreadPool.Stop();
}

bool IsNear(float a, float b)
{
	return fabs(a - b) < 1.0f;
}



// cast a ray from point (ox, oy) to the start and end points of the edge (sx, sy) to (ex, ey)
// if the rays closest intersection of all edges in edges is on edge e add it to the polygon
void Polymap::Calculate(std::vector<Edge>& edges, int e, float ox, float oy, float radius)
{
	auto& e1 = edges[e];
	// Take the start point, then the end point (we could use a pool of
	// non-duplicated points here, it would be more optimal)
	for (int i = 0; i < 2; i++)
	{
		float rdx, rdy;
		rdx = (i == 0 ? e1.sx : e1.ex) - ox;
		rdy = (i == 0 ? e1.sy : e1.ey) - oy;


		
		float base_ang = atan2f(rdy, rdx);

		float ang = 0;
		// For each point, cast 3 rays, 1 directly at point
		// and 1 a little bit either side
		for (int j = 0; j < 3; j++)
		{
			if (j == 0)	ang = base_ang - 0.0001f;
			if (j == 1)	ang = base_ang;
			if (j == 2)	ang = base_ang + 0.0001f;

			// Create ray along angle for required distance
			rdx = radius * cosf(ang);
			rdy = radius * sinf(ang);

			float min_t1 = INFINITY;
			float min_px = 0, min_py = 0, min_ang = 0;
			bool bValid = false;

			// Check for ray intersection with all edges
			for (auto& e2 : edges)
			{
				// Create line segment vector
				float sdx = e2.ex - e2.sx;
				float sdy = e2.ey - e2.sy;

				float dx = sdx - rdx;
				float dy = sdy - rdy;

				if (dx < 0) dx *= -1;
				if (dy < 0) dy *= -1;

				if (dx != 0 && dy != 0)
				{
					// t2 is normalised distance from line segment start to line segment end of intersect point
					float t2 = (rdx * (e2.sy - oy) + (rdy * (ox - e2.sx))) / (sdx * rdy - sdy * rdx);
					// t1 is normalised distance from source along ray to ray length of intersect point
					float t1 = (e2.sx + sdx * t2 - ox) / rdx;

					// If intersect point exists along ray, and along line 
					// segment then intersect point is valid
					if (t1 > 0 && t2 >= 0 && t2 <= 1.0f)
					{
						// Check if this intersect point is closest to source. If
						// it is, then store this point and reject others
						if (t1 < min_t1)
						{
							min_t1 = t1;
							min_px = ox + rdx * t1;
							min_py = oy + rdy * t1;
							min_ang = ang;
							bValid = true;
							//break;
						}
					}

				}
			}

			if (bValid)// Add intersection point to visibility polygon perimeter
			{
				//while (mMutex.try_lock() == false) {}
				//vecVisibilityPolygonPoints.push_back({ min_ang, min_px, min_py, {ox, oy} });
				//mMutex.unlock();

				// atan2f is angle between -pi and pi, so we need to convert to 0 to 2pi
				if (min_ang < 0) min_ang += 2 * M_PI;


				int this_id = mThreadPool.GetThreadID(std::this_thread::get_id());

				mThreadResults[this_id].push_back({ min_ang, min_px, min_py, {ox, oy} });

				//mMutex.unlock();

			}
			else
			{

				// atan2f is angle between -pi and pi, so we need to convert to 0 to 2pi
				if (ang < 0) ang += 2 * M_PI;
				
				int this_id = mThreadPool.GetThreadID(std::this_thread::get_id());
				// add point at edge of radius
				mThreadResults[this_id].push_back({ ang, ox + rdx, oy + rdy, {ox, oy} });

				


				//mThreadResults[this_id].push_back({ min_ang, min_px, min_py, {ox, oy} });
			}

		}
	}







}


void Polymap::GenerateCullingEdges(std::vector<int> mapData, Tileset* tileset)
{
	lightCullingEdges.clear();
	lightEdges.clear();
	
	std::vector<Cell> light;
	
	for (int i = 0; i < mapData.size(); ++i)
	{
		light.emplace_back(Cell());
		if (mapData[i] != 0)
		{
			int property = (mapData[i] - tileset->GetOffset());
			if (property)
			{
				light[i].exist = true;
			}
		}

	}

	CalcEdgesNoMerge(light, mWidth, mHeight, lightCullingEdges);	
	
	for (auto& edge : lightCullingEdges)
	{
		lightEdges.push_back({ edge.sx, edge.sy, edge.ex, edge.ey });
	}
}

std::vector<glm::vec4> Polymap::GetLightEdges()
{
	return lightEdges;
}



void Polymap::CalculateVisibility(float ox, float oy, float radius, glm::vec4 color, int intensity)
{

	//float clacR = 5000;
	float clacR = 2000 * radius;
	if (!init)
	{
		mThreadPool.Start();
		init = true;
	}


	vecVisibilityPolygonPoints.clear();
	
	std::vector<Edge> edgesWithinRadius;
	for (auto& e : vecEdges)
	{
		// check distance to edge through line that is perpendicular to edge and passes through source
		float dx = e.ex - e.sx;
		float dy = e.ey - e.sy;
		
		float d = abs((dy * ox) - (dx * oy) + (e.ex * e.sy) - (e.ey * e.sx)) / sqrtf((dy * dy) + (dx * dx));
		if (d < clacR)
		{
			// check if edge is within radius
			float d1 = sqrtf(((e.sx - ox) * (e.sx - ox)) + ((e.sy - oy) * (e.sy - oy)));
			float d2 = sqrtf(((e.ex - ox) * (e.ex - ox)) + ((e.ey - oy) * (e.ey - oy)));
			
			// midpoint of edge
			float mx = (e.sx + e.ex) / 2;
			float my = (e.sy + e.ey) / 2;
			float d3 = sqrtf(((mx - ox) * (mx - ox)) + ((my - oy) * (my - oy)));
			
			if (d1 < clacR || d2 < clacR || d3 < clacR)
			{
				edgesWithinRadius.push_back(e);
			}
		}
	}

	for (auto& vec : mThreadResults)
	{
		vec.second.clear();
	}
	mThreadPool.done = 0;

	mThreadPool.resetJobCount();
	glm::vec4 color2 = { 0,0,0,1 };
	for (int e = 0; e < edgesWithinRadius.size(); ++e)
	{
		//glm::vec4 start = { edgesWithinRadius[e].sx, edgesWithinRadius[e].sy, 0, 0 };
		//glm::vec4 end = { edgesWithinRadius[e].ex, edgesWithinRadius[e].ey, 0, 0 };
		//FLEngine::Instance().Get<FLGfx>()->AddLineRenderCall(start, end, color2, 3.0f, false);
		//color2.r += 0.3f;
		//std::function<void(void)> f = std::bind(&Polymap::Calculate, this,std::ref(edgesWithinRadius), e, ox, oy, radius);
		mThreadPool.QueueJob([this, &edgesWithinRadius, e, ox, oy, clacR]() { Calculate(edgesWithinRadius, e, ox, oy, clacR); }, true);
		//Calculate(edgesWithinRadius, e, ox, oy);
	}
	mThreadPool.NotifyThreads();


	while ( mThreadPool.isPoolBusy())
	{
		// do something so compiler doesn't optimize this out
		
	}

	
	for (auto& result : mThreadResults)
	{
		for (auto& point : result.second)
		{
			vecVisibilityPolygonPoints.push_back(point);
		}
	}

	
	

	// Sort perimeter points by angle from source. This will allow
	// us to draw a triangle fan.
	sort(
		std::execution::par,
		vecVisibilityPolygonPoints.begin(),
		vecVisibilityPolygonPoints.end(),
		[&](const std::tuple<float, float, float, glm::vec2>& t1, const std::tuple<float, float, float, glm::vec2>& t2)
		{
			return get<0>(t1) < get<0>(t2);
		});

	// if we dont have 360 degrees of visibility then we need to add a point at every 45 degree angle
	// this will ensure that we have a complete polygon

	if (vecVisibilityPolygonPoints.size())
	{

		for (int i = -1; i < (int)vecVisibilityPolygonPoints.size(); i++)
		{
			
			float ang1 = get<0>(vecVisibilityPolygonPoints[vecVisibilityPolygonPoints.size() - 1]) - (2 * 3.14);
			if (ang1 < 3.14 / 2)
			{
				ang1 = 0;
			}
			glm::vec2 p1 = { 0,0 };
			if (i >= 0)
			{
				ang1 = get<0>(vecVisibilityPolygonPoints[i]);
				p1 = { get<1>(vecVisibilityPolygonPoints[i]), get<2>(vecVisibilityPolygonPoints[i]) };
			}
			float ang2 = 2 * 3.14;
			glm::vec2 p2 = { 0,0 };
			if (i != vecVisibilityPolygonPoints.size() - 1)
			{
				ang2 = get<0>(vecVisibilityPolygonPoints[i + 1]);
				p2 = { get<1>(vecVisibilityPolygonPoints[i + 1]), get<2>(vecVisibilityPolygonPoints[i + 1]) };
			}
			float diff = ang2 - ang1;

			bool nearY = fabs(p1.y - p2.y) < 10.0f;
			bool nearX = fabs(p1.x - p2.x) < 10.0f;
			
			if (diff > (3.14) / 2 && ((!nearY && !nearX) || diff > (3.14)))
			{
				int counter = 0;
				while (diff > 0)
				{
					
					
					float ang = ang1 + diff;
					glm::vec2 pt = { ox + cos(ang) * clacR, oy + sin(ang) * clacR };
					
					int j = i;

					if (j == -1)
					{
						j = 0;
					}
					
					vecVisibilityPolygonPoints.insert(vecVisibilityPolygonPoints.begin() + j + 1, { ang, pt.x, pt.y, {ox,oy } });
				
					diff -= ( 3.14) / 8;

					counter++;
					
				}
				i += counter;
			}
		}
	}
	else
	{
		for (int i = 0; i < 8; i++)
		{
			float ang = i * 3.14 / 4;
			glm::vec2 pt = { ox + cos(ang) * clacR, oy + sin(ang) * clacR };
			vecVisibilityPolygonPoints.push_back({ ang, pt.x, pt.y, {ox,oy } });
		}
	}


	// remove points that have the same x or y as the previous point and next point
	// this will remove points that are on the same line as the previous and next point
	// and merge the triangles

	if (vecVisibilityPolygonPoints.size() == 0) return;

	int prev = 0;
	int current = 1;
	int next = 2;
	int skipped = 0;
	std::vector<std::tuple<float, glm::vec2, glm::vec2>> pts;
	for (int i = 1; next <= vecVisibilityPolygonPoints.size() - 1; i++)
	{

			if (i == 1)
			{
				pts.push_back({ get<0>(vecVisibilityPolygonPoints[prev]),  get<3>(vecVisibilityPolygonPoints[prev]), { get<1>(vecVisibilityPolygonPoints[prev]), get<2>(vecVisibilityPolygonPoints[prev]) } });
			}
			if ( ((IsNear(get<1>(vecVisibilityPolygonPoints[current]), get<1>(vecVisibilityPolygonPoints[prev])) &&
				IsNear(get<1>(vecVisibilityPolygonPoints[current]), get<1>(vecVisibilityPolygonPoints[next])))
				||
				(IsNear(get<2>(vecVisibilityPolygonPoints[current]), get<2>(vecVisibilityPolygonPoints[prev])) &&
					IsNear(get<2>(vecVisibilityPolygonPoints[current]), get<2>(vecVisibilityPolygonPoints[next])))))
			{
				//vecVisibilityPolygonPoints.erase(vecVisibilityPolygonPoints.begin() + i);
				//i--;
				skipped++;
			}
			else
			{
				//pts.push_back({ get<3>(vecVisibilityPolygonPoints[current]), { get<1>(vecVisibilityPolygonPoints[current]), get<2>(vecVisibilityPolygonPoints[current]) } });
				pts.push_back({ get<0>(vecVisibilityPolygonPoints[current]),  get<3>(vecVisibilityPolygonPoints[current]), { get<1>(vecVisibilityPolygonPoints[current]), get<2>(vecVisibilityPolygonPoints[current]) } });
				prev += skipped + 1;
				skipped = 0;
			}
			if (next == vecVisibilityPolygonPoints.size() - 1)
			{
				pts.push_back({ get<0>(vecVisibilityPolygonPoints[current]),  get<3>(vecVisibilityPolygonPoints[next]), { get<1>(vecVisibilityPolygonPoints[next]), get<2>(vecVisibilityPolygonPoints[next]) } });
			}

		next++;
		current++;

	}



	glm::mat4 projection = FLEngine::Instance().Get<FLRenderer>()->GetProjection(false);
	auto cam = FLEngine::Instance().Get<FLCameraController>()->GetMainCamera();

	float c[4] = { color.x, color.y, color.z, color.w };

	float first[2] = {0, 0};

	for (int i = 0; i < pts.size(); i++)
	{
		//glm::vec2 sourceP = get<1>(pts[i - 1]);


		glm::vec2 source = get<1>(pts[i]);
		glm::vec2& vert = get<2>(pts[i]);


		float sS[2] = { source.x, source.y };
		float vS[2] = { vert.x, vert.y };


		vecVisiblePoints.emplace_back(sS, vS, c, radius, false);

		// if source is below the point shift it so it lights up the wall above it
		if (source.y < vert.y)
		{



			glm::vec2 vertNext;

			if (i == pts.size() - 1)
			{
				vertNext = get<2>(pts[0]);
			}
			else
			{
				vertNext = get<2>(pts[i + 1]);
			}

			if (source.y < vertNext.y )
			{
				if (fabs(vertNext.y - vert.y) < 10.0f)
				{
					//if (!IsNear(vert.x, vertPrev.x) && !IsNear(vert.x, vert2.x) )
					{
						glm::vec2 dummy = vert;
						glm::vec2 newSource = vert;

						glm::vec2 v1 = vertNext;

						// vert world pos to screen pos
						int celly = (((-(vert.y - 1)) / 64) + 64) - 1;
						int cellx = (((vert.x - 1) / 64) + 64);


						int add = 64;

						for (int i = 1; i < 5; i++)
						{

							int n = (celly - i) * 128 + (cellx);		// Northern Neighbour

							if (n > 0 && world[n].exist)
							{
								add += 64;
							}
							else
							{
								break;
							}
						}



						glm::vec2 v3 = { vert.x, vert.y + add };

						glm::vec2 v2 = { vertNext.x, v3.y };
						glm::vec2 v4 = v1;



						float nS[2] = { newSource.x, newSource.y };
						float v1S[2] = { v1.x, v1.y };
						float v2S[2] = { v2.x, v2.y };
						float v3S[2] = { v3.x, v3.y };
						//float v4S[2] = { v4.x, v4.y };
						float dS[2] = { dummy.x, dummy.y };
						float pS[2] = { vert.x, vert.y };
						float sS[2] = { source.x, source.y };

						vecVisiblePoints.emplace_back(nS, dS, c, radius, false);
						vecVisiblePoints.emplace_back(nS, v1S, c, radius, false);
						vecVisiblePoints.emplace_back(nS, v2S, c, radius, false);
						vecVisiblePoints.emplace_back(nS, v3S, c, radius, false);
						//vecVisiblePoints.emplace_back(nS, v4S, c, radius, false);
						vecVisiblePoints.emplace_back(sS, pS, c, radius, false);

					}
				}

			}


		}


		
		if (first[0] == 0 && first[1] == 0)
		{
			first[0] = vert.x;
			first[1] = vert.y;
		}

	}

	float lastS[2] = { ox, oy };

	vecVisiblePoints.emplace_back(lastS, first, c, radius, true);
	

	

	static bool debug = false;
	
	if (Input::KeyPressed(GLFW_KEY_F9))
	{
		debug = !debug;
	}
	
	if (debug)
	{

		for (int i = 0; i < vecVisiblePoints.size(); i++)
		{

			auto& p = vecVisiblePoints[i];
			// start
			glm::vec4 start = { p.origin[0], p.origin[1], 0, 1 };
			glm::vec4 end = { p.position[0], p.position[1], 0, 1 };

			//draw
			FLEngine::Instance().Get<FLGfx>()->AddLineRenderCall(start, end, { 255.0f, 0.0f, 0.0f, 255.0f }, 3, false);


			//if (i + 1 < vecVisiblePoints.size())
			//{

			//	auto& p2 = vecVisiblePoints[i + 1];
			//	// start
			//	glm::vec4 start2 = end;
			//	glm::vec4 end2 = { p2.position[0], p2.position[1], 0, 1 };

			//	//draw
			//	FLEngine::Instance().Get<FLGfx>()->AddLineRenderCall(start2, end2, { 255.0f, 0.0f, 255.0f, 255.0f }, 3, false);
			//}

		}
	}

	//for (auto& e : edgesWithinRadius)
	//{
	//	glm::vec4 start = { e.sx, e.sy, 0, 1 };
	//	glm::vec4 end = { e.ex, e.ey, 0, 1 };

	//	FLEngine::Instance().Get<FLGfx>()->AddLineRenderCall(start, end, { 0.0f, 255.0f, 255.0f, 255.0f }, 3, false);
	//}
	

	GenerateTextureBuffer();

}

void Polymap::DrawVertecies()
{
	FLGfx* gfx = FLEngine::Instance().Get<FLGfx>();
	
	for (auto& v : lightCullingEdges)
	{
		glm::vec4 start = { v.sx, v.sy, 0, 1 };
		glm::vec4 end = { v.ex, v.ey, 0 , 1 };
		gfx->AddLineRenderCall(start, end, glm::vec4(1.0f, 1, 0.0f, 1.0f), 7.0f, false);
	}
}

//using namespace glm;
//static bool pointInside(float x1, float y1, float x2, float y2, float x3, float y3, float x, float y)
//{
//	float denominator = ((y2 - y3) * (x1 - x3) + (x3 - x2) * (y1 - y3));
//	float a = ((y2 - y3) * (x - x3) + (x3 - x2) * (y - y3)) / denominator;
//	float b = ((y3 - y1) * (x - x3) + (x1 - x3) * (y - y3)) / denominator;
//	float c = 1 - a - b;
//
//	return 0 <= a && a <= 1 && 0 <= b && b <= 1 && 0 <= c && c <= 1;
//}

std::vector<LightingData> Polymap::GetVisiblePoints()
{
	//bool inside = pointInside(0, 0, 4, 0, 0, 4, 4, 4);

	
	//std::vector<std::tuple<glm::vec2, glm::vec2>> points;

	//for (auto& v : vecVisibilityPolygonPoints)
	//{
	//	points.push_back({ std::get<3>(v), {std::get<1>(v), std::get<2>(v)} });
	//}

	return vecVisiblePoints;
}

std::vector<LightingData> Polymap::GetVisiblePointsNDC()
{
	std::vector<LightingData> points = GetVisiblePoints();
	NDCpoints.clear();



	glm::mat4 projection = FLEngine::Instance().Get<FLRenderer>()->GetProjection(false);
	auto cam = FLEngine::Instance().Get<FLCameraController>()->GetMainCamera();
	if (cam)
	{
		glm::mat4 camera = FLEngine::Instance().Get<FLCameraController>()->GetMainCamera()->GetViewTransform();
		for (int i = 0; i < points.size(); ++i)
		{

			auto point = points[i];
			auto v1 = glm::vec2{ point.origin[0], point.origin[1] };
			auto v2 = glm::vec2{ point.position[0], point.position[1] };
			glm::vec4 source = {v1 , 0, 1 };
			glm::vec4 vert = { v2, 0, 1 };



			source = projection * camera * source;
			vert = projection * camera * vert;

			point.origin[0] = source.x;
			point.origin[1] = source.y;
			point.position[0] = vert.x;
			point.position[1] = vert.y;


			NDCpoints.emplace_back(point);

		}
		
	}
	
	return NDCpoints;
}

std::vector<glm::vec4> Polymap::GetLightPointsNDC()
{
	std::vector<glm::vec4> points = GetLightEdges();
	NDCLights.clear();

	auto playerPkg = FLEngine::Instance().Get<FLSceneManager>()->GetPlayer();
	if (std::get<1>(playerPkg) == nullptr) return NDCLights;
	glm::vec2 playerPos = std::get<1>(playerPkg)->GetComponentFrommanager<Transform>(std::get<0>(playerPkg)).Translation().glm();
	



	glm::mat4 projection = FLEngine::Instance().Get<FLRenderer>()->GetProjection(false);
	auto cam = FLEngine::Instance().Get<FLCameraController>()->GetMainCamera();
	if (cam)
	{
		glm::mat4 camera = FLEngine::Instance().Get<FLCameraController>()->GetMainCamera()->GetViewTransform();

		for (int i = 0; i < lightEdges.size(); i+=4)
		{


			bool inrange = false;

			for (int j = 0; j < 4; j++)
			{
				auto point = lightEdges[i + j];
				float d = glm::distance({ point.x, point.y }, playerPos);
				if (d < 1000 || (playerPos.x > point.x && playerPos.x < point.z))
				{
					inrange = true;
					break;
				}
			}
			
			if (inrange)
			{
				for (int j = 0; j < 4; j++)
				{
					auto point = lightEdges[i + j];
					glm::vec4 source = { point.x, point.y, 0, 1 };
					glm::vec4 vert = { point.z, point.w, 0, 1 };


					source = projection * camera * source;
					vert = projection * camera * vert;
					NDCLights.push_back({ source.x, source.y, vert.x, vert.y });
				}
			}
			
		}
	}


	return NDCLights;
}

void Polymap::GenerateTextureBuffer()
{

	//// put vector of points into a buffer to be passed to the shader
	//// use a buffer object to store the points

	if (mBuffer != 0 && mLightBuffer != 0)
		return;

	
	std::vector<LightingData> points = GetVisiblePoints();
	std::vector<glm::vec4> lines = GetLightEdges();
	std::vector<glm::vec4> NDCpoints;
	std::vector<glm::vec4> NDCLights;
	
	

	glm::mat4 projection = FLEngine::Instance().Get<FLRenderer>()->GetProjection(false);
	glm::mat4 camera = FLEngine::Instance().Get<FLCameraController>()->GetMainCamera()->GetViewTransform();




	// create a shader storage buffer object
	if (mBuffer == 0 && points.size() != 0)
	{
		
		Shader* shader = FLEngine::Instance().Get<FLShaderManager>()->Get("polymapLighting");
		shader->use();
		glGenBuffers(1, &mBuffer);
		glBindBuffer(GL_SHADER_STORAGE_BUFFER, mBuffer);

		glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 0, mBuffer);
		
		shader->remove();
	}
	
	if (mLightBuffer == 0 && lines.size() != 0)
	{
		
		// shader storage buffer object is bound to location 1
		Shader* shader = FLEngine::Instance().Get<FLShaderManager>()->Get("polymapLighting");
		shader->use();
		
		glGenBuffers(1, &mLightBuffer);
		glBindBuffer(GL_SHADER_STORAGE_BUFFER, mLightBuffer);

		glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 1,mLightBuffer);

		shader->remove();
	}


}
