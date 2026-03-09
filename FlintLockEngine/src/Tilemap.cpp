//------------------------------------------------------------------------------
//
// File Name:	Tilemap.cpp
// Author(s):	Cyrus Bozorgzad 
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "Component.h"
#include "Tilemap.h"
#include "Stream.h"
#include <filesystem>
#include "Entity.h"
#include "FLEntityFactory.h"
#include "Scene.h"
#include "Transform.h"
#include "Sprite.h"
#include "Collider.h"
#include "FLMeshManager.h"
#include "FLEngine.h"
#include "FLGraphics.h"
#include "FLSceneManager.h"
#include "FLTilesetManager.h"
#include "Tag.h"
#include "ColliderEnvironment.h"


#include "Sprite.h"
#include "FLNavigationMesh.h"
#include "JsonHelper.h"
#include "Polymap.h"

Tilemap::Tilemap(EntityID parent)
	: Component(parent) // Type can be set only during construction.
{
}


Tilemap::Tilemap(const Tilemap& other) : Component(other)
{
	*this = other;
}

Tilemap& Tilemap::operator=(const Tilemap& other)
{
	// Copy data from other to this.
	// this->member = other.member;
	mFilepath = other.mFilepath;
	mTileWidth = other.mTileWidth;
	mTileHeight = other.mTileHeight;
	mMapWidth = other.mMapWidth;
	mMapHeight = other.mMapHeight;
	mData = other.mData;
	mTilesets = other.mTilesets;
	mOrder = other.mOrder;
	mInstanceMeshes = other.mInstanceMeshes;
	mInstances = other.mInstances;
	mColliderIterator = other.mColliderIterator;
	mSurfaceIterator = other.mSurfaceIterator;

	return *this;
}

Tilemap::~Tilemap()
{
}

// Create a clone of the current component
ComponentPtr Tilemap::Clone() const
{
	Tilemap* newTilemap = new Tilemap(*this);

	return newTilemap;
}

