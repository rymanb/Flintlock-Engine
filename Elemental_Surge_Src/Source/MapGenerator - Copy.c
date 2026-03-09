//------------------------------------------------------------------------------
//
// File Name:	Stub.c
// Author(s):	Cyrus Bozorgzad (cyrus.bozorgzad)
// Project:		Project 0
// Course:		CS230S22
//
// Copyright © 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "MapGenerator.h"
#include "GameObject.h"
#include "Stream.h"
#include "Map.h"
#include "TileSet.h"
#include "Vector2D.h"
#include "Physics.h"
#include "Transform.h"
#include "Sprite.h"
#include "Trace.h"
#include "SpriteSource.h"
#include "Mesh.h"
#include "AEEngine.h"
#include "System.h"
#include "Camera.h"

//------------------------------------------------------------------------------
// Private Constants:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Private Structures:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Variables:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Private Variables:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Private Function Declarations:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------

/*
MAP GENERATOR DATA FORMAT->

Map Name
Dimensions (Vector2d)
mapdata filename
tileset filename
*/


void MapGeneratorLoad()
{


}

//Returns the dimensions of the map as a vector2D
void MapGeneratorCreateGameObjects(MapPtr map, GameObjectPtr* gameObjectArr, int objArrSize)
{
	if (gameObjectArr)
	{
		TileSetPtr tileSet = MapGetTileSet(map);
		Vector2D dimensions = MapGetDimensionsTiles(map);
		Vector2D dimensionsPixels = MapGetDimensionsPixels(map);


		//Generate Game Objects
		int y, x;
		Vector2D tileSize = TileSetGetTileDimensions(tileSet);
		bool inPlatform = false;
		for (y = 0; y < dimensions.y; y++)
		{
			for (x = 0; x < dimensions.x; x++)
			{
				Stream stream = StreamOpen("./Data/objectData/TileObjectData.txt");
				TraceMessage("Opened %s for read.", "./Data/objectData/TileObjectData.txt");
				if (stream)
				{
					//Find open slot in objectArray
					int i = 0;
					while ((i < objArrSize - 1 ) && (*(gameObjectArr + i)))
					{
						i++;
					}

					//If slot is within bounds and is open
					if ((i < objArrSize - 1) && !(*(gameObjectArr + i)))
					{

						//Initialize object
						*(gameObjectArr + i) = GameObjectCreate();
						//Read from TileObjectData file (physics data, sprite data)
						GameObjectRead(*(gameObjectArr + i), stream);
						//Set name to tile type
						GameObjectSetName(*(gameObjectArr + i), MapGetForegroundTileNameAtXY(map, x, y));

						//Set translation based on location in array
						Vector2D translation; Vector2DSet(&translation, ((x * tileSize.x) - (dimensionsPixels.x / 2.0f)) + (tileSize.x / 2.0f), (-(y * tileSize.y) + (dimensionsPixels.y / 2.0f)) - (tileSize.y / 2.0f));
						/*Vector2D translation; Vector2DSet(&translation, (x * (tileSize.x * MapGetScale(map)->x)) + MapGetOffset(map)->x, -(y * (tileSize.y * MapGetScale(map)->y)) + MapGetOffset(map)->y);*/
						//Set scale based on the mapScale x/y and tilesize from tilesetdata
						Vector2D scale; Vector2DSet(&scale, tileSize.x, tileSize.y);
						/*Vector2D scale; Vector2DSet(&scale, (tileSize.x * MapGetScale(map)->x), (tileSize.y * MapGetScale(map)->y));*/

						//Set Translation and transform, attach transform to object
						TransformPtr transform = TransformCreate();
						TransformSetTranslation(transform, &translation);
						TransformSetScale(transform, &scale);
						GameObjectAddTransform(*(gameObjectArr + i), transform);

						int tileType = MapGetForegroundTileTypeAtXY(map, x, y);
						//Set collidable tag (if not background tile)
						if (tileType == BACKGROUND)
						{
							GameObjectSetCollidable(*(gameObjectArr + i), false);
						}
						else
							GameObjectSetCollidable(*(gameObjectArr + i), true);

						if (tileType == PLATFORM && inPlatform == false)
						{
							GameObjectSetPlatformEdge(*(gameObjectArr + i), true);
							inPlatform = true;
						}
						if (tileType != PLATFORM && inPlatform == true)
						{
							GameObjectSetPlatformEdge(*(gameObjectArr + i - 1), true);
							inPlatform = false;
						}

						//Set sprite data, spritesource based on which tile type is it from tilesetdata. Set mesh to basic quad and frame to zero
						SpriteSetSpriteSource(GameObjectGetSprite(*(gameObjectArr + i)), TileSetGetTileSpriteSource(tileSet, MapGetForegroundTileTypeAtXY(map, x, y)));
						SpriteSetMesh(GameObjectGetSprite(*(gameObjectArr + i)), MapGetMesh(map));
					}
					StreamClose(&stream);
					TraceMessage("Closed %s file.", "./Data/objectData/TileObjectData.txt");
				}
				else
					TraceMessage("ERROR: Unable to open TileObjectData.txt");
			}
		}
	}
}

//------------------------------------------------------------------------------
// Private Functions:
//------------------------------------------------------------------------------
