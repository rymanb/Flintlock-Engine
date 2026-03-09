#pragma once
//------------------------------------------------------------------------------
//
// File Name:	Tilemap.h
// Author(s):	Cyrus Bozorgzad 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "Core.h"
#include "Component.h"
#include "Tileset.h"
#include "VBO.h"
#include "ECSArchetype.h"
#include "ECS.h"


class FL_API Tilemap : public Component
{
public:
	Tilemap(EntityID parent);

	Tilemap(const Tilemap& other);

	Tilemap& operator=(const Tilemap& other);

	void Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer) {}

	auto operator==(Tilemap const& other) const
	{

		return false;
	}

	~Tilemap();

	ComponentPtr Clone() const;

	void Read(rapidjson::Value& stream);

	void ReadCollision(rapidjson::Value& object, ECSArchetype* archetypeEcs, ECS* ecs);
	void ReadExitDoor(rapidjson::Value& object, ECSArchetype* archetypeEcs, ECS* ecs);

	void Draw() const;
	
	static std::string_view TypeName() { return "Tilemap"; }

	std::string getFilePath()
	{
		return mFilepath;
	}

	

private:

	typedef std::map<int, std::vector<VBO::Instance>> LayerInstances;
	typedef std::map<int, Mesh> LayerMeshes;

	std::string_view Name() const override { return TypeName(); }

	std::string mFilepath;

	int mTileWidth, mTileHeight;

	int mMapWidth, mMapHeight;

	std::map<int, std::string> mOrder;

	std::map<int, std::vector<int>> mData;

	std::map<std::string, Tileset*> mTilesets;

	std::map<std::string, std::map<int, std::vector<VBO::Instance>>> mInstances;

	std::map<std::string, std::map<int, Mesh>> mInstanceMeshes;
	

	int mColliderIterator = 0;

	int mSurfaceIterator = 0;

	inline int index(std::vector<int> data, int width, int x, int y) const { return data[x + (width * y)]; }
	
	int index(std::vector<int> data, int width, int x, int y) { return const_cast<const Tilemap*>(this)->index(data, width, x, y); }
	
	inline glm::vec2 position(int width, int index) const { return glm::vec2(index % width, index / width); }
	
	glm::vec2 position(int width, int index) { return const_cast<const Tilemap*>(this)->position(width, index); }
	
	const Tileset* TilesetFromID(int id) const;
	
	Tileset* TilesetFromID(int id);
	
	//void CreateCollidable(ECSArchetype* archetypeEcs, ECS* ecs, std::vector<int> data, int width, int value, int index);s

	void SpawnCollider(ECSArchetype* archetypeEcs, ECS* ecs, const glm::vec2& position, const glm::vec2& scale);
	void SpawnExitDoor(ECSArchetype* archetypeEcs, ECS* ecs, const glm::vec2& position, const glm::vec2& scale);

	void CreateInstances(void);
	
	void CreateInstanceMeshes(void);

	glm::mat4 CalculateTransformFromXY(const Tileset* tileset, glm::vec2 xy);

	int CalculateFrameIndex(int index, int rows, int cols);




	friend class ImGuiPannel;
	friend class ComponentViews;
};