void Tilemap::Read(rapidjson::Value& component)
{
	if (component.HasMember("name"))
	{
		mFilepath = std::string("./Data/Tilemaps/") + component["name"].GetString() + std::string(".tmj");
	}

	// Open file
	Stream file;
	file.Open(mFilepath);

	// Open it as a Json document
	rapidjson::Document doc;
	rapidjson::IStreamWrapper is(*file.File());

	// Parse it into Document
	doc.ParseStream(is);

	// Make sure file is open
	if (file.File()->is_open())
	{
		// And no parse errors
		if (!doc.HasParseError())
		{
			if (doc.HasMember("width"))
				mMapWidth = GetMemberValue(doc, "width").GetInt();
			if (doc.HasMember("height"))
				mMapHeight = GetMemberValue(doc, "height").GetInt();
			if (doc.HasMember("tilewidth"))
				mTileWidth = GetMemberValue(doc, "tilewidth").GetInt();
			if (doc.HasMember("tileheight"))
				mTileHeight = GetMemberValue(doc, "tileheight").GetInt();
			
			if (doc.HasMember("tilesets"))
			{
				rapidjson::Value& tilesets = doc["tilesets"];
				if (tilesets.IsArray())
				{
					for (int i = 0; i < (int)tilesets.Size(); ++i)
					{
						std::string filepath;
						if (tilesets[i].HasMember("source"))
						{
							filepath = GetMemberValue(tilesets[i], "source").GetString();

							std::filesystem::path path(filepath);
							std::filesystem::path filename(path.filename());
							filename.replace_extension();

							if (filename == "nav_mesh")
							{
								FLNavigationMesh* navMesh = FLEngine::Instance().Get<FLNavigationMesh>();
								if (navMesh)
								{
									navMesh->mTileset = FLEngine::Instance().Get<FLTilesetManager>()->GetTileset(filename.string());

									if (tilesets[i].HasMember("firstgid"))
										navMesh->mTileset->SetOffset(GetMemberValue(tilesets[i], "firstgid").GetInt());

									navMesh->mTileset->SetFilepath(filename.string());
								}
							}
							else if(filename == "reference" || filename == "lightmapTiles.")
							{
								continue;
							}
							else
							{
								mTilesets.insert(std::pair<std::string, Tileset*>(filename.string(), FLEngine::Instance().Get<FLTilesetManager>()->GetTileset(filename.string())));


								if (tilesets[i].HasMember("firstgid"))
									mTilesets.at(filename.string())->SetOffset(GetMemberValue(tilesets[i], "firstgid").GetInt());

								mTilesets.at(filename.string())->SetFilepath(filename.string());
							}
						
						}
					}
				}
			}

			ECS* ecs = FLEngine::Instance().Get<FLSceneManager>()->GetScene("Main Game")->GetECS();
			ECSArchetype* archetypeEcs = FLEngine::Instance().Get<FLSceneManager>()->GetScene("Main Game")->GetArchetypeECS();

			rapidjson::Value& layers = doc["layers"];
			if (layers.IsArray())
			{
				for (int i = 0; i < (int)layers.Size(); ++i)
				{
					int order = i + 1;

					std::string layerName;
					if (layers[i].HasMember("name"))
						layerName = GetMemberValue(layers[i], "name").GetString();

					mOrder.emplace(order, layerName);
					
					std::string type;
					if (layers[i].HasMember("type"))
						type = GetMemberValue(layers[i], "type").GetString();


					if (type == "tilelayer")
					{

						if (layers[i].HasMember("data"))
						{
							rapidjson::Value& array = GetMemberValue(layers[i], "data").GetArray();

							mData.emplace(order, std::vector<int>());
							for (int i = 0; i < (int)array.Size(); i++)
							{
								int value = array[i].GetInt();
								//if (value != 0)
								//{
								//	Tileset* tileset = TilesetFromID(value);
								//	if (tileset)
								//	{
								//
								//		if (tileset->IsCollidable((value - tileset->GetOffset())))
								//		{
								//			Tileset::Collidable collidable = tileset->GetCollidable((value - tileset->GetOffset()));
								//			glm::vec2 xy = glm::vec2(position(mMapWidth, i).x, mMapWidth - position(mMapWidth, i).y);
								//			collidable.pos.x = collidable.pos.x + (xy.x * mTileWidth);
								//			collidable.pos.y = ((mMapHeight * mTileHeight) - (xy.y * mTileHeight)) - (collidable.pos.y * (mTileHeight / tileset->GetTileHeight())) + (mTileHeight / 2);
								//			/*collidable.pos.x += mTileWidth * */
								//			SpawnCollider(archetypeEcs, ecs, collidable.pos, collidable.dimensions);
								//		}
								//	}
								//}

								mData.at(order).push_back(value);
							}
						}
					}
					if (type == "objectgroup")
					{
						if (layers[i].HasMember("objects"))
						{
							rapidjson::Value& array = GetMemberValue(layers[i], "objects").GetArray();
							if (array.IsArray())
							{
								for (int k = 0; k < (int)array.Size(); k++)
								{
									//if (layerName == "collision")
									//{
									//	ReadCollision(array[k], archetypeEcs, ecs);
									//}

									if (layerName == "exit")
									{
										ReadExitDoor(array[k], archetypeEcs, ecs);
									}
				
								}
							}
						}
					}
				}
			}
		}
		else
		{
			//scene json parse error
			file.Close();
			assert(false);
		}
		file.Close();
	}
	else
	{
		//was not able to open file
		assert(false);
	}

	for (auto& tileset : mTilesets)
	{
		mInstances.emplace(std::make_pair(tileset.first, std::map<int, std::vector<VBO::Instance>>()));
		for (auto& data : mData)
		{
			mInstances.at(tileset.first).emplace(std::make_pair(data.first, std::vector<VBO::Instance>()));
			mInstanceMeshes.emplace(std::make_pair(tileset.first, LayerMeshes()));
		}
	}
	CreateInstances();
	CreateInstanceMeshes();


	for (auto layers : mOrder)
	{
		if (layers.second == "navigation")
		{
			auto data = mData.at(layers.first);
			FLNavigationMesh* navMesh = FLEngine::Instance().Get<FLNavigationMesh>();
			if (navMesh && navMesh->TileSet())
			{
				navMesh->SetMapData(data);
				navMesh->MapWidth() = mMapWidth;
			}
		}
		if (layers.second == "LightColliders")
		{
			auto data = mData.at(layers.first);
			FLNavigationMesh* navMesh = FLEngine::Instance().Get<FLNavigationMesh>();
			if (navMesh && navMesh->TileSet())
			{
				Polymap* ply = new Polymap(data, mMapWidth, mMapHeight, navMesh->TileSet());
				navMesh->GetPolymap() = ply;
			}
		}
		//if (layers.second == "lightWalls")
		//{
		//	auto data = mData.at(layers.first);
		//	FLNavigationMesh* navMesh = FLEngine::Instance().Get<FLNavigationMesh>();
		//	if (navMesh)
		//	{
		//		Polymap ply(data, mMapWidth, mMapHeight, navMesh->TileSet());
		//		navMesh->GetPolymap() = ply;
		//	}
		//}
		if (layers.second == "lightMask")
		{
			auto data = mData.at(layers.first);
			FLNavigationMesh* navMesh = FLEngine::Instance().Get<FLNavigationMesh>();
			if (navMesh && navMesh->TileSet())
			{
				Polymap* ply = navMesh->GetPolymap();
				ply->GenerateCullingEdges(data, navMesh->TileSet());
			}
			
		}
	}

}

