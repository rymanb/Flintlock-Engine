//------------------------------------------------------------------------------
//
// File Name:	Tileset.cpp
// Author(s):	Cyrus Bozorgzad 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "Component.h"
#include "Tileset.h"
#include "Stream.h"
#include "FLEngine.h"
#include "FLSpriteSourceManager.h"
#include "Trace.h"
#include "FLMeshManager.h"
Tileset::Tileset(EntityID parent)
	: Component(parent), mSpriteSource(nullptr)// Type can be set only during construction.
{
}


Tileset::Tileset(const Tileset& other) : Component(other)
{
	*this = other;
}

Tileset& Tileset::operator=(const Tileset& other)
{
	// Copy data from other to this.
	// this->member = other.member;
	mFilepath = other.mFilepath;
	mSpriteSource = other.mSpriteSource;
	return *this;
}

Tileset::~Tileset()
{
}

// Create a clone of the current component
ComponentPtr Tileset::Clone() const
{
	Tileset* newTileset = new Tileset(*this);

	return newTileset;
}


void Tileset::Read(rapidjson::Value& component)
{

	if (component.HasMember("image"))
	{
		if (component.HasMember("imageheight") && component.HasMember("imagewidth")
			&& component.HasMember("tileheight") && component.HasMember("tilewidth"))
		{
			mTileCount = GetMemberValue(component, "tilecount").GetInt();
			mTileHeight = GetMemberValue(component, "tileheight").GetInt();
			mTileWidth = GetMemberValue(component, "tilewidth").GetInt();
			int rows = GetMemberValue(component, "imageheight").GetInt() / mTileHeight;
			int cols = GetMemberValue(component, "imagewidth").GetInt() / mTileWidth;
			std::string texturePath = GetMemberValue(component, "image").GetString();
			std::filesystem::path path(texturePath);
			std::filesystem::path filename(path.filename());
			filename.replace_extension();
			mSpriteSource = FLEngine::Instance().Get<FLSpriteSourceManager>()->GetSpriteSource(filename.string(), cols, rows);

			if (component.HasMember("properties"))
			{
				rapidjson::Value& list = component["properties"];
				{
					if (list.IsArray() && !list.Empty())
					{
						for (int i = 0; i < (int)list.Size(); ++i)
						{
							if (list[i].HasMember("name"))
							{
								std::string property = GetMemberValue(list[i], "name").GetString();
								if(property == "background")
								{
									mBackground = GetMemberValue(list[i], "value").GetBool();
								}
								if (property == "transparent")
								{
									mTransparent = GetMemberValue(list[i], "value").GetBool();
								}
							}
						}
					}
				}
			}

			if (component.HasMember("tiles"))
			{
				rapidjson::Value& list = component["tiles"];
				if (list.IsArray() && !list.Empty())
				{
					for (int i = 0; i < (int)list.Size(); ++i)
					{
						if (list[i].HasMember("id"))
						{
							int id = GetMemberValue(list[i], "id").GetInt();
							if (list[i].HasMember("objectgroup"))
							{
								rapidjson::Value& objectgroup = list[i]["objectgroup"];
								if (objectgroup.HasMember("objects"))
								{
									rapidjson::Value& objects = objectgroup["objects"];
									if (objects.IsArray())
									{
										for (int j = 0; j < (int)objects.Size(); ++j)
										{
											Collidable newCollidable;
											newCollidable.pos.x = GetMemberValue(objects[j], "x").GetFloat();
											newCollidable.pos.y = GetMemberValue(objects[j], "y").GetFloat();
											newCollidable.dimensions.x = GetMemberValue(objects[j], "width").GetFloat();
											newCollidable.dimensions.y = GetMemberValue(objects[j], "height").GetFloat();
											if (!collidables.contains(id))
											{
												collidables.insert(std::pair<int, Collidable>(id, newCollidable));
											}
										}
									}
								}
							}

							if (list[i].HasMember("properties"))
							{
								rapidjson::Value& properties = list[i]["properties"];
								if (properties.IsArray())
								{
									for (int j = 0; j < (int)properties.Size(); ++j)
									{
										if (properties[j].HasMember("name"))
										{
											std::string property = GetMemberValue(properties[j], "name").GetString();
					
											if (property == "Obstacle")
											{
												if (properties[j].HasMember("value"))
												{
													bool iObstacle = GetMemberValue(properties[j], "value").GetBool();

													nav_obstacles.emplace(id, iObstacle);
												}
											}

											if (property == "FloorType")
											{
												if (properties[j].HasMember("value"))
												{
													std::string floor = GetMemberValue(properties[j], "value").GetString();

													nav_floors.emplace(id, floor);
												}
											}
										}
									}
								}
							}
						}
					}
				}
			}
		}
	}
}

