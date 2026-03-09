//------------------------------------------------------------------------------
//
// Filename: TileSet.h
// Authors : Cyrus Bozorgzad
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

#pragma once

//------------------------------------------------------------------------------
// Include Files:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------

#ifdef __cplusplus
extern "C" {
	/* Assume C declarations for C++ */
#endif

//------------------------------------------------------------------------------
// Forward References:
//------------------------------------------------------------------------------
typedef struct TileSet* TileSetPtr;
typedef struct SpriteSource *SpriteSourcePtr;
typedef struct Vector2D Vector2D;

typedef enum TileType
{
	TILEINVALID = -1,
	FLOOR,
	RIGHTWALL,
	LEFTWALL,
	PLATFORM,
	BACKGROUND, 
	SPIKES,
	GROUND,
	CORNER0,
	CORNER1,
	CORNER2,
	CORNER3,
	BROKENT,
	BROKENB,
	BROKENL,
	BROKENR,
	BROKENTL,
	BROKENTR,
	BROKENBL,
	BROKENBR,
	WINDOWT,
	WINDOWB,
	WINDOWL,
	WINDOWR,
	WINDOWTL,
	WINDOWTR,
	WINDOWBL,
	WINDOWBR,
	WINDOWM,
	INVISV,
	INVISH,	
	TILETYPE
} TileType;

typedef struct AEGfxTexture* AEGfxTexturePtr;
//------------------------------------------------------------------------------
// Public Constants:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Structures:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Variables:
//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------

TileSetPtr TileSetCreate(void);
void TileSetFree(TileSetPtr* tileSet);
void TileSetRead(TileSetPtr tileSet, const char* filename);
SpriteSourcePtr TileSetGetTileSpriteSource(TileSetPtr tileSet, int tileType);
Vector2D TileSetGetTileDimensions(TileSetPtr tileSet);
bool TileIsForegroundTile(int type);
bool TileIsBackgroundTile(int type);


//------------------------------------------------------------------------------

#ifdef __cplusplus
}                       /* End of extern "C" { */
#endif

