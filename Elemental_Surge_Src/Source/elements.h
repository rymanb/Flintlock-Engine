//------------------------------------------------------------------------------
//
// Filename: elements.h
// Authors : Anthon Reid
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
	typedef struct GameObject* GameObjectPtr;
	typedef struct Camera* CameraPtr;
	typedef struct Player Player;
	typedef enum objectList objectList;
	typedef struct Map* MapPtr;

	typedef enum RuneState RuneState;
//------------------------------------------------------------------------------
// Public Constants:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Public Structures:
//------------------------------------------------------------------------------
typedef enum Elements
{
	POWERLESS,
	FIRE,
	LIGHTNING,
	EARTH,
	ELEMENTS

}Elements;

typedef enum RuneState
{
	MEH = -1,
	CLAIMED,
	UNCLAIMED,
	RUNESTATE

}RuneState;

//typedef enum objectList { NORUNE, EARTHOBJ, FIREOBJ, LIGHTNINGOBJ, PROP } objectList;
typedef enum elementState { LOCKED, UNLOCKING, UNLOCKED,  ELEMENTSTATE} ElementState;
//------------------------------------------------------------------------------
// Public Variables:
//------------------------------------------------------------------------------
ElementState FireElement;
ElementState LightningElement;
ElementState EarthElement;

//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------

// Initialize the ...
void elementInit();

void elementLoad();

void ElementsUnload();

void ElementShutdown();

void ElementsUpdate(Player*, float);

void ElementsDraw();

Elements getElement();

float getElementTimer();

void setElement(Elements element);

void giveAllElements(void);

//------------------------------------------------------------------------------

#ifdef __cplusplus
}                       /* End of extern "C" { */
#endif

