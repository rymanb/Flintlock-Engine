//------------------------------------------------------------------------------
//
// Filename: Sprite.c
// Authors : Anthon Reid
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "AEEngine.h"
#include "Sprite.h"
#include "Stream.h"
#include "Transform.h"
#include "Trace.h"
#include "AEMath.h"
#include "SpriteSource.h"
#include "Vector2D.h"
#include "Mesh.h"
#include "Matrix2D.h"

//------------------------------------------------------------------------------
// Private Constants:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Private Structures:
//------------------------------------------------------------------------------
// You are free to change the contents of this structure as long as you do not
//   change the public interface declared in the header.
typedef struct Sprite
{
	// The frame currently being displayed (for sprite sheets).
	unsigned int frameIndex;

	// The alpha transparency to use when drawing the sprite.
	float alpha;

	// The sprite source used when drawing (NULL = simple colored mesh).
	SpriteSourcePtr spriteSource;

	// The mesh used to draw the sprite.
	AEGfxVertexList* mesh;

	// Zero-terminated string used to display sprite text.
	const char* text;

} Sprite;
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

// Dynamically allocate a new sprite object.
// (Hint: Use calloc() to ensure that all member variables are initialized to 0.)
// (NOTE: Make sure to initialize the 'alpha' member variable to 1.0f.)
// Returns:
//	 If the memory allocation was successful,
//	   then return a pointer to the allocated memory,
//	   else return NULL.
SpritePtr SpriteCreate(void)
{
	SpritePtr sprite = calloc(1, sizeof(Sprite));

	if (sprite)
	{
		sprite->alpha = 1.0f;

		return sprite;
	}

	return NULL;
}

// Free the memory associated with a sprite object.
// (Also, set the sprite pointer to NULL.)
// Params:
//	 sprite = Pointer to the sprite pointer.
void SpriteFree(SpritePtr* sprite)
{
	if (sprite && * sprite)
	{
		free(*sprite);
		*sprite = NULL;
	}
}

// Read the properties of a Sprite component from a file.
// [NOTE: Read the frameIndex value using StreamReadInt.]
// [NOTE: Read the alpha value using StreamReadFloat.]
// Params:
//	 sprite = Pointer to the Sprite component.
//	 stream = Pointer to the data stream used for reading.
void SpriteRead(SpritePtr sprite, Stream stream)
{
	if (sprite && stream)
	{
		sprite->frameIndex = StreamReadInt(stream);
		sprite->alpha = StreamReadFloat(stream);
	}
}

// Draw a sprite (Sprite can be textured or untextured).
// Params:
//	 sprite = Pointer to the sprite object.
//   transform = Pointer to the sprite object's transform.

void SpriteDrawAdvancedPro(const Sprite* sprite, TransformPtr transform, float tintR, float tintG, float tintB, float tintA, AEGfxBlendMode blendmode, bool applyScaling)
{
	if (sprite->spriteSource)
	{
		AEGfxSetRenderMode(AE_GFX_RM_TEXTURE);
	}
	else
	{
		AEGfxSetRenderMode(AE_GFX_RM_COLOR);
	}



	// Set transparency (range 0.0f – 1.0f)
	AEGfxSetTransparency(sprite->alpha);
	// Set blend color (RGBA, A = “strength” of blend)
	//AEGfxSetBlendMode(AE_GFX_BM_MULTIPLY);
	AEGfxSetBlendColor(0.0f, 0.0f, 0.0, 0.0f);
	AEGfxSetBlendMode(blendmode);
	AEGfxSetTintColor(tintR, tintG, tintB, tintA);

	if (transform)
	{
		if (sprite->text == NULL)
		{
			Matrix2D trans = *TransformGetMatrix(transform);
			if (applyScaling)
			{
				Matrix2DApplyWindowScaling(&trans);
			}
			MeshRender(sprite->mesh, sprite->spriteSource, &trans, sprite->frameIndex);
		}
		else
		{
			Matrix2D matrix = *TransformGetMatrix(transform);
			
			if (applyScaling)
			{
				Matrix2DApplyWindowScaling(&matrix);
			}
			Vector2D scale = *TransformGetScale(transform);
			scale.x *= .75;

			int notNewLines = 0;
			Matrix2D offset;
			const char* text = sprite->text;
			int index;
			while (*text)
			{
					
				if (*text == '\n') {

					Matrix2DTranslate(&offset, -scale.x*notNewLines, -scale.y - 10);
					notNewLines = 0;
				}
				else {

					++notNewLines;
					Matrix2DTranslate(&offset, scale.x, 0);
				}
				index = *text - 32;
				MeshRender(sprite->mesh, sprite->spriteSource, &matrix, index);
				++text;

				Matrix2DConcat(&matrix, &offset, &matrix);
				AEGfxMeshDraw(sprite->mesh, AE_GFX_MDM_TRIANGLES);
			}

		}
	}
}

