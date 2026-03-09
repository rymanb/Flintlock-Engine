//------------------------------------------------------------------------------
//
// Filename: Minimap.h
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
	typedef struct Minimap* MinimapPtr;
	typedef struct Vector2D Vector2D;
	typedef struct Camera* CameraPtr;
	typedef struct MapManager MapManager;
	typedef struct Player Player;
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
	MinimapPtr MinimapCreate();
	void MinimapLoad(MapManager* map, Vector2D location, Vector2D scale);
	void MinimapUnload(MapManager* map);
	void MinimapDraw(MapManager* map, Player* player, CameraPtr camera);
	void MinimapUpdate(MapManager* map, Player* player);

//------------------------------------------------------------------------------

#ifdef __cplusplus
}                       /* End of extern "C" { */
#endif

