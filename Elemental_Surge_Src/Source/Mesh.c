//------------------------------------------------------------------------------
//
// Filename: Mesh.c
// Authors : Anthon Reid
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.
//
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "AEEngine.h"
#include "Mesh.h"
#include "SpriteSource.h"
#include "Matrix2D.h"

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

// Create a quadrilateral mesh using the Alpha Engine.
// Params:
//	 xHalfSize = The X half-size of the mesh.
//	 yHalfSize = The Y half-size of the mesh.
//   uSize = The U size of the mesh, relative to texture coordinates (0.0 .. 1.0).
//   vSize = The V size of the mesh, relative to texture coordinates (0.0 .. 1.0).
//	 name = A name for the mesh.  Currently used only for error messaging.
// Returns:
//	 If the mesh was created successfully,
//	   then return a pointer to the created mesh,
//	   else return NULL.
AEGfxVertexList* MeshCreateQuad(float xHalfSize, float yHalfSize, float uSize, float vSize, const char* name)
{
	AEGfxVertexList* mesh;

	AEGfxMeshStart();
	// This shape has 2 triangles
	AEGfxTriAdd(
		-xHalfSize, -yHalfSize, 0xFFFFFFFF, 0.0f, vSize,
		 xHalfSize,	-yHalfSize, 0xFFFFFFFF, uSize, vSize,
		-xHalfSize,  yHalfSize, 0xFFFFFFFF, 0.0f, 0.0f);

	AEGfxTriAdd(
		xHalfSize, -yHalfSize, 0xFFFFFFFF, uSize, vSize,
		xHalfSize,  yHalfSize, 0xFFFFFFFF, uSize, 0.0f,
	   -xHalfSize,  yHalfSize, 0xFFFFFFFF, 0.0f, 0.0f);

	mesh = AEGfxMeshEnd();
	
	if (mesh)
	{
		return mesh;
	}
	else
	{
		AE_ASSERT_MESG(name, "Failed to create mesh %s!", name);
		return NULL;
	}
}

AEGfxVertexList* MeshCreateQuadCorner(float xSize, float ySize, float uSize, float vSize, const char* name)
{
	AEGfxVertexList* mesh;

	AEGfxMeshStart();
	// This shape has 2 triangles
	AEGfxTriAdd(
		0, -ySize, 0xFFFFFFFF, 0.0f, vSize,
		xSize, -ySize, 0xFFFFFFFF, uSize, vSize,
		0, 0, 0xFFFFFFFF, 0.0f, 0.0f);

	AEGfxTriAdd(
		xSize, -ySize, 0xFFFFFFFF, uSize, vSize,
		xSize, 0, 0xFFFFFFFF, uSize, 0.0f,
		0, 0, 0xFFFFFFFF, 0.0f, 0.0f);

	mesh = AEGfxMeshEnd();

	if (mesh)
	{
		return mesh;
	}
	else
	{
		AE_ASSERT_MESG(name, "Failed to create mesh %s!", name);
		return NULL;
	}
}

AEGfxVertexList* MeshCreateColoredQuad(float xHalfSize, float yHalfSize, float uSize, float vSize, const char* name, unsigned color)
{
	AEGfxVertexList* mesh;

	AEGfxMeshStart();
	// This shape has 2 triangles
	AEGfxTriAdd(
		-xHalfSize, -yHalfSize, color, 0.0f, vSize,
		xHalfSize, -yHalfSize, color, uSize, vSize,
		-xHalfSize, yHalfSize, color, 0.0f, 0.0f);

	AEGfxTriAdd(
		xHalfSize, -yHalfSize, color, uSize, vSize,
		xHalfSize, yHalfSize, color, uSize, 0.0f,
		-xHalfSize, yHalfSize, color, 0.0f, 0.0f);

	mesh = AEGfxMeshEnd();

	if (mesh)
	{
		return mesh;
	}
	else
	{
		AE_ASSERT_MESG(name, "Failed to create mesh %s!", name);
		return NULL;
	}
}




void MeshRender(AEGfxVertexList* mesh, SpriteSource* spriteSource, Matrix2D* transform, unsigned frameIndex)
{
	if(spriteSource)
	{
		float u;
		float v;

		SpriteSourceGetUV(spriteSource, frameIndex, &u, &v);
		AEGfxTexturePtr texture = SpriteSourceGetTexture(spriteSource);
		AEGfxTextureSet(texture, u, v);
	}
	if (mesh && transform)
	{
		AEGfxSetTransform(transform->m);
		AEGfxMeshDraw(mesh, AE_GFX_MDM_TRIANGLES);
	}
}

//------------------------------------------------------------------------------
// Private Functions:
//------------------------------------------------------------------------------

