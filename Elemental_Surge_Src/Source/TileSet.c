//------------------------------------------------------------------------------
//
// Filename: TileSet.c
// Authors : Cyrus Bozorgzad
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "AEEngine.h"
#include "Vector2D.h"
#include "Tile.h"
#include "TileSet.h"
#include "Stream.h"
#include "Trace.h"

//------------------------------------------------------------------------------
// Private Constants:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Private Structures:
//------------------------------------------------------------------------------
typedef struct TileSet
{
	char name[FILENAME_MAX];
	//The dimensions of the png of all of the tiles (ie. 32 pixels by 32 pixels)
	Vector2D tileDimensions;
	//TilePtr for the floor tile (holds spritesource data, filename for png, tiletype)
	TilePtr floor;
	//TilePtr for the right wall tile (holds spritesource data, filename for png, tiletype)
	TilePtr rightWall;
	//TilePtr for the left wall tile (holds spritesource data, filename for png, tiletype)
	TilePtr leftWall;
	//TilePtr for the platform tile (holds spritesource data, filename for png, tiletype)
	TilePtr platform;
	//TilePtr for the background tile (holds spritesource data, filename for png, tiletype)
	TilePtr background;

	TilePtr spikes;

	TilePtr ground;

	TilePtr corner0;
	TilePtr corner1;
	TilePtr corner2;
	TilePtr corner3;

	TilePtr brokenT;
	TilePtr brokenB;
	TilePtr brokenL;
	TilePtr brokenR;
	TilePtr brokenTL;
	TilePtr brokenTR;
	TilePtr brokenBL;
	TilePtr brokenBR;

	TilePtr WINDOWT;
	TilePtr WINDOWB;
	TilePtr WINDOWL;
	TilePtr WINDOWR;
	TilePtr WINDOWTL;
	TilePtr WINDOWTR;
	TilePtr WINDOWBL;
	TilePtr WINDOWBR;
	TilePtr WINDOWM;

	TilePtr INVISV;
	TilePtr INVISH;


}TileSet;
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

//Creates a tileset
TileSetPtr TileSetCreate(void)
{
	TileSetPtr newTileSet = calloc(1, sizeof(TileSet));
	if (newTileSet)
	{
		return newTileSet;
	}
	else
	{
		return NULL;
	}
}

//Frees a tileset
void TileSetFree(TileSetPtr* tileSet)
{
	if (tileSet)
	{
		//Free each of the tiles in the tileset
		if((*tileSet)->background)
			TileFree(&(*tileSet)->background);

		if ((*tileSet)->floor)
			TileFree(&(*tileSet)->floor);

		if ((*tileSet)->leftWall)
			TileFree(&(*tileSet)->leftWall);

		if ((*tileSet)->platform)
			TileFree(&(*tileSet)->platform);

		if ((*tileSet)->rightWall)
			TileFree(&(*tileSet)->rightWall);

		if ((*tileSet)->spikes)
			TileFree(&(*tileSet)->spikes);

		if ((*tileSet)->ground)
			TileFree(&(*tileSet)->ground);

		if ((*tileSet)->corner0)
			TileFree(&(*tileSet)->corner0);
		if ((*tileSet)->corner1)
			TileFree(&(*tileSet)->corner1);
		if ((*tileSet)->corner2)
			TileFree(&(*tileSet)->corner2);
		if ((*tileSet)->corner3)
			TileFree(&(*tileSet)->corner3);

		if ((*tileSet)->brokenT)
			TileFree(&(*tileSet)->brokenT);
		if ((*tileSet)->brokenB)
			TileFree(&(*tileSet)->brokenB);
		if ((*tileSet)->brokenL)
			TileFree(&(*tileSet)->brokenL);
		if ((*tileSet)->brokenR)
			TileFree(&(*tileSet)->brokenR);
		if ((*tileSet)->brokenTL)
			TileFree(&(*tileSet)->brokenTL);
		if ((*tileSet)->brokenTR)
			TileFree(&(*tileSet)->brokenTR);
		if ((*tileSet)->brokenBL)
			TileFree(&(*tileSet)->brokenBL);
		if ((*tileSet)->brokenBR)
			TileFree(&(*tileSet)->brokenBR);

		if ((*tileSet)->WINDOWT)
			TileFree(&(*tileSet)->WINDOWT);
		if ((*tileSet)->WINDOWB)
			TileFree(&(*tileSet)->WINDOWB);
		if ((*tileSet)->WINDOWL)
			TileFree(&(*tileSet)->WINDOWL);
		if ((*tileSet)->WINDOWR)
			TileFree(&(*tileSet)->WINDOWR);
		if ((*tileSet)->WINDOWTL)
			TileFree(&(*tileSet)->WINDOWTL);
		if ((*tileSet)->WINDOWTR)
			TileFree(&(*tileSet)->WINDOWTR);
		if ((*tileSet)->WINDOWBL)
			TileFree(&(*tileSet)->WINDOWBL);
		if ((*tileSet)->WINDOWBR)
			TileFree(&(*tileSet)->WINDOWBR);
		if ((*tileSet)->WINDOWM)
			TileFree(&(*tileSet)->WINDOWM);

		if ((*tileSet)->INVISV)
			TileFree(&(*tileSet)->INVISV);

		if ((*tileSet)->INVISH)
			TileFree(&(*tileSet)->INVISH);
			
		free(*tileSet);
		*tileSet = NULL;
	}
}