void SpriteDrawWithoutScaling(const Sprite* sprite, TransformPtr transform)
{
	SpriteDrawAdvancedPro(sprite, transform, 1.0f, 1.0f, 1.0f, 1.0f, AE_GFX_BM_BLEND, false);
}

void SpriteDrawAdvanced(const Sprite* sprite, TransformPtr transform, float tintR, float tintG, float tintB, float tintA, AEGfxBlendMode blendmode)
{
	SpriteDrawAdvancedPro(sprite, transform, tintR, tintG, tintB, tintA, blendmode, true);
}

void SpriteDraw(const Sprite* sprite, TransformPtr transform)
{
	SpriteDrawAdvanced(sprite, transform, 1.0f, 1.0f, 1.0f, 1.0f, AE_GFX_BM_BLEND);
}


// Get a sprite's alpha value.
// Params:
//	 sprite = Pointer to the sprite object.
// Returns:
//	 If the pointer is valid,
//		then return the sprite's alpha value (a value between 0.0f and 1.0f),
//		else return 0.0f.
float SpriteGetAlpha(SpritePtr sprite)
{
	if (sprite)
	{
		if (sprite->alpha >= 0.0f &&
			sprite->alpha <= 1.0f)
		{
			return sprite->alpha;
		}
	}

	return 0.0f;
}

AEGfxVertexList* SpriteGetMesh(SpritePtr sprite)
{
	if (sprite)
	{
		return sprite->mesh;
	}

	return NULL;
}

SpriteSourcePtr SpritegetSpriteSource(SpritePtr sprite)
{
	if (sprite)
	{
		return sprite->spriteSource;
	}
	return NULL;
}
// Set a sprite's alpha value.
// (NOTE: Make sure to clamp the resulting alpha value between 0.0f and 1.0f, as the
//	input value might be outside of this range.)
// (HINT: See AEClamp in AEMath.h.)
// Params:
//	 sprite = Pointer to the sprite object.
//   newAlpha = The sprite's new alpha value.
void SpriteSetAlpha(SpritePtr sprite, float newAlpha)
{
	if (sprite && newAlpha)
	{
		sprite->alpha = AEClamp(newAlpha, 0.0f, 1.0);
	}
}

// Set the sprite's current frame.
// (NOTE: You must verify that the frameIndex parameter is within the
//	range [0 to frame count] before changing the sprite's frame index!)
// Params:
//	 sprite = Pointer to the sprite object.
//   frameIndex = New frame index for the sprite (0 .. frame count).
// ADDITIONAL REQUIREMENTS:
// - This function must make the following function call:
//     TraceMessage("SpriteSetFrame: frame index = %d", frameIndex);
void SpriteSetFrame(SpritePtr sprite, unsigned int frameIndex)
{
	if (sprite)
	{
		sprite->frameIndex = frameIndex;
		TraceMessage("SpriteSetFrame: frame index = %d", frameIndex);   
	}
}

// Set the sprite's mesh.
// (NOTE: This mesh may be textured or untextured.)
// (NOTE: This mesh may contain any number of triangles.)
// Params:
//	 sprite = Pointer to the sprite object.
//   mesh = Pointer to a mesh created using the Alpha Engine.
void SpriteSetMesh(SpritePtr sprite, AEGfxVertexList* mesh)
{
	if (sprite && mesh)
	{
		sprite->mesh = mesh;
	}
}

// Set a new SpriteSource for the specified sprite.
// (NOTE: The spriteSource parameter may be NULL.  This will remove an existing
//	texture from a sprite and cause the sprite to be displayed as a colored mesh.)
// Params:
//	 sprite = Pointer to the sprite to be modified.
//	 spriteSource = A new sprite source for the sprite (this pointer may be NULL).
void SpriteSetSpriteSource(SpritePtr sprite, SpriteSourcePtr spriteSource)
{
	if (sprite)
	{
		sprite->spriteSource = spriteSource;
	}
}

// Assign a text string to a sprite object.  This will allow a sequence of
//	 characters to be displayed as text.
// (NOTE: The text parameter may be NULL.  This will remove an existing text
//	 string from a sprite and cause the sprite to be displayed normally.)
// Params:
//	 sprite = Pointer to the sprite to be modified.
//	 text = Pointer to a zero-terminated array of characters.
void SpriteSetText(SpritePtr sprite, const char* text)
{
	if (sprite && text)
	{
		sprite->text = text;
	}	
}

//------------------------------------------------------------------------------
// Private Functions:
//------------------------------------------------------------------------------