void Tilemap::Draw() const
{
	for (auto& layer : mOrder)
	{
		for (auto& tileset : mTilesets)
		{
			if (mInstanceMeshes.at(tileset.first).count(layer.first))
			{
					const SpriteSource* spriteSrc = mTilesets.at(tileset.first)->GetSpriteSource();
					FLGfx* graphics = FLEngine::Instance().Get<FLGfx>();

					glm::mat4 translate = glm::mat4(1);
					translate[3][1] = -(float)mTileHeight;

					DrawOrder drawOrder = DrawOrder::DEFAULT;
					if (tileset.second->IsBackground())
						drawOrder = DrawOrder::BACKGROUND;
					
					graphics->AddRenderCall({ spriteSrc, &mInstanceMeshes.at(tileset.first).at(layer.first), translate,
						0, glm::vec4(0, 0, 0, 0), drawOrder, Outline(), tileset.second->IsTransparent(), ""});
			}
		}
	}
}

const Tileset* Tilemap::TilesetFromID(int id) const
{
	for (auto& tileset : mTilesets)
	{
		int offset = tileset.second->GetOffset();
		int tilecount = tileset.second->GetTileCount();
		if (id >= offset && id < offset + tilecount)
		{
			return (tileset.second);
		}
	}
	return NULL;
}

Tileset* Tilemap::TilesetFromID(int id)
{
	int offset;
	int tilecount;
	for (auto& tileset : mTilesets)
	{
		offset = tileset.second->GetOffset();
		tilecount = tileset.second->GetTileCount();
		if (id >= offset && id < offset + tilecount)
		{
			return (tileset.second);
		}
	}
	return NULL;
}


void Tilemap::SpawnCollider(ECSArchetype* archetypeEcs, ECS* ecs, const glm::vec2& position, const glm::vec2& scale)
{
	Entity collidable = FLEntityFactory::Build(ecs, "Siren", "Light" + std::to_string(mColliderIterator++));
	//if (ecs->EManager().GetIDByName(collidable.Name()))
	//{
	//	return;
	//}
	//collidable.Read(ecs, archetypeEcs, "Siren");
	if (collidable.Has<Transform>())
	{
		float width = float(mTileWidth) * float(mMapWidth);
		float height = float(mTileHeight) * float(mMapHeight);
		Transform& transform = collidable.Get<Transform>();
		//ColliderEnvironment& collider = collidable.Get<ColliderEnvironment>();
		//Tag& tag = collidable.Get<Tag>();

		transform.Translation() = vector2D(position.x - (width / 2) + (scale.x / 2), (height / 2) - (position.y + (scale.y / 2)));
		transform.Scale() = vector2D(scale.x, scale.y);

		////set collider
		//collider.SetCollisionscale(vector2D(scale.x, scale.y));
		//collider.SetCollisionOffset(vector2D(0,0));
	}
}

void Tilemap::SpawnExitDoor(ECSArchetype* archetypeEcs, ECS* ecs, const glm::vec2& position, const glm::vec2& scale)
{
	Entity door  = FLEntityFactory::Create(ecs, "ExitDoor");
	door.Read(ecs, archetypeEcs, "ExitDoor");
	if (door.Has<Transform>() && door.Has<Collider>() && door.Has<Tag>())
	{
		float width = float(mTileWidth) * float(mMapWidth);
		float height = float(mTileHeight) * float(mMapHeight);
		Transform& transform = door.Get<Transform>();
		//Sprite& sprite = door.Get<Sprite>();
		Collider& collider = door.Get<Collider>();
		Tag& tag = door.Get<Tag>();

		transform.Translation() = vector2D(position.x - (width / 2) + (scale.x / 2), (height / 2) - (position.y + (scale.y / 2)));
		transform.Scale() = vector2D(256, 256);


		ecs->SetEntityState(door.ID(), true);

		//set collider
		collider.SetCollisionscale(vector2D(scale.x, scale.y));
		collider.SetCollisionOffset(vector2D(0, 0));
	}
}

