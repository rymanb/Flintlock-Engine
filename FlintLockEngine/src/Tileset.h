//------------------------------------------------------------------------------
//
// File Name:	Tileset.h
// Author(s):	Cyrus Bozorgzad 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#pragma once
#include "stdafx.h"
#include "Core.h"
#include "Component.h"
#include "SpriteSource.h"
#include "Mesh.h"

class FL_API Tileset : public Component
{
private:
	friend class Tilemap;

	struct Collidable
	{
		int id = 0;
		glm::vec2 pos = glm::vec2(0, 0);
		glm::vec2 dimensions = glm::vec2(0, 0);
	};

	std::string_view Name() const override { return TypeName(); }


	std::string mFilepath;

	int mOffset;

	int mTileCount;

	int mTileWidth, mTileHeight;

	bool mBackground = false;

	bool mTransparent = false;

	SpriteSource* mSpriteSource;

	std::unordered_map<int, Collidable> collidables;

	std::unordered_map<int, bool> nav_obstacles;
	std::unordered_map<int, std::string> nav_floors;

public:


	auto operator==(Tileset const& other) const
	{
		return false;
	}

	void Write(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer) {}

	Tileset(EntityID parent);

	Tileset(const Tileset& other);

	Tileset& operator=(const Tileset& other);

	~Tileset();

	ComponentPtr Clone() const;
	
	void Read(rapidjson::Value& stream);
	
	static std::string_view TypeName() { return "Tileset"; }

	inline bool IsCollidable(int id) { return collidables.contains(id); }

	inline bool IsNavMeshObstacle(int id) { return nav_obstacles.contains(id); }

	inline void SetOffset(int offset) { mOffset = offset; }
	inline void SetSpriteSource(SpriteSource* spriteSrc) { mSpriteSource = spriteSrc; }
	inline void SetFilepath(std::string_view filepath) { mFilepath = filepath; }

	inline const SpriteSource* const GetSpriteSource(void) const { return mSpriteSource; }
	inline int GetOffset(void) const { return mOffset; }
	inline int GetTileCount(void) const { return mTileCount; }
	inline int GetTileWidth(void) const { return mTileWidth; }
	inline int GetTileHeight(void) const { return mTileHeight; }
	inline std::string GetFilepath(void) const { return mFilepath; }
	inline Collidable GetCollidable(int id) { return collidables.at(id); }
	inline int IsBackground(void) const { return mBackground; }
	inline bool IsTransparent(void) const { return mTransparent; }

	inline bool NavMeshProperty(int id) { return nav_obstacles[id]; }
	inline std::string NavMeshFloorProperty(int id) { return nav_floors[id]; }
};