/*
(HOW TO MAKE TILESET TXTFILE)
dimension of tiles(Vector2d)
TileType
filename
TileType
filename
etc...
*/

//Reads png file paths for each of the tile types and places it into a tileset
void TileSetRead(TileSetPtr tileSet, const char* filename)
{
	if (tileSet && filename)
	{
		Stream stream = StreamOpen(filename);
		TraceMessage("Opened %s for read", filename);
		if (stream)
		{
			strcpy_s(tileSet->name, _countof(tileSet->name), StreamReadToken(stream));
			Vector2D dimensions;
			StreamReadVector2D(stream, &dimensions);
			tileSet->tileDimensions = dimensions;

			const char* token;
			char pathName[FILENAME_MAX] = "";
			bool loop = true;
			while (loop)
			{
				token = StreamReadToken(stream);
				if (!strcmp(token, "Floor"))
				{
					sprintf_s(pathName, _countof(pathName), "./Assets/Tilesets/%s/%sFloor.png", tileSet->name, tileSet->name);
					tileSet->floor = TileCreate(pathName, FLOOR);
					TileLoad(tileSet->floor);
				}
				if (!strcmp(token, "RightWall"))
				{
					sprintf_s(pathName, _countof(pathName), "./Assets/Tilesets/%s/%sRightWall.png", tileSet->name, tileSet->name);
					tileSet->rightWall = TileCreate(pathName, RIGHTWALL);
					TileLoad(tileSet->rightWall);
				}
				if (!strcmp(token, "LeftWall"))
				{
					sprintf_s(pathName, _countof(pathName), "./Assets/Tilesets/%s/%sLeftWall.png", tileSet->name, tileSet->name);
					tileSet->leftWall = TileCreate(pathName, LEFTWALL);
					TileLoad(tileSet->leftWall);
				}
				if (!strcmp(token, "Platform"))
				{
					sprintf_s(pathName, _countof(pathName), "./Assets/Tilesets/%s/%sPlatform.png", tileSet->name, tileSet->name);
					tileSet->platform = TileCreate(pathName, PLATFORM);
					TileLoad(tileSet->platform);
				}
				if (!strcmp(token, "Background"))
				{
					sprintf_s(pathName, _countof(pathName), "./Assets/Tilesets/%s/%sBackground.png", tileSet->name, tileSet->name);
					tileSet->background = TileCreate(pathName, BACKGROUND);
					TileLoad(tileSet->background);
				}
				if (!strcmp(token, "Spikes"))
				{
					sprintf_s(pathName, _countof(pathName), "./Assets/Tilesets/%s/%sSpikes.png", tileSet->name, tileSet->name);
					tileSet->spikes = TileCreate(pathName, SPIKES);
					TileLoad(tileSet->spikes);
				}
				if (!strcmp(token, "Ground"))
				{
					sprintf_s(pathName, _countof(pathName), "./Assets/Tilesets/%s/%sGround.png", tileSet->name, tileSet->name);
					tileSet->ground = TileCreate(pathName, GROUND);
					TileLoad(tileSet->ground);
				}
				if (!strcmp(token, "Corner0"))
				{
					sprintf_s(pathName, _countof(pathName), "./Assets/Tilesets/%s/%sCorner0.png", tileSet->name, tileSet->name);
					tileSet->corner0 = TileCreate(pathName, CORNER0);
					TileLoad(tileSet->corner0);
				}
				if (!strcmp(token, "Corner1"))
				{
					sprintf_s(pathName, _countof(pathName), "./Assets/Tilesets/%s/%sCorner1.png", tileSet->name, tileSet->name);
					tileSet->corner1 = TileCreate(pathName, CORNER1);
					TileLoad(tileSet->corner1);
				}
				if (!strcmp(token, "Corner2"))
				{
					sprintf_s(pathName, _countof(pathName), "./Assets/Tilesets/%s/%sCorner2.png", tileSet->name, tileSet->name);
					tileSet->corner2 = TileCreate(pathName, CORNER2);
					TileLoad(tileSet->corner2);
				}
				if (!strcmp(token, "Corner3"))
				{
					sprintf_s(pathName, _countof(pathName), "./Assets/Tilesets/%s/%sCorner3.png", tileSet->name, tileSet->name);
					tileSet->corner3 = TileCreate(pathName, CORNER3);
					TileLoad(tileSet->corner3);
				}
				if (!strcmp(token, "BROKENT"))
				{
					sprintf_s(pathName, _countof(pathName), "./Assets/Tilesets/%s/%sBROKENT.png", tileSet->name, tileSet->name);
					tileSet->brokenT = TileCreate(pathName, BROKENT);
					TileLoad(tileSet->brokenT);
				}
				if (!strcmp(token, "BROKENB"))
				{
					sprintf_s(pathName, _countof(pathName), "./Assets/Tilesets/%s/%sBROKENB.png", tileSet->name, tileSet->name);
					tileSet->brokenB = TileCreate(pathName, BROKENB);
					TileLoad(tileSet->brokenB);
				}
				if (!strcmp(token, "BROKENL"))
				{
					sprintf_s(pathName, _countof(pathName), "./Assets/Tilesets/%s/%sBROKENL.png", tileSet->name, tileSet->name);
					tileSet->brokenL = TileCreate(pathName, BROKENL);
					TileLoad(tileSet->brokenL);
				}
				if (!strcmp(token, "BROKENR"))
				{
					sprintf_s(pathName, _countof(pathName), "./Assets/Tilesets/%s/%sBROKENR.png", tileSet->name, tileSet->name);
					tileSet->brokenR = TileCreate(pathName, BROKENR);
					TileLoad(tileSet->brokenR);
				}
				if (!strcmp(token, "BROKENTL"))
				{
					sprintf_s(pathName, _countof(pathName), "./Assets/Tilesets/%s/%sBROKENTL.png", tileSet->name, tileSet->name);
					tileSet->brokenTL = TileCreate(pathName, BROKENTL);
					TileLoad(tileSet->brokenTL);
				}
				if (!strcmp(token, "BROKENTR"))
				{
					sprintf_s(pathName, _countof(pathName), "./Assets/Tilesets/%s/%sBROKENTR.png", tileSet->name, tileSet->name);
					tileSet->brokenTR = TileCreate(pathName, BROKENTR);
					TileLoad(tileSet->brokenTR);
				}
				if (!strcmp(token, "BROKENBL"))
				{
					sprintf_s(pathName, _countof(pathName), "./Assets/Tilesets/%s/%sBROKENBL.png", tileSet->name, tileSet->name);
					tileSet->brokenBL = TileCreate(pathName, BROKENBL);
					TileLoad(tileSet->brokenBL);
				}
				if (!strcmp(token, "BROKENBR"))
				{
					sprintf_s(pathName, _countof(pathName), "./Assets/Tilesets/%s/%sBROKENBR.png", tileSet->name, tileSet->name);
					tileSet->brokenBR = TileCreate(pathName, BROKENBR);
					TileLoad(tileSet->brokenBR);
				}

				if (!strcmp(token, "WINDOWT"))
				{
					sprintf_s(pathName, _countof(pathName), "./Assets/Tilesets/%s/%sWINDOWT.png", tileSet->name, tileSet->name);
					tileSet->WINDOWT = TileCreate(pathName, WINDOWT);
					TileLoad(tileSet->WINDOWT);
				}
				if (!strcmp(token, "WINDOWB"))
				{
					sprintf_s(pathName, _countof(pathName), "./Assets/Tilesets/%s/%sWINDOWB.png", tileSet->name, tileSet->name);
					tileSet->WINDOWB = TileCreate(pathName, WINDOWB);
					TileLoad(tileSet->WINDOWB);
				}
				if (!strcmp(token, "WINDOWL"))
				{
					sprintf_s(pathName, _countof(pathName), "./Assets/Tilesets/%s/%sWINDOWL.png", tileSet->name, tileSet->name);
					tileSet->WINDOWL = TileCreate(pathName, WINDOWL);
					TileLoad(tileSet->WINDOWL);
				}
				if (!strcmp(token, "WINDOWR"))
				{
					sprintf_s(pathName, _countof(pathName), "./Assets/Tilesets/%s/%sWINDOWR.png", tileSet->name, tileSet->name);
					tileSet->WINDOWR = TileCreate(pathName, WINDOWR);
					TileLoad(tileSet->WINDOWR);
				}
				if (!strcmp(token, "WINDOWTL"))
				{
					sprintf_s(pathName, _countof(pathName), "./Assets/Tilesets/%s/%sWINDOWTL.png", tileSet->name, tileSet->name);
					tileSet->WINDOWTL = TileCreate(pathName, WINDOWTL);
					TileLoad(tileSet->WINDOWTL);
				}
				if (!strcmp(token, "WINDOWTR"))
				{
					sprintf_s(pathName, _countof(pathName), "./Assets/Tilesets/%s/%sWINDOWTR.png", tileSet->name, tileSet->name);
					tileSet->WINDOWTR = TileCreate(pathName, WINDOWTR);
					TileLoad(tileSet->WINDOWTR);
				}
				if (!strcmp(token, "WINDOWBL"))
				{
					sprintf_s(pathName, _countof(pathName), "./Assets/Tilesets/%s/%sWINDOWBL.png", tileSet->name, tileSet->name);
					tileSet->WINDOWBL = TileCreate(pathName, WINDOWBL);
					TileLoad(tileSet->WINDOWBL);
				}
				if (!strcmp(token, "WINDOWBR"))
				{
					sprintf_s(pathName, _countof(pathName), "./Assets/Tilesets/%s/%sWINDOWBR.png", tileSet->name, tileSet->name);
					tileSet->WINDOWBR = TileCreate(pathName, WINDOWBR);
					TileLoad(tileSet->WINDOWBR);
				}
				if (!strcmp(token, "WINDOWM"))
				{
					sprintf_s(pathName, _countof(pathName), "./Assets/Tilesets/%s/%sWINDOWM.png", tileSet->name, tileSet->name);
					tileSet->WINDOWM = TileCreate(pathName, WINDOWM);
					TileLoad(tileSet->WINDOWM);
				}

				if (!strcmp(token, "INVISV"))
				{
					sprintf_s(pathName, _countof(pathName), "./Assets/Tilesets/invisibleVertical.png");
					tileSet->INVISV = TileCreate(pathName, INVISV);
					TileLoad(tileSet->INVISV);
				}
				if (!strcmp(token, "INVISH"))
				{
					sprintf_s(pathName, _countof(pathName), "./Assets/Tilesets/invisibleHorizontal.png");
					tileSet->INVISH = TileCreate(pathName, INVISH);
					TileLoad(tileSet->INVISH);
				}
				if ((int)strlen(token) <= 0)
				{
					loop = false;
				}
			}
			StreamClose(&stream);
			TraceMessage("Closed %s file.", filename);
		}
	}
}

