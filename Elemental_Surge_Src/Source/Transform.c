//------------------------------------------------------------------------------
//
// Filename: Transform.c
// Authors : Anthon Reid
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "AEEngine.h"
#include "Transform.h"
#include "Vector2D.h"
#include "Stream.h"
#include "Matrix2D.h"
#include "LevelOverseer.h"


//------------------------------------------------------------------------------
// Private Constants:
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Private Structures:
//------------------------------------------------------------------------------
// You are free to change the contents of this structure as long as you do not
//   change the public interface declared in the header.
typedef struct Transform
{
	// The translation (or world position) of a game object.
	Vector2D	translation;

	// The rotation (or orientation) of a game object (in radians).
	float	rotation;

	// The scale (or size) of a game object.
	// (Hint: This should be initialized to (1, 1).)
	Vector2D	scale;

	// The transformation matrix resulting from concatenating the 
//	 matrix = Translation*Rotation*Scale matrices.
	Matrix2D	matrix;

	// True if the transformation matrix needs to be recalculated.
	// (Hint: this should be initialized to true.)
	bool	isDirty;

} Transform;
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


// Dynamically allocate a new transform object.
// (Hint: Use calloc() to ensure that all member variables are initialized to 0.)
// (Hint: Failing to initialize the scale values to non-zero values will result in invisible sprites.)
// Returns:
//	 If the memory allocation was successful,
//	   then return a pointer to the allocated memory,
//	   else return NULL.
TransformPtr TransformCreate(void)
{
	TransformPtr transform = calloc(1, sizeof(Transform));

	if (transform)
	{
		transform->scale.x = 1;
		transform->scale.y = 1;
		transform->isDirty = true;
		return transform;
	}

	return NULL;
}

// Free the memory associated with a transform object.
// (Also, set the transform pointer to NULL.)
// Params:
//	 transform = Pointer to the transform pointer.
void TransformFree(TransformPtr* transform)
{
	if(transform)
	{
		free(*transform);
		*transform = NULL;
	}
}

// Read the properties of a Transform component from a file.
// [NOTE: Read the translation value using StreamReadVector2D.]
// [NOTE: Read the rotation value using StreamReadFloat.]
// [NOTE: Read the scale value using StreamReadVector2D.]
// Params:
//	 physics = Pointer to the Transform component.
//	 stream = Pointer to the data stream used for reading.
void TransformRead(TransformPtr transform, Stream stream)
{
	if (stream && transform)
	{
		StreamReadVector2D(stream, &transform->translation);
		transform->rotation = StreamReadFloat(stream);
		StreamReadVector2D(stream, &transform->scale);
	}
}

// Read the properties of a Transform component from a file.
// [NOTE: Read the translation value using StreamReadVector2D.]
// [NOTE: Read the rotation value using StreamReadFloat.]
// [NOTE: Read the scale value using StreamReadVector2D.]
// Params:
//	 physics = Pointer to the Transform component.
//	 stream = Pointer to the data stream used for reading.
void HitboxRead(TransformPtr hitbox, Stream stream)
{
	if (stream && hitbox)
	{
		StreamReadVector2D(stream, &hitbox->translation);
		hitbox->rotation = StreamReadFloat(stream);
		StreamReadVector2D(stream, &hitbox->scale);
	}
}

// Get the translation of a transform component.
// Params:
//	 transform = Pointer to the transform object.
// Returns:
//	 If the transform pointer is valid,
//		then return a pointer to the component's translation structure,
//		else return a NULL pointer.
const Vector2D* TransformGetTranslation(const TransformPtr transform)
{
	if (transform)
	{
		return &transform->translation;
	}
	else
	{
		return NULL;
	}
}

const Vector2D* HitboxGetTranslation(const TransformPtr hitbox)
{
	if (hitbox)
	{
		return &hitbox->translation;
	}
	else
	{
		return NULL;
	}
}



// Get the rotation value of a transform component.
// Params:
//	 transform = Pointer to the transform object.
// Returns:
//	 If the transform pointer is valid,
//		then return the component's rotation value (in radians),
//		else return 0.0f.
float TransformGetRotation(const TransformPtr transform)
{
	if (transform)
	{
		return transform->rotation;
	}
	else
	{
		return 0.0f;
	}
}

// Get the scale of a transform component.
// Params:
//	 transform = Pointer to the transform object.
// Returns:
//	 If the transform pointer is valid,
//		then return a pointer to the component's scale structure,
//		else return a NULL pointer.
const Vector2D* TransformGetScale(const TransformPtr transform)
{
	if (transform)
	{
		return &transform->scale;
	}
	else
	{
		return NULL;
	}
}

const Vector2D* HitboxGetScale(const TransformPtr hitbox)
{
	if (hitbox)
	{
		return &hitbox->scale;
	}
	else
	{
		return NULL;
	}
}

// Set the translation of a transform component.
// Params:
//	 transform = Pointer to the transform component.
//	 translation = Pointer to a translation vector.
void TransformSetTranslation(TransformPtr transform, const Vector2D* translation)
{
	if (transform && translation)
	{
		transform->translation = *translation;
		transform->isDirty = true;
	}

}

void HitboxSetTranslation(TransformPtr hitbox, const Vector2D* translation)
{
	if (hitbox && translation)
	{
		hitbox->translation = *translation;
		hitbox->isDirty = true;
	}

}

// Set the rotation of a transform component.
// Params:
//	 transform = Pointer to the transform component.
//	 rotation = The rotation value (in radians).
void TransformSetRotation(TransformPtr transform, float rotation)
{
	if (transform)
	{
		transform->rotation = rotation;
		transform->isDirty = true;
	}
}

// Set the scale of a transform component.
// Params:
//	 transform = Pointer to the transform component.
//	 translation = Pointer to a scale vector.
void TransformSetScale(TransformPtr transform, const Vector2D* scale)
{
	if (transform && scale)
	{
		transform->scale = *scale;
		transform->isDirty = true;
	}
}

void HitboxSetScale(TransformPtr hitbox, const Vector2D* scale)
{
	if (hitbox && scale)
	{
		hitbox->scale = *scale;
		//transform->isDirty = true;
	}
}


// Get the transform matrix, based upon translation, rotation and scale settings.
// (HINT: If the isDirty flag is true, then recalculate the transform matrix.)
// Params:
//	 transform = Pointer to the transform object.
// Returns:
//	 If the transform pointer is valid,
//		then return a pointer to the component's matrix structure,
//		else return a NULL pointer.
Matrix2D* TransformGetMatrix(const TransformPtr transform)
{
	if (transform)
	{
		if (transform->isDirty)
		{
			Matrix2D scaleMatrix, rotationMatrix, translationMatrix, resultMatrix;
			Matrix2DScale(&scaleMatrix, transform->scale.x, transform->scale.y);
			Matrix2DRotRad(&rotationMatrix, transform->rotation);
			Matrix2DTranslate(&translationMatrix, transform->translation.x, transform->translation.y);

			Matrix2DConcat(&resultMatrix, &rotationMatrix, &scaleMatrix);
			Matrix2DConcat(&transform->matrix, &translationMatrix, &resultMatrix);

			transform->isDirty = false;

		}

		AEGfxSetTransform(transform->matrix.m);

		return &transform->matrix;
	}

	return NULL;
}