void Tilemap::CreateInstances(void)
{
	int layer = 1;
	for (auto data = mData.begin(); data != mData.end(); ++data)
	{
		for (int i = 0; i < mMapWidth * mMapHeight; ++i)
		{
			int id = data->second[i];
			if (id != 0)
			{
				const Tileset* tileset = TilesetFromID(id);
				if (tileset)
				{
					const SpriteSource* spriteSrc = tileset->GetSpriteSource();
					if (spriteSrc)
					{

						int index = (id - tileset->GetOffset());
						int cols = spriteSrc->GetCols();
						int rows = spriteSrc->GetRows();


						float u;
						float v;
						spriteSrc->GetUV(index, &u, &v);

						//set transform
						glm::mat4 transform = CalculateTransformFromXY(tileset, glm::vec2(position(mMapWidth, i).x, mMapHeight - position(mMapWidth, i).y));
						VBO::Instance newInstance = { transform, glm::vec2(u, v) };
						mInstances.at(tileset->GetFilepath()).at(layer).push_back(newInstance);
					}
				}
			}
		}
		++layer;

		if (mOrder.at(layer) == "navigation" || mOrder.at(layer) == "lightMask")
		{
			++layer;
			++data;
		}
	}
}

void Tilemap::CreateInstanceMeshes(void)
{
	for (auto& ts : mInstances)
	{	
		const Tileset* tileset = mTilesets.at(ts.first);
		for (auto& layer : ts.second)
		{
			if (mInstances.at(tileset->GetFilepath()).at(layer.first).size() != 0)
			{
				const SpriteSource* spriteSrc = tileset->GetSpriteSource();
				int cols = spriteSrc->GetCols();
				int rows = spriteSrc->GetRows();
				std::string meshname = std::string(ts.first) + std::to_string(layer.first);
				mInstanceMeshes.at(tileset->GetFilepath()).emplace(std::make_pair(layer.first, Mesh(meshname, rows, cols, layer.second)));
			}
		}
	}
}

glm::mat4 Tilemap::CalculateTransformFromXY(const Tileset* tileset, glm::vec2 xy)
{
	glm::mat4 transform = glm::mat4(1.0f);
	transform[3][0] = (xy.x * mTileWidth) + (.5f * tileset->GetTileWidth()) - (mTileWidth * mMapWidth * .5f);
	transform[3][1] = (xy.y * mTileHeight) + (.5f * tileset->GetTileHeight()) - (mTileHeight * mMapHeight * .5f);
	transform[0][0] = (float)tileset->GetTileWidth();
	transform[1][1] = (float)tileset->GetTileHeight();
	return transform;
}

int Tilemap::CalculateFrameIndex(int index, int rows, int cols)
{
	int x = index % cols;
	int y = (index / cols) + 1;
	y = rows - y;
	return (cols * y) + x;
}

void Tilemap::ReadCollision(rapidjson::Value& object, ECSArchetype* archetypeEcs, ECS* ecs)
{
	if (object.HasMember("x") && object.HasMember("y")
		&& object.HasMember("width") && object.HasMember("height"))
	{
		glm::vec2 position = { GetMemberValue(object,"x").GetFloat(), GetMemberValue(object, "y").GetFloat() };
		glm::vec2 scale = { GetMemberValue(object,"width").GetFloat(), GetMemberValue(object, "height").GetFloat() };
		SpawnCollider(archetypeEcs, ecs, position, scale);
	}
}


void Tilemap::ReadExitDoor(rapidjson::Value& object, ECSArchetype* archetypeEcs, ECS* ecs)
{
	if (object.HasMember("x") && object.HasMember("y")
		&& object.HasMember("width") && object.HasMember("height"))
	{
		glm::vec2 position = { GetMemberValue(object,"x").GetFloat(), GetMemberValue(object, "y").GetFloat() };
		glm::vec2 scale = { GetMemberValue(object,"width").GetFloat(), GetMemberValue(object, "height").GetFloat() };

		SpawnExitDoor(archetypeEcs, ecs, position, scale);

	}
}
