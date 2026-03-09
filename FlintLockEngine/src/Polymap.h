//------------------------------------------------------------------------------
//
// File Name:	Polymap.h
// Author(s):	Ryman Barnett 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#pragma once
#include "stdafx.h"
#include "Tileset.h"
#include <mutex>
#include "ThreadPool.h"

struct Edge
{
	float sx = 0, sy = 0; // Start coordinate
	float ex = 0, ey = 0; // End coordinate

	bool operator==(const Edge& other) const
	{
		return (sx == other.sx && sy == other.sy && ex == other.ex && ey == other.ey);
	}
};

struct Cell
{
	int edge_id[4];
	bool edge_exist[4];
	bool exist = false;
	int block_id = 0;
};

#define NORTH 0
#define SOUTH 1
#define EAST 2
#define WEST 3

typedef struct LightingData
{
	float origin[2] = { 0, 0 };
	float position[2] = { 0, 0 };
	float color[4] = { 1, 1, 1, 1 };
	float radius = 0;
	int buffer = false;

	LightingData(float* o, float* p, float* c, float r, bool b)
	{
		origin[0] = o[0];
		origin[1] = o[1];
		position[0] = p[0];
		position[1] = p[1];
		color[0] = c[0];
		color[1] = c[1];
		color[2] = c[2];
		color[3] = c[3];
		radius = r;
		buffer = b;
	}

	LightingData() {}
	
	

};

class Polymap
{
public:
	Polymap() {};
	Polymap(std::vector<int> mapData, int width, int height, Tileset* tileset);
	~Polymap();
	
	void CalculateVisibility(float sourceX, float sourceY, float radius, glm::vec4 color = {1, 1, 1, 1}, int intensity = 1);

	void DrawVertecies();
	
	void operator=(const Polymap& other);

	std::vector<LightingData> GetVisiblePoints();
	
	std::vector<LightingData> GetVisiblePointsNDC();
	std::vector<glm::vec4> GetLightPointsNDC();

	void GenerateTextureBuffer();

	GLuint GetTextureBufferID() { return mBuffer; }
	GLuint GetLightBufferID() { return mLightBuffer; }
	

	int GetVertCount() { return vecVisiblePoints.size(); }
	int GetLightVertCount() {
		return lightEdges.size();
	}
	
	void GenerateCullingEdges(std::vector<int> mapData, Tileset* tileset);
	
	std::vector<glm::vec4> GetLightEdges();

	void ResetVisibility() {
		vecVisiblePoints.clear(); vecVisibilityPolygonPoints.clear(); NDCpoints.clear();
	}

	float& GetAmbience() { return ambience; }
	
	void* mLightBufferPtr = nullptr;
	void* mPointBufferPtr = nullptr;
	
private:

	void Calculate(std::vector<Edge>& edges, int e, float ox, float oy, float radius);
	std::vector<Edge> vecEdges;
	std::vector<glm::vec4> lightEdges;
	std::vector<Edge> lightCullingEdges;
	std::vector<Cell> world;
	std::vector<std::tuple<float, float, float, glm::vec2>> vecVisibilityPolygonPoints;
	std::vector<LightingData> vecVisiblePoints;
	int mWidth;
	int mHeight;
	int mVertCount = 0;
	GLuint mBuffer = 0;
	GLuint mLightBuffer = 0;
	float ambience = 0.65f;

	std::vector<glm::vec4> NDCLights;

	std::vector<std::thread> mThreads;

	ThreadPool mThreadPool;
	std::mutex mMutex;

	bool init = false;

	std::vector<LightingData> NDCpoints;
	
	std::unordered_map<int, std::vector<std::tuple<float, float, float, glm::vec2>>> mThreadResults;


	
};