//Gets the spritesource from a given tileset and tiletype (FLOOR=0, RIGHTWALL=1, LEFTWALL=2, PLATFORM=3, BACKGROUND=4)
SpriteSourcePtr TileSetGetTileSpriteSource(TileSetPtr tileSet, int tileType)
{
	if (tileSet)
	{
		switch (tileType)
		{
		case FLOOR:
			return TileGetSpriteSource(tileSet->floor);
			break;
		case RIGHTWALL:
			return TileGetSpriteSource(tileSet->rightWall);
			break;
		case LEFTWALL:
			return TileGetSpriteSource(tileSet->leftWall);
			break;
		case PLATFORM:
			return TileGetSpriteSource(tileSet->platform);
			break;
		case BACKGROUND:
			return TileGetSpriteSource(tileSet->background);
			break;
		case SPIKES:
			return TileGetSpriteSource(tileSet->spikes);
			break;
		case GROUND:
			return TileGetSpriteSource(tileSet->ground);
			break;
		case CORNER0:
			return TileGetSpriteSource(tileSet->corner0);
			break;
		case CORNER1:
			return TileGetSpriteSource(tileSet->corner1);
			break;
		case CORNER2:
			return TileGetSpriteSource(tileSet->corner2);
			break;
		case CORNER3:
			return TileGetSpriteSource(tileSet->corner3);
			break;
		case BROKENT:
			return TileGetSpriteSource(tileSet->brokenT);
			break;
		case BROKENB:
			return TileGetSpriteSource(tileSet->brokenB);
			break;
		case BROKENL:
			return TileGetSpriteSource(tileSet->brokenL);
			break;
		case BROKENR:
			return TileGetSpriteSource(tileSet->brokenR);
			break;
		case BROKENTL:
			return TileGetSpriteSource(tileSet->brokenTL);
			break;
		case BROKENTR:
			return TileGetSpriteSource(tileSet->brokenTR);
			break;
		case BROKENBL:
			return TileGetSpriteSource(tileSet->brokenBL);
			break;
		case BROKENBR:
			return TileGetSpriteSource(tileSet->brokenBR);
			break;

		case WINDOWT:
			return TileGetSpriteSource(tileSet->WINDOWT);
			break;
		case WINDOWB:
			return TileGetSpriteSource(tileSet->WINDOWB);
			break;
		case WINDOWL:
			return TileGetSpriteSource(tileSet->WINDOWL);
			break;
		case WINDOWR:
			return TileGetSpriteSource(tileSet->WINDOWR);
			break;
		case WINDOWTL:
			return TileGetSpriteSource(tileSet->WINDOWTL);
			break;
		case WINDOWTR:
			return TileGetSpriteSource(tileSet->WINDOWTR);
			break;
		case WINDOWBL:
			return TileGetSpriteSource(tileSet->WINDOWBL);
			break;
		case WINDOWBR:
			return TileGetSpriteSource(tileSet->WINDOWBR);
			break;
		case WINDOWM:
			return TileGetSpriteSource(tileSet->WINDOWM);
			break;
		case INVISV:
			return TileGetSpriteSource(tileSet->INVISV);
		case INVISH:
			return TileGetSpriteSource(tileSet->INVISH);
			break;
		}
	}
	return NULL;
}

