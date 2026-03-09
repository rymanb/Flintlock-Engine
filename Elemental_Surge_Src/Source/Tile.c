//------------------------------------------------------------------------------
//
// Filename: Tile.c
// Authors : Cyrus Bozorgzad
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "Tile.h"
#include "TileSet.h"
#include "Vector2D.h"
#include "AEEngine.h"
#include "Stream.h"
#include "SpriteSource.h"

//------------------------------------------------------------------------------
// Private Constants:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Private Structures:
//------------------------------------------------------------------------------
typedef struct Tile
{
	//filename of the png of tile
	char filename[64];
	//type of tile
	int tileType;
	//spritesource for the tile
	SpriteSourcePtr src;
}Tile;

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

//Creates a tile from a filename where the tile png is stored and a tiletype
TilePtr TileCreate(const char* filename, int tileType)
{
	TilePtr newTile = calloc(1, sizeof(Tile));
	if (newTile)
	{
		strcpy_s(newTile->filename, 64, filename);
		newTile->tileType = tileType;
		return newTile;
	}
	else
	{
		return NULL;
	}
}

//Frees a tile
void TileFree(TilePtr* tile)
{
	if (tile)
	{
		SpriteSourceFree(&(*tile)->src);
		free(*tile);
		*tile = NULL;
	}
}

//Loads the texture for a given tile
void TileLoad(TilePtr tile)
{
	if (tile)
	{
		AEGfxTexturePtr pTexture = AEGfxTextureLoad(tile->filename);
		tile->src = SpriteSourceCreate(1, 1, pTexture);
	}
}

//Returns the filename of a given tile's png
const char* TileGetFileName(TilePtr tile)
{
	if (tile)
	{
		return tile->filename;
	}
	return NULL;
}

//Returns a tile's type (FLOOR=0, RIGHTWALL=1, LEFTWALL=2, PLATFORM=3, BACKGROUND=4)
int TileGetTileType(TilePtr tile)
{
	if (tile)
	{
		return tile->tileType;
	}
	return 0;
}

//Returns the spritesource of a tile
SpriteSourcePtr TileGetSpriteSource(TilePtr tile)
{
	if (tile)
	{
		return tile->src;
	}
	return NULL;
}

//------------------------------------------------------------------------------
// Private Functions:
//------------------------------------------------------------------------------

