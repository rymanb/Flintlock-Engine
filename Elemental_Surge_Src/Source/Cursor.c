//------------------------------------------------------------------------------
//
// Filename: Cursor.c
// Authors : Anthon Reid
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "Cursor.h"
#include "elements.h"
#include "AEEngine.h"
#include "player.h"
#include "GameObject.h"
#include "GameObjectFactory.h"
#include "Physics.h"
#include "Transform.h"
#include "Vector2D.h"
#include "elements.h"
#include "Mesh.h"
#include "SpriteSource.h"
#include "Transform.h"
#include "Sprite.h"
#include "Random.h"
#include "Animation.h"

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
void setCursorAnim(Cursor* cursor, Elements element);
//------------------------------------------------------------------------------
// Public Functions:
//------------------------------------------------------------------------------

void CursorLoad(Cursor* cursor)
{
	cursor->mesh = MeshCreateQuad(0.5f, 0.5f, 1.0f / 2, 1.0f / 2, "Mesh2x2");

	cursor->texture[FIRE] = AEGfxTextureLoad("Assets/Cursor/FireCursor.png");
	AE_ASSERT_MESG(cursor->texture[FIRE], "Failed to create texture1!!");
	cursor->texture[LIGHTNING] = AEGfxTextureLoad("Assets/Cursor/LightningCursor.png");
	AE_ASSERT_MESG(cursor->texture[LIGHTNING], "Failed to create texture1!!");
	cursor->texture[EARTH] = AEGfxTextureLoad("Assets/Cursor/EarthCursor.png");
	AE_ASSERT_MESG(cursor->texture[EARTH], "Failed to create texture1!!");


	
	for (int i = 0; i < ELEMENTS; i++)
	{
		cursor->CursorSrc[i] = SpriteSourceCreate(2, 2, cursor->texture[i]);

	}
}
// Initialize the ...
void CursorInit(Cursor* cursor)
{
	cursor->Cursor = GameObjectFactoryBuild("Cursor");

	if (cursor)
	{
		int range = RandomRange(0, 100);
		int element = 0;

			if (range >= 67 && range <= 100)
			{
				element = FIRE;
			}
			if (range >= 34 && range < 67)
			{
				element = LIGHTNING;
			}
			
			if (range < 34)
			{
				element = EARTH;
			}

			setCursorAnim(cursor, element);
	}
}

// Update the ...
// Params:
//	 dt = Change in time (in seconds) since the last game loop.
void CursorUpdate(Cursor* cursor, float dt)
{
	if (cursor)
	{
		GameObjectUpdate(cursor->Cursor, dt);
	}
}

void CursorDraw(Cursor* cursor, CameraPtr camera)
{
	if (cursor)
	{
		GameObjectDraw(cursor->Cursor, camera);
	}
}


// Shutdown the ...
void CursorShutdown(Cursor* cursor)
{
	if (cursor)
	{
		if (cursor->Cursor)
		{
			GameObjectFree(&cursor->Cursor);
		}
	}
}

void CursorUnload(Cursor* cursor)
{
	if (cursor)
	{
		for (int i = 0; i < ELEMENTS; i++)
		{
			if (cursor->texture[i])
			{
				AEGfxTextureUnload(cursor->texture[i]);
			}
			if (cursor->CursorSrc[i])
			{
				SpriteSourceFree(&cursor->CursorSrc[i]);
			}
		}

		AEGfxMeshFree(cursor->mesh);
	}
}


//------------------------------------------------------------------------------
// Private Functions:
//------------------------------------------------------------------------------
void setCursorAnim(Cursor* cursor, Elements element)
{
	if (cursor)
	{
		if (cursor->Element != element)
		{
			SpritePtr sprite = GameObjectGetSprite(cursor->Cursor);
			AnimationPtr animation = GameObjectGetAnimation(cursor->Cursor);

			switch (element)
			{
			case FIRE:
				SpriteSetMesh(sprite, cursor->mesh);
				SpriteSetSpriteSource(sprite, cursor->CursorSrc[FIRE]);
				AnimationPlay(animation, 4, 0.1f, true);
				break;
			case EARTH:
				SpriteSetMesh(sprite, cursor->mesh);
				SpriteSetSpriteSource(sprite, cursor->CursorSrc[EARTH]);
				AnimationPlay(animation, 4, 0.1f, true);
				break;
			case LIGHTNING:
				SpriteSetMesh(sprite, cursor->mesh);
				SpriteSetSpriteSource(sprite, cursor->CursorSrc[LIGHTNING]);
				AnimationPlay(animation, 4, 0.1f, true);
				break;
			default:
				break;
			}
		}
	}
}