//Returns the dimensions of each of the tileset tile pngs (ie. 32 pixels by 32 pixels)
Vector2D TileSetGetTileDimensions(TileSetPtr tileSet)
{
	if (tileSet)
		return tileSet->tileDimensions;
	
	Vector2D zero; Vector2DZero(&zero);
	return zero;
}

bool TileIsBackgroundTile(int type)
{
	if (type == BACKGROUND || type == GROUND 
		|| type == BROKENT || type == BROKENB || type == BROKENL || type == BROKENR || type == BROKENTL || type == BROKENTR || type == BROKENBL || type == BROKENBR
		|| type == WINDOWT || type == WINDOWB || type == WINDOWL || type == WINDOWR || type == WINDOWTL || type == WINDOWTR || type == WINDOWBL || type == WINDOWBR || type == WINDOWM)
	{
		return true;
	}
	return false;
}
bool TileIsForegroundTile(int type)
{
	if (type == PLATFORM || type == RIGHTWALL || type == LEFTWALL || type == FLOOR || type == SPIKES
		|| type == CORNER0 || type == CORNER1 || type == CORNER2 || type == CORNER3 || type == INVISV || type == INVISH)
	{
		return true;
	}
	return false;
}


//------------------------------------------------------------------------------
// Private Functions:
//------------------------------------------------------------------------------